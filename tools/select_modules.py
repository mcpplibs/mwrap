#!/usr/bin/env python3
"""Select what a change tests: the core package, which libraries, the specification mirror.

A change under modules/<lib>/, upstreams/<lib>/, include/mwrap/<lib>/ or templates/<lib>[-<name>]/
tests that library.
A change to mcpp.toml is read by section: a library's own feature and feature-deps test that
library, anything else in the manifest tests everything. A change to the core tests or the
collection's own template (templates/quickstart) tests the core package. A change to the umbrella module (src/mwrap.cppm) is read
by block, as the manifest is: the block of a library's feature tests that library (and the core, whose job builds the umbrella with
every library on); anything outside the generated block tests everything. A change to the pinned tools (.xlings.json) tests the core (its umbrella job builds every library with the new tools) and a few
libraries, C and C++, small and large (PIN_CANARIES); the manual full run and the weekly run test the rest. A change to the shared machinery (the rest of src/,
the workflows and actions, the scripts the workflow runs, the index contract mcpp/index/index.toml) tests everything.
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
import json
import os
import re
import subprocess
import sys
import tomllib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import ROOT, feature_module, module_names  # noqa: E402

# A change here can change the result of every library's tests.
EVERYTHING = ("src/", ".github/workflows/", ".github/actions/", "mcpp/index/index.toml", "tools/test_module.py", "tools/test_template.py",
              "tools/template_tests.toml", "tools/select_modules.py", "tools/mwrap_repo.py")
# A new pin of mcpp or Python (.xlings.json) tests the core, whose umbrella job builds every library with the new tools on four legs,
# and these libraries' own tests: C and C++, small and large. A manual run of all libraries, and the weekly run on main, test the rest.
PIN = ".xlings.json"
PIN_CANARIES = ("zlib", "cjson", "sqlite3", "abseil")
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


UMBRELLA = "src/mwrap.cppm"
_UMBRELLA_BLOCK = re.compile(r"// umbrella:begin[^\n]*\n(.*?)// umbrella:end", re.DOTALL)
_UMBRELLA_ENTRY = re.compile(r"#ifdef (MCPP_FEATURE_\w+)\n((?:export import [\w.]+;\n)+)#endif\n")


def _umbrella_parts(text: str):
    """(the text around the generated block, {feature macro: its export lines}), or None when the block is not as
    tools/gen_umbrella.py writes it."""
    found = _UMBRELLA_BLOCK.search(text)
    if found is None:
        return None
    entries = {m.group(1): m.group(2) for m in _UMBRELLA_ENTRY.finditer(found.group(1))}
    if _UMBRELLA_ENTRY.sub("", found.group(1)).strip():
        return None  # something in the block that is not a feature's entry
    return text[:found.start(1)] + text[found.end(1):], entries


def umbrella_changes(old_text: str | None, new_text: str | None, modules: list[str]) -> set[str] | None:
    """The libraries a change of src/mwrap.cppm touches (the entries of its generated block that differ), or None when it
    touches everything: no base, a block that is not what gen_umbrella.py writes, or any change outside the block."""
    if old_text is None or new_text is None:
        return None
    old, new = _umbrella_parts(old_text), _umbrella_parts(new_text)
    if old is None or new is None or old[0] != new[0]:
        return None
    touched: set[str] = set()
    for macro in old[1].keys() | new[1].keys():
        if old[1].get(macro) == new[1].get(macro):
            continue
        for line in (old[1].get(macro, "") + new[1].get(macro, "")).splitlines():
            # `export import mcpplibs.mwrap.<lib>[.<sub>];`: the library is the third segment
            parts = line.removeprefix("export import ").rstrip(";").split(".")
            if len(parts) < 3 or parts[:2] != ["mcpplibs", "mwrap"] or parts[2] not in modules:
                return None
            touched.add(parts[2])
    return touched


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
           compat_users=None, old_umbrella: str | None = None, new_umbrella: str | None = None) -> dict:
    core = False
    spec = False
    everything = False
    chosen: set[str] = set()
    for path in changed:
        if path.startswith(SPEC):
            spec = True
        elif path == UMBRELLA:
            touched = umbrella_changes(old_umbrella, new_umbrella, modules)
            if touched is None:
                everything = True
            else:
                core = True  # the job that builds the umbrella with every library on
                chosen |= touched
        elif path == PIN:
            core = True
            chosen |= set(PIN_CANARIES) & set(modules)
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
    result = subprocess.run(["git", *arguments], cwd=ROOT, capture_output=True, text=True)
    return result.stdout if result.returncode == 0 else None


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
            unknown = sorted(set(wanted) - set(modules))
            if unknown:
                print(f"no such library under modules/: {' '.join(unknown)}", file=sys.stderr)
                return 2
            selection = {"core": False, "modules": sorted(set(wanted)), "spec": False}
    else:
        diff = _git("diff", "--name-only", arguments.base, "HEAD") if arguments.base else None
        changed_paths = diff.split() if diff is not None else None
        if diff is None:
            # No usable base (a first push, a shallow clone): test everything.
            print("no usable base revision; selecting everything", file=sys.stderr)
            selection = {"core": True, "modules": modules, "spec": True}
        else:
            manifest = ROOT / "mcpp.toml"
            selection = select(
                changed_paths, modules,
                _git("show", f"{arguments.base}:mcpp.toml"),
                manifest.read_text(encoding="utf-8") if manifest.is_file() else None,
                compat_users=lambda name: compat_libraries(name, modules),
                old_umbrella=_git("show", f"{arguments.base}:{UMBRELLA}"),
                new_umbrella=(ROOT / UMBRELLA).read_text(encoding="utf-8") if (ROOT / UMBRELLA).is_file() else None,
            )

    with_audit = [m for m in modules if (ROOT / "modules" / m / "surface.toml").is_file()]
    selection["audit"] = audit(selection, changed_paths, with_audit)
    print(json.dumps(selection))
    output = os.environ.get("GITHUB_OUTPUT")
    if output:
        with open(output, "a", encoding="utf-8") as stream:
            stream.write(f"core={'true' if selection['core'] else 'false'}\n")
            stream.write(f"spec={'true' if selection['spec'] else 'false'}\n")
            stream.write(f"modules={json.dumps(selection['modules'])}\n")
            stream.write(f"audit={json.dumps(selection['audit'])}\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
