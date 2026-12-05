#!/usr/bin/env python3
"""Check that the repository's records agree with one another.

- the version in mcpp.toml and the constants of src/mwrap.cppm;
- every library directory under modules/ has its root module, its test project, its
  feature and its catalog entry, and a feature's sources stay inside its own directory;
- every built-in library has its upstream record in upstreams/<lib>/, and the documents
  that record names are present with the recorded SHA-256;
- the catalog names known categories and kinds, and each library once.
"""

from __future__ import annotations

import hashlib
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import KINDS, MODULE_NAME, ROOT, feature_module, load_toml, module_names  # noqa: E402

errors: list[str] = []


def error(message: str) -> None:
    errors.append(message)


def check_version(manifest: dict) -> None:
    version = manifest["package"]["version"]
    match = re.fullmatch(r"(\d+)\.(\d+)\.(\d+)", version)
    if not match:
        error(f"mcpp.toml: version {version!r} is not major.minor.patch")
        return
    source = (ROOT / "src" / "mwrap.cppm").read_text(encoding="utf-8")
    for name, value in zip(("major", "minor", "patch"), match.groups()):
        found = re.search(rf"version_{name}\s*=\s*(\d+)\s*;", source)
        if not found or found.group(1) != value:
            error(f"src/mwrap.cppm: version_{name} is not {value} (mcpp.toml says {version})")
    found = re.search(r'version_string\[\]\s*=\s*"([^"]*)"', source)
    if not found or found.group(1) != version:
        error(f"src/mwrap.cppm: version_string is not \"{version}\"")


def check_catalog(catalog: dict) -> dict[str, dict]:
    categories = [c.get("id") for c in catalog.get("category", [])]
    if len(set(categories)) != len(categories):
        error("catalog.toml: a category id is repeated")
    libraries: dict[str, dict] = {}
    for entry in catalog.get("library", []):
        name = entry.get("name", "")
        where = f"catalog.toml: library {name!r}"
        if not MODULE_NAME.match(name):
            error(f"{where}: the name is not a module name segment ([a-z][a-z0-9_]*)")
        if name in libraries:
            error(f"{where}: listed twice")
        libraries[name] = entry
        if entry.get("category") not in categories:
            error(f"{where}: unknown category {entry.get('category')!r}")
        if entry.get("kind") not in KINDS:
            error(f"{where}: kind must be one of {', '.join(KINDS)}")
        for key in ("title", "upstream"):
            if not entry.get(key):
                error(f"{where}: {key} is missing")
        if entry.get("kind") in ("official", "third-party"):
            for key in ("package", "version", "repo"):
                if not entry.get(key):
                    error(f"{where}: {key} is missing")
    return libraries


def check_upstream(name: str) -> None:
    directory = ROOT / "upstreams" / name
    record = directory / "upstream.toml"
    if not record.is_file():
        error(f"upstreams/{name}/upstream.toml is missing (a built-in library records its upstream)")
        return
    data = load_toml(record)
    for key in ("name", "version", "license", "source"):
        if not data.get(key):
            error(f"upstreams/{name}/upstream.toml: {key} is missing")
    if not (data.get("sha256") or data.get("commit")):
        error(f"upstreams/{name}/upstream.toml: one of sha256 (an archive) or commit (a repository) is required")
    documents = data.get("document", [])
    if not documents:
        error(f"upstreams/{name}/upstream.toml: no [[document]] (the upstream license is retained here)")
    for document in documents:
        path = directory / document.get("path", "")
        if not path.is_file():
            error(f"upstreams/{name}/{document.get('path')}: recorded but not present")
        elif hashlib.sha256(path.read_bytes()).hexdigest() != document.get("sha256"):
            error(f"upstreams/{name}/{document.get('path')}: SHA-256 differs from the record")


def check_modules(manifest: dict, libraries: dict[str, dict]) -> None:
    modules = module_names()
    features = {k: v for k, v in manifest.get("features", {}).items() if k != "default"}
    for name in modules:
        where = f"modules/{name}"
        if not MODULE_NAME.match(name):
            error(f"{where}: the directory name is not a module name segment ([a-z][a-z0-9_]*)")
        if not (ROOT / "modules" / name / "src" / f"{name}.cppm").is_file():
            error(f"{where}/src/{name}.cppm is missing (the root module mcpplibs.mwrap.{name})")
        if not (ROOT / "modules" / name / "tests" / "mcpp.toml").is_file():
            error(f"{where}/tests/mcpp.toml is missing (the library's test project)")
        if name not in features:
            error(f"mcpp.toml: no feature {name!r} for {where}")
        entry = libraries.get(name)
        if entry is None:
            error(f"catalog.toml: no library {name!r} for {where}")
        elif entry.get("kind") == "official":
            error(f"catalog.toml: {name!r} is official (its own repository) yet has {where}")
        elif entry.get("kind") == "builtin":
            check_upstream(name)
    for feature, body in features.items():
        owner = feature_module(feature, modules)
        if owner is None:
            if feature not in libraries or libraries[feature].get("kind") != "official":
                error(f"mcpp.toml: feature {feature!r} belongs to no library under modules/ "
                      "and no official library of the catalog")
            continue
        for pattern in (body.get("sources", []) if isinstance(body, dict) else []):
            if not pattern.startswith(f"modules/{owner}/"):
                error(f"mcpp.toml: feature {feature!r} takes sources outside modules/{owner}/: {pattern}")
    for name, entry in libraries.items():
        if entry.get("kind") in ("builtin", "third-party") and name not in modules:
            error(f"catalog.toml: {name!r} is {entry['kind']} but modules/{name}/ does not exist")
    upstreams = ROOT / "upstreams"
    for directory in sorted(p for p in upstreams.iterdir() if p.is_dir()) if upstreams.is_dir() else []:
        if libraries.get(directory.name, {}).get("kind") != "builtin":
            error(f"upstreams/{directory.name}/: no built-in library of that name in catalog.toml")


def main() -> int:
    manifest = load_toml(ROOT / "mcpp.toml")
    check_version(manifest)
    libraries = check_catalog(load_toml(ROOT / "catalog.toml"))
    check_modules(manifest, libraries)
    for message in errors:
        print(f"error: {message}", file=sys.stderr)
    if not errors:
        print(f"ok: version {manifest['package']['version']}, {len(module_names())} libraries under modules/, "
              f"{len(libraries)} in the catalog")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
