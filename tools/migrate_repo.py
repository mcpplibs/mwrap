#!/usr/bin/env python3
"""Bring a wrapper of its own repository into the collection as a built-in library.

    migrate_repo.py <lib> --clone <checkout> --index <mcpp-index checkout>
                    [--rename <old>.mwrap=mcpplibs.mwrap] [--title T --category C --upstream V]

<checkout> is the wrapper repository at its release tag (git clone --branch mwrap-<version>).
The module names do not change: an official wrapper already is mcpplibs.mwrap.<lib>; a personal
one is renamed with --rename (module names and C++ namespace). What moves where:

    src/**                   modules/<lib>/src/**
    include/**               include/**                       (the collection's one include root)
    tests/**                 modules/<lib>/tests/**           (test data keeps its relative path)
    tests/<p>/mcpp.toml      a nested test project, its dependency rewritten to the collection
    templates/<t>/           templates/<lib>/ (the default one) or templates/<lib>-<t>/
    upstream/**              upstreams/<lib>/**               (documents.json becomes upstream.toml)
    NOTICE                   upstreams/<lib>/NOTICE-wrapper

The manifest becomes the feature <lib> (its sources, its [build] cxxflags as feature flags) and
[feature-deps.<lib>] (its dependencies); a feature <f> of the repository becomes <lib>-<f>, which
implies <lib>, and the source's MCPP_FEATURE_<F> becomes MCPP_FEATURE_<LIB>_<F>. The archive,
SHA-256 and license of the upstream record come from the compat descriptors of mcpp-index, which
are what the implementation is built from. The catalog entry becomes kind = "builtin" with
migrated-from = "<repo>@<tag>". examples/ and conformance/ of the repository are not migrated.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import MTEST_VERSION, ROOT, load_toml  # noqa: E402
import compat_index  # noqa: E402

LIB_FILES = (".cppm", ".cpp", ".c", ".hpp", ".h", ".inc", ".in")


def compat_descriptor(index: Path, name: str) -> Path:
    candidates = [ROOT / "mcpp" / "index" / "pkgs" / "compat" / f"{name}.lua",
                  index / "pkgs" / "compat" / f"{name}.lua",
                  index / "pkgs" / "mwrap-compat" / f"{name}.lua"]
    candidates += sorted((index / "pkgs").glob(f"*/compat.{name}.lua"))
    for found in candidates:
        if found.is_file():
            return found
    raise SystemExit(f"compat.{name}: no descriptor in mcpp/index or {index}")


def compat_record(index: Path, name: str, version: str) -> dict:
    """source, sha256 and license of compat.<name>@<version> from its descriptor."""
    found = compat_descriptor(index, name)
    text = found.read_text(encoding="utf-8")
    licenses = re.search(r"licenses\s*=\s*\{([^}]*)\}", text)
    key = f'["{version}"]'
    block = ""
    if key in text:
        start = text.index("{", text.index(key) + len(key))
        block = text[start:compat_index.block_end(text, start)]
    url = re.search(r'GLOBAL\s*=\s*"([^"]+)"', block) or re.search(r'url\s*=\s*"([^"]+)"', block)
    sha = re.search(r'sha256\s*=\s*"([0-9a-f]{64})"', block)
    if not (url and sha):
        raise SystemExit(f"compat.{name}@{version}: no url/sha256 in {found}")
    return {"package": f"compat.{name}", "version": version, "source": url.group(1), "sha256": sha.group(1),
            "license": " AND ".join(re.findall(r'"([^"]+)"', licenses.group(1))) if licenses else ""}


def dotted(table: dict, prefix: str = "") -> dict[str, object]:
    out: dict[str, object] = {}
    for key, value in table.items():
        if isinstance(value, dict) and not ({"version", "git", "path", "workspace"} & value.keys()):
            out |= dotted(value, f"{prefix}{key}.")
        else:
            out[f"{prefix}{key}"] = value
    return out


def toml_value(value: object) -> str:
    if isinstance(value, str):
        return json.dumps(value)
    if isinstance(value, list):
        return "[" + ", ".join(toml_value(v) for v in value) + "]"
    if isinstance(value, dict):
        return "{ " + ", ".join(f"{k} = {toml_value(v)}" for k, v in value.items()) + " }"
    if isinstance(value, bool):
        return "true" if value else "false"
    return str(value)


def copy_tree(source: Path, target: Path, rename: tuple[str, str] | None, macro_map: dict[str, str]) -> None:
    for path in sorted(source.rglob("*")):
        if path.is_dir():
            continue
        out = target / path.relative_to(source)
        out.parent.mkdir(parents=True, exist_ok=True)
        if path.suffix in LIB_FILES or path.name.endswith((".cppm.in", ".cpp.in", ".toml.in")):
            text = path.read_text(encoding="utf-8")
            if rename:
                old, new = rename
                text = text.replace(old, new).replace(old.replace(".", "::"), new.replace(".", "::"))
            for old_macro, new_macro in macro_map.items():
                text = re.sub(rf"\b{old_macro}\b", new_macro, text)
            out.write_text(text, encoding="utf-8")
        else:
            shutil.copyfile(path, out)


def feature_body(lib: str, body: object, features: dict) -> dict:
    """A feature of the repository as a sub-feature <lib>-<f> of the collection."""
    if isinstance(body, list):
        body = {"implies": body}
    out: dict = {}
    if body.get("sources"):
        out["sources"] = [f"modules/{lib}/{s}" for s in body["sources"]]
    implies = [f"{lib}-{f}" for f in body.get("implies", []) if f in features] + [lib]
    out["implies"] = implies
    for key in ("forward", "defines", "description"):
        if body.get(key):
            out[key] = body[key]
    return out


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("lib")
    parser.add_argument("--clone", type=Path, required=True)
    parser.add_argument("--index", type=Path, required=True)
    parser.add_argument("--rename", help="<old prefix>=mcpplibs.mwrap, for a personal wrapper")
    parser.add_argument("--title")
    parser.add_argument("--category")
    parser.add_argument("--upstream")
    parser.add_argument("--maintainer", default="Sunrisepeak")
    arguments = parser.parse_args()
    lib, clone = arguments.lib, arguments.clone.resolve()
    rename = tuple(arguments.rename.split("=", 1)) if arguments.rename else None
    module_dir = ROOT / "modules" / lib
    if (module_dir / "src").exists():
        raise SystemExit(f"modules/{lib}/src exists: {lib} is built in already")

    manifest = load_toml(clone / "mcpp.toml")
    package = manifest["package"]
    tag = subprocess.run(["git", "describe", "--tags", "--exact-match"], cwd=clone,
                         capture_output=True, text=True).stdout.strip()
    if not tag:  # a shallow clone of a tag may not name it: the catalog's version does
        entry = next((e for e in load_toml(ROOT / "catalog.toml").get("library", []) if e["name"] == lib), {})
        tag = f"mwrap-{entry.get('version', package['version'])}"
    remote = subprocess.run(["git", "remote", "get-url", "origin"], cwd=clone,
                            capture_output=True, text=True).stdout.strip()
    repo = re.sub(r"^https://github.com/|\.git$", "", remote)
    features = {k: v for k, v in manifest.get("features", {}).items() if k != "default"}
    macro_map = {f"MCPP_FEATURE_{re.sub(r'[^A-Za-z0-9]', '_', f).upper()}":
                 f"MCPP_FEATURE_{re.sub(r'[^A-Za-z0-9]', '_', f'{lib}-{f}').upper()}" for f in features}

    # The tree: the official test directory, here a library directory of the collection.
    if module_dir.exists():
        shutil.rmtree(module_dir)  # an earlier feature-only directory (its tests are replaced)
    copy_tree(clone / "src", module_dir / "src", rename, macro_map)
    if (clone / "include").is_dir():
        for path in sorted((clone / "include").rglob("*")):
            target = ROOT / "include" / path.relative_to(clone / "include")
            if path.is_file() and target.exists():
                raise SystemExit(f"include/{path.relative_to(clone / 'include')}: exists already")
        copy_tree(clone / "include", ROOT / "include", rename, macro_map)
    copy_tree(clone / "tests", module_dir / "tests", rename, macro_map)
    if (clone / "patches").is_dir():
        copy_tree(clone / "patches", module_dir / "patches", rename, {})

    # Nested test projects: their dependency on the repository becomes the collection's.
    nested = []
    for sub in sorted((module_dir / "tests").glob("*/mcpp.toml")):
        text = sub.read_text(encoding="utf-8")
        relative = Path(*[".."] * len(sub.parent.relative_to(ROOT).parts)).as_posix()
        match = re.search(r'^"?(?:[\w.]+\.)?mwrap\.' + lib + r'"?\s*=\s*(\{.*\}|".*")\s*$', text, flags=re.M)
        if not match:
            raise SystemExit(f"{sub}: no dependency on the wrapper to rewrite")
        value = load_toml_text("x = " + match.group(1))["x"]
        wanted = [lib] + [f"{lib}-{f}" for f in (value.get("features", []) if isinstance(value, dict) else [])]
        text = text.replace(match.group(0),
                            f'mcpplibs.mwrap = {{ path = "{relative}", features = {toml_value(wanted)} }}')
        sub.write_text(text, encoding="utf-8")
        nested.append(sub.parent.name)

    # The test project.
    dev = dotted(manifest.get("dev-dependencies", {}))
    lines = [f"# The tests of {lib}, migrated from {repo} at {tag}: a consumer of the collection, by path.",
             "[package]", f'name    = "{lib}-tests"', 'version = "0.0.0"', "",
             "[dependencies]", f'mcpplibs.mwrap = {{ path = "../../..", features = ["{lib}"] }}']
    if manifest.get("build", {}).get("cxxflags"):
        # The repository's [build] cxxflags reached its own tests too (box2d: -ffp-contract=off).
        lines[5:5] = ["[build]", "# The repository's [build] cxxflags, which reached its tests too.",
                      f"cxxflags = {toml_value(manifest['build']['cxxflags'])}", ""]
    kept = {k: v for k, v in dev.items() if k != "compat.gtest" and not k.endswith(".gtest")}
    lines += ["", "[dev-dependencies]", *(f"{k} = {toml_value(v)}" for k, v in kept.items()),
              f'mcpplibs.mtest = "{MTEST_VERSION}"']
    lines += ["", "[test]", "# The sources are beside this manifest; a directory with a manifest of its own is another project.",
              'discover = ["*.cpp"]']
    (module_dir / "tests" / "mcpp.toml").write_text("\n".join(lines) + "\n", encoding="utf-8")

    # Templates: one directory per library (its default) or <lib>-<name>.
    templates = sorted(p for p in (clone / "templates").iterdir() if p.is_dir()) if (clone / "templates").is_dir() else []
    default = next((t for t in templates if "default = true" in (t / "template.toml").read_text(encoding="utf-8")),
                   templates[0] if templates else None)
    written_templates = []
    for template in templates:
        name = lib if template == default else f"{lib}-{template.name}"
        target = ROOT / "templates" / name
        if target.exists():
            shutil.rmtree(target)
        copy_tree(template, target, rename, {})
        meta = target / "template.toml"
        meta.write_text(re.sub(r"^default\s*=\s*true\s*\n", "", meta.read_text(encoding="utf-8"), flags=re.M),
                        encoding="utf-8")
        manifest_in = target / "mcpp.toml.in"
        text = manifest_in.read_text(encoding="utf-8")
        match = re.search(r'^\{\{self\.name\}\}\s*=\s*(.*)$', text, flags=re.M)
        value = load_toml_text("x = " + match.group(1).replace("{{self.version}}", "V"))["x"]
        wanted = [lib] + [f"{lib}-{f}" for f in (value.get("features", []) if isinstance(value, dict) else [])]
        text = text.replace(match.group(0),
                            f'mcpplibs.mwrap = {{ version = "{{{{self.version}}}}", features = {toml_value(wanted)} }}')
        manifest_in.write_text(text, encoding="utf-8")
        written_templates.append(name)

    # The upstream record: the retained documents, the archive the compat package builds.
    upstream_dir = ROOT / "upstreams" / lib
    if upstream_dir.exists():
        shutil.rmtree(upstream_dir)
    documents_json = json.loads((clone / "upstream" / "documents.json").read_text(encoding="utf-8")) \
        if (clone / "upstream" / "documents.json").is_file() else {"documents": []}
    documents = {d["path"] for d in documents_json.get("documents", [])}
    for path in sorted((clone / "upstream").rglob("*")):
        relative = path.relative_to(clone).as_posix()
        if path.is_file() and relative in documents:
            target = upstream_dir / path.relative_to(clone / "upstream")
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(path, target)
    deps = dotted(manifest.get("dependencies", {}))
    compat = {k.split(".", 1)[1]: (v if isinstance(v, str) else v.get("version"))
              for k, v in deps.items() if k.startswith("compat.")}
    norm = lambda s: s.replace("-", "_")  # noqa: E731
    main_name = next((n for n in compat if norm(n) == lib), None)
    if main_name is None and (ROOT / "mcpp" / "index" / "pkgs" / "compat" / f"{lib}.lua").is_file():
        main_name = lib
        compat.setdefault(lib, package.get("metadata", {}).get("mwrap", {}).get("upstream-version") or "")
    shipped = {Path(d["path"]).parts[1] for d in documents_json["documents"] if len(Path(d["path"]).parts) > 2}
    extra = [n for n in compat if n != main_name and n in shipped]
    catalog = load_toml(ROOT / "catalog.toml")
    entry = next((e for e in catalog.get("library", []) if e["name"] == lib), {})
    version = arguments.upstream or entry.get("upstream") or package.get("metadata", {}).get("mwrap", {}).get("upstream-version")
    # A compat descriptor written in this repository may be what this library builds on even
    # when the old wrapper listed no dependency (it vendored the sources).
    if main_name and not compat.get(main_name):
        compat[main_name] = version
    record = [f"# Where modules/{lib} comes from. Migrated from {repo} at {tag}; tools/check_repo.py checks",
              "# the documents below."]
    main_descriptor = ""
    if main_name:
        if not compat[main_name]:
            compat[main_name] = version
        main = compat_record(arguments.index, main_name, compat[main_name])
        record += [f'name     = {json.dumps(entry.get("title", lib))}', f'version  = "{version}"',
                   f'license  = {json.dumps(main["license"])}', f'source   = "{main["source"]}"',
                   f'sha256   = "{main["sha256"]}"', f'provider = "{main["package"]}@{main["version"]}"']
        # A compat descriptor may depend on another shipped archive (acl builds on rtm).
        main_descriptor = compat_descriptor(arguments.index, main_name).read_text(encoding="utf-8")
        for name in sorted(compat_index.dependencies(main_descriptor)):
            if name != main_name and name in shipped and name not in extra:
                extra.append(name)
    else:
        record += [f'name     = {json.dumps(entry.get("title", lib))}', f'version  = "{version}"',
                   'license  = "NONE"', f'source   = {json.dumps(documents_json.get("upstream", ""))}',
                   "standard = true   # a standard, not an archive: the implementation is the target's"]
    record.append(f'migrated-from = "{repo}@{tag}"')
    if documents_json.get("pruning"):
        record.append(f'note     = {json.dumps(documents_json["pruning"], ensure_ascii=False)}')
    for name in extra:
        found = re.search(rf'\["compat\.{re.escape(name)}"\]\s*=\s*"([^"]+)"', main_descriptor)
        other_version = found.group(1) if found else version
        other = compat_record(arguments.index, name, other_version)
        record += ["", "[[archive]]", f'name     = "{name}"', f'version  = "{other["version"]}"',
                   f'license  = {json.dumps(other["license"])}', f'source   = "{other["source"]}"',
                   f'sha256   = "{other["sha256"]}"', f'provider = "{other["package"]}@{other["version"]}"']
    for document in documents_json["documents"]:
        kept = Path(*Path(document["path"]).parts[1:]).as_posix()
        record += ["", "[[document]]", f'path   = "{kept}"', f'source = "{document["source"]}"',
                   f'sha256 = "{hashlib.sha256((upstream_dir / kept).read_bytes()).hexdigest()}"']
    upstream_dir.mkdir(parents=True, exist_ok=True)
    if (clone / "NOTICE").is_file():
        shutil.copyfile(clone / "NOTICE", upstream_dir / "NOTICE-wrapper")
        record += ["", "[[document]]", 'path   = "NOTICE-wrapper"',
                   f'source = "https://github.com/{repo}/blob/{tag}/NOTICE"',
                   f'sha256 = "{hashlib.sha256((upstream_dir / "NOTICE-wrapper").read_bytes()).hexdigest()}"']
    upstream_dir.mkdir(parents=True, exist_ok=True)
    (upstream_dir / "upstream.toml").write_text("\n".join(record) + "\n", encoding="utf-8")

    # The root manifest: the feature, its sub-features, its dependencies. Only the wrapper's
    # own units under src/ stay in the feature; implementation sources belong to compat.
    build = manifest.get("build", {})
    base_sources = [f"modules/{lib}/{s}" for s in build.get("sources", ["src/*.cppm"]) if s.startswith("src/")]
    base = {"sources": base_sources}
    if build.get("cxxflags"):
        base["flags"] = [{"glob": f"modules/{lib}/src/**", "cxxflags": build["cxxflags"]}]
    block = [f"{lib} = {toml_value(base)}"]
    block += [f"{lib}-{f} = {toml_value(feature_body(lib, body, features))}" for f, body in features.items()]
    if main_name:
        if not compat.get(main_name):
            compat[main_name] = version
        deps.setdefault(f"compat.{main_name}", compat[main_name])
    if (module_dir / "patches").is_dir() and main_name and compat.get(main_name):
        patch_files = sorted(p.relative_to(ROOT).as_posix() for p in (module_dir / "patches").glob("*.patch"))
        if patch_files:
            main_dep = deps.get(f"compat.{main_name}")
            if isinstance(main_dep, str):
                deps[f"compat.{main_name}"] = {
                    "version": main_dep,
                    "patches": patch_files,
                    "patch_root": f"{main_name}-{compat[main_name]}",
                }
    deps_block = [f"[feature-deps.{lib}]", *(f"{k} = {toml_value(v)}" for k, v in deps.items())] if deps else []
    root = ROOT / "mcpp.toml"
    text = root.read_text(encoding="utf-8")
    text = re.sub(rf"^{re.escape(lib)}\s*=.*\n", "", text, flags=re.M)              # an earlier feature-only form
    text = re.sub(rf"\n\[feature-deps\.{re.escape(lib)}\]\n(?:[^\[\n].*\n)*", "\n", text)
    features_end = text.index("\n\n", text.index("[features]"))
    text = text[:features_end] + "\n" + "\n".join(block) + text[features_end:]
    if deps_block:
        anchor = text.index("\n[[runtime.deploy]]") if "\n[[runtime.deploy]]" in text else len(text)
        while text.rfind("\n", 0, anchor) >= 0 and text[text.rfind("\n", 0, anchor) + 1:anchor].startswith("#"):
            anchor = text.rfind("\n", 0, anchor)
        text = text[:anchor].rstrip("\n") + "\n\n" + "\n".join(deps_block) + "\n" + text[anchor:]
    root.write_text(re.sub(r"\n{3,}", "\n\n", text), encoding="utf-8")

    print(json.dumps({"lib": lib, "from": f"{repo}@{tag}", "features": [lib, *(f"{lib}-{f}" for f in features)],
                      "templates": written_templates, "nested_tests": nested,
                      "archives": [main_name, *extra] if main_name else [], "macros_renamed": macro_map}))
    return 0


def load_toml_text(text: str) -> dict:
    import tomllib
    return tomllib.loads(text)


if __name__ == "__main__":
    sys.exit(main())
