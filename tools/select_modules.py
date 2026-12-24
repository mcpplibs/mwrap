#!/usr/bin/env python3
"""Select what a change tests: the core package, which libraries, the specification mirror; and the jobs that test
them (tools/ci_shards.py).

A change under modules/<lib>/, upstreams/<lib>/, include/mwrap/<lib>/ or templates/<lib>[-<name>]/
tests that library.
A change to mcpp.toml is read by section: a library's own feature and feature-deps test that
library, anything else in the manifest tests everything. Three files that every library shares are read by entry in
the same way, so that adding a library stays a change of that library: a library's features in
tests/all-features/mcpp.toml, its entries in the platform tables of tools/mwrap_repo.py, and its templates' in
tools/template_tests.toml; any other change to one of them is read by its path. A change to the core tests or the
collection's own template (templates/quickstart) tests the core package. A library's entry in the umbrella module is no file
of the tree: build.mcpp writes it for the features of a build, so adding a library is a change of its feature. A change to what
CI runs with (the workflows and actions, the scripts they run, xlings.toml) tests the core, whose umbrella job builds every
library on each leg, and the tests of a few representative libraries (CANARIES); the manual full run and the weekly run test
the rest. A change to the package itself (src/, build.mcpp, the rest of mcpp.toml, the index contract mcpp/index/index.toml)
tests everything.
A change to a compat descriptor (mcpp/index/pkgs/compat/<name>.lua) tests the libraries that need that package,
directly or through another descriptor, in their features or in their test projects (none, when nobody does; everything,
when the name is no descriptor). Documents test nothing, and neither do the
templates of issues and pull requests, CODEOWNERS and the rulesets under .github/ (tools/check_repo.py holds those).
The export audit runs for the libraries tested that have a surface.toml, and for all of them when tools/surface.py changes.

    select_modules.py --base <rev>        the difference between <rev> and HEAD
    select_modules.py --modules all       everything (the manual full run)
    select_modules.py --modules "a b"     the named libraries only

Prints the selection as JSON and, in GitHub Actions, writes it to $GITHUB_OUTPUT.
"""

from __future__ import annotations

import argparse
import ast
import json
import os
import re
import subprocess
import sys
import tomllib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from ci_shards import ARM_LEGS, CORE_LEGS, LEGS, on_runners, plan  # noqa: E402
from mwrap_repo import ROOT, feature_module, module_names  # noqa: E402

# A change to the package itself can change the result of every library's tests.
EVERYTHING = ("src/", "build.mcpp", "mcpp/index/index.toml")
# What CI runs with. A change here is tried on the core, on the umbrella (every library built together, on each leg) and on the
# tests of CANARIES: C and C++, small and large, one with nested test projects and templates, one built for wasm32 too
# (quickjs_ng) and one standalone, whose feature is resolved (slint). The manual full run and the weekly run test the rest.
TOOLING = (".github/workflows/", ".github/actions/", "xlings.toml", "tools/test_module.py", "tools/test_template.py",
           "tools/template_tests.toml", "tools/select_modules.py", "tools/ci_shards.py", "tools/mwrap_repo.py",
           "tools/umbrella_features.py", "tools/check_headers.py", "tools/check_symbols.py")
CANARIES = ("zlib", "cjson", "sqlite3", "abseil", "quickjs_ng", "slint")
SPEC = ("spec/", "tools/check_spec_sync.py")
AUDIT_TOOL = ("tools/surface.py",)
# The manifest sections that belong to one library, keyed by feature name.
PER_FEATURE = ("features", "feature-deps")


def _sections(manifest: dict) -> tuple[dict, dict]:
    """Split a manifest into (per-feature entries, everything else)."""
    per_feature: dict = {}
    rest: dict = {}
    for key, value in manifest.items():
        if key in PER_FEATURE and isinstance(value, dict):
            for feature, entry in value.items():
                per_feature[(key, feature)] = entry
        elif key == "target" and isinstance(value, dict):
            for condition, table in value.items():
                for inner, entry in (table.items() if isinstance(table, dict) else ()):
                    if inner in PER_FEATURE and isinstance(entry, dict):
                        for feature, body in entry.items():
                            per_feature[("target", condition, inner, feature)] = body
                    else:
                        rest[("target", condition, inner)] = entry
        else:
            rest[(key,)] = value
    return per_feature, rest


def manifest_changes(old_text: str | None, new_text: str | None, modules: list[str]) -> set[str] | None:
    """The libraries a manifest change touches, or None when it touches everything."""
    if old_text is None or new_text is None:
        return None
    try:
        old_features, old_rest = _sections(tomllib.loads(old_text))
        new_features, new_rest = _sections(tomllib.loads(new_text))
    except tomllib.TOMLDecodeError:
        return None
    if old_rest != new_rest:
        return None
    touched: set[str] = set()
    for key in old_features.keys() | new_features.keys():
        if old_features.get(key) == new_features.get(key):
            continue
        owner = feature_module(key[-1], modules)
        if owner is None:  # `default`, or a feature no library directory owns
            return None
        touched.add(owner)
    return touched


def _owners(names, modules: list[str]) -> set[str] | None:
    """The libraries that own `names` (features or templates), or None when one of them is no library's."""
    owners = {feature_module(name, modules) for name in names}
    return None if None in owners else owners


def umbrella_changes(old_text: str, new_text: str, modules: list[str]) -> set[str] | None:
    """The libraries whose features tests/all-features/mcpp.toml gained or lost, or None when more than that changed."""
    def split(text: str) -> tuple[set[str], dict]:
        manifest = tomllib.loads(text)
        return set(manifest["dependencies"]["mcpplibs"]["mwrap"].pop("features")), manifest

    old_features, old_rest = split(old_text)
    new_features, new_rest = split(new_text)
    return _owners(old_features ^ new_features, modules) if old_rest == new_rest else None


# The tables of tools/mwrap_repo.py that hold one entry a library (PROJECTS_NOT_ON: one a test project of a library).
PLATFORM_TABLES = ("LINUX_ONLY", "WINDOWS_ONLY", "NO_WINDOWS", "NOT_ON", "PROJECTS_NOT_ON")


def _platform_tables(text: str) -> tuple[list[str], dict]:
    """tools/mwrap_repo.py as its code without the tables (and without the reasons several entries share), and the
    tables' values. It is the repository's own code, which the run executes anyway."""
    code = []
    for node in ast.parse(text).body:
        target = node.targets[0] if isinstance(node, ast.Assign) else getattr(node, "target", None)
        name = target.id if isinstance(target, ast.Name) else ""
        shared_reason = name.startswith("_") and isinstance(getattr(node, "value", None), ast.Constant)
        if name not in PLATFORM_TABLES and not shared_reason:
            code.append(ast.dump(node))
    namespace = {"__name__": "mwrap_repo_of_a_revision", "__file__": str(ROOT / "tools" / "mwrap_repo.py")}
    exec(compile(text, "mwrap_repo.py", "exec"), namespace)
    return code, {table: namespace.get(table, {}) for table in PLATFORM_TABLES}


def platform_changes(old_text: str, new_text: str, modules: list[str]) -> set[str] | None:
    """The libraries whose platform entries of tools/mwrap_repo.py changed, or None when more than entries changed."""
    old_code, old_tables = _platform_tables(old_text)
    new_code, new_tables = _platform_tables(new_text)
    if old_code != new_code:
        return None
    names = {key.split("/")[0] for table in PLATFORM_TABLES
             for key in old_tables[table].keys() | new_tables[table].keys()
             if old_tables[table].get(key) != new_tables[table].get(key)}
    return names if names <= set(modules) else None


def template_changes(old_text: str, new_text: str, modules: list[str]) -> set[str] | None:
    """The libraries whose templates' entries of tools/template_tests.toml changed, or None for any other template."""
    old, new = tomllib.loads(old_text), tomllib.loads(new_text)
    return _owners((name for name in old.keys() | new.keys() if old.get(name) != new.get(name)), modules)


PER_LIBRARY = {
    "tests/all-features/mcpp.toml": umbrella_changes,
    "tools/mwrap_repo.py": platform_changes,
    "tools/template_tests.toml": template_changes,
}


def shared_file_changes(path: str, versions, modules: list[str]) -> set[str] | None:
    """The libraries a change of a PER_LIBRARY file touches; None when the path is to be read as any other is."""
    if path not in PER_LIBRARY or versions is None:
        return None
    old_text, new_text = versions(path)
    if old_text is None or new_text is None:
        return None
    try:
        return PER_LIBRARY[path](old_text, new_text, modules)
    except Exception:  # a file that cannot be read is no library's alone
        return None


COMPAT = "mcpp/index/pkgs/compat/"


def compat_libraries(name: str, modules: list[str]) -> set[str] | None:
    """The libraries that need `compat.<name>`, directly or through another descriptor: a set, empty when nobody does (a
    descriptor in the making; the records job parses it). None when `name` is no descriptor of mcpp/index (a deletion, a
    stray file): that cannot be placed, and a change tests everything."""
    import compat_index
    descriptors = compat_index.owned()
    if name not in descriptors:
        return None
    reached = compat_index.users(name, descriptors)
    needs: dict[str, set[str]] = {}
    manifest = tomllib.loads((ROOT / "mcpp.toml").read_text(encoding="utf-8"))
    for feature, table in manifest.get("feature-deps", {}).items():
        owner = feature_module(feature, modules)
        if owner and isinstance(table, dict):
            needs.setdefault(owner, set()).update(compat_index.manifest_compat(table))
    for path in sorted((ROOT / "modules").glob("*/tests/**/mcpp.toml")):
        owner = path.relative_to(ROOT).parts[1]
        needs.setdefault(owner, set()).update(compat_index.manifest_compat(tomllib.loads(path.read_text(encoding="utf-8"))))
    return {library for library, names in needs.items() if names & reached}


def select(changed: list[str], modules: list[str], old_manifest: str | None, new_manifest: str | None,
           compat_users=None, versions=None) -> dict:
    core = False
    spec = False
    everything = False
    chosen: set[str] = set()
    for path in changed:
        touched = shared_file_changes(path, versions, modules)
        if touched is not None:
            chosen |= touched
        elif path.startswith(SPEC):
            spec = True
        elif path.startswith(TOOLING):
            core = True
            chosen |= set(CANARIES) & set(modules)
        elif path.startswith(EVERYTHING):
            everything = True
        elif path.startswith(COMPAT) and path.endswith(".lua"):
            libraries = compat_users(Path(path).stem) if compat_users else None
            if libraries is None:
                everything = True
            else:
                chosen |= set(libraries)
        elif path == "mcpp.toml":
            touched = manifest_changes(old_manifest, new_manifest, modules)
            if touched is None:
                everything = True
            else:
                chosen |= touched
        elif path.startswith("templates/"):
            # templates/<lib> or templates/<lib>-<name> belongs to its library; quickstart to the core.
            owner = feature_module(path.split("/")[1], modules) if path.count("/") >= 2 else None
            if owner:
                chosen.add(owner)
            else:
                core = True
        elif path.startswith("tests/"):
            core = True
        elif path.startswith("include/") and not path.startswith("include/mwrap/"):
            everything = True  # a header outside include/mwrap/<lib>/: anyone may include it
        elif path.startswith(("modules/", "upstreams/", "include/mwrap/")):
            parts = path.split("/")
            if parts[0] == "include":
                parts = parts[1:]  # include/mwrap/<lib>/...: the library's macro header
            if len(parts) < 3:
                continue  # a file directly in modules/ or upstreams/: a document
            if parts[1] in modules:
                chosen.add(parts[1])
            elif parts[0] == "modules":
                core = True  # a library directory that no longer exists
    if everything:
        return {"core": True, "modules": list(modules), "spec": spec}
    return {"core": core, "modules": sorted(chosen), "spec": spec}


def audit(selection: dict, changed: list[str] | None, audited: list[str]) -> list[str]:
    """The libraries whose export audit runs: those tested that have a surface.toml; all of them when the tool
    changed (changed is None for a manual run, which names the libraries and tests them only)."""
    if changed is not None and any(path.startswith(AUDIT_TOOL) for path in changed):
        return sorted(audited)
    return sorted(set(selection["modules"]) & set(audited))


def _git(*arguments: str) -> str | None:
    result = subprocess.run(["git", *arguments], cwd=ROOT, capture_output=True, text=True, encoding="utf-8")
    return result.stdout if result.returncode == 0 else None


def _versions(base: str, path: str) -> tuple[str | None, str | None]:
    """The text of `path` at `base` and in the checkout; None where it is not there."""
    file = ROOT / path
    return _git("show", f"{base}:{path}"), file.read_text(encoding="utf-8") if file.is_file() else None


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--base", help="the revision to compare HEAD with")
    parser.add_argument("--modules", help="'all', or library names separated by spaces or commas")
    arguments = parser.parse_args()
    modules = module_names()

    if arguments.modules is not None:
        changed_paths = None
        wanted = arguments.modules.replace(",", " ").split()
        if not wanted or wanted == ["all"]:
            selection = {"core": True, "modules": modules, "spec": True}
        else:
            # `core` names the core package and the umbrella, alone or beside libraries.
            unknown = sorted(set(wanted) - set(modules) - {"core"})
            if unknown:
                print(f"no such library under modules/: {' '.join(unknown)}", file=sys.stderr)
                return 2
            selection = {"core": "core" in wanted, "modules": sorted(set(wanted) - {"core"}), "spec": False}
    else:
        diff = _git("diff", "--name-only", arguments.base, "HEAD") if arguments.base else None
        changed_paths = diff.split() if diff is not None else None
        if diff is None:
            # No usable base (a first push, a shallow clone): test everything.
            print("no usable base revision; selecting everything", file=sys.stderr)
            selection = {"core": True, "modules": modules, "spec": True}
        else:
            selection = select(
                changed_paths, modules,
                *_versions(arguments.base, "mcpp.toml"),
                compat_users=lambda name: compat_libraries(name, modules),
                versions=lambda path: _versions(arguments.base, path),
            )

    with_audit = [m for m in modules if (ROOT / "modules" / m / "surface.toml").is_file()]
    selection["audit"] = audit(selection, changed_paths, with_audit)
    print(json.dumps(selection))
    output = os.environ.get("GITHUB_OUTPUT")
    macos = os.environ.get("CI_MACOS") == "true"
    if output:
        with open(output, "a", encoding="utf-8") as stream:
            stream.write(f"core={'true' if selection['core'] else 'false'}\n")
            stream.write(f"spec={'true' if selection['spec'] else 'false'}\n")
            stream.write(f"modules={json.dumps(selection['modules'])}\n")
            stream.write(f"audit={json.dumps(selection['audit'])}\n")
            legs = [{"os": runner, "toolchain": toolchain} for runner, toolchain in on_runners(CORE_LEGS, macos)]
            stream.write(f"legs={json.dumps(legs)}\n")
            stream.write(f"shards={json.dumps(plan(selection['modules'], on_runners(LEGS, macos)))}\n")
            stream.write(f"arm_shards={json.dumps(plan(selection['modules'], ARM_LEGS))}\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
