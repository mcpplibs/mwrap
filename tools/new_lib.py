#!/usr/bin/env python3
"""Start a library of the collection: its directory, feature, catalog entry and records.

    new_lib.py builtin <lib> --title T --category C --compat-version V --source URL --sha256 H
                       --license SPDX --header PATH [--header PATH ...] --prefix P [--prefix P ...]
                       [--include DIR ...] --document PATH [--document PATH ...] [--maintainer M]
    new_lib.py official <lib> [--title T --category C --version V --upstream U]
                       (the options only for a wrapper the catalog does not list yet)
    new_lib.py third-party <lib> --title T --category C --package <owner>.mwrap.<lib> --version V
                       --upstream U --repo <owner>/<repo> --header PATH --prefix P [--maintainer M]
                       --source URL --sha256 H

What it writes (it refuses to touch a library that exists):

- builtin      modules/<lib>/{surface.toml, tests/}, upstreams/<lib>/upstream.toml and the
               --document files copied from the unpacked archive, then the drafts of
               src/<lib>.cppm and src/macros.cppm (tools/surface.py skeleton);
- official     modules/<lib>/tests/;
- third-party  modules/<lib>/{surface.toml, layer.toml, tests/}, then the naming layer
               (tools/layer.py);

and for every kind the feature and [feature-deps.<lib>] in mcpp.toml and the [[library]] entry
in catalog.toml (`--candidate` marks a third party a candidate; an official wrapper the catalog already
lists keeps its entry). A built-in library's documents are deployed by the root manifest's glob
`upstreams/*/**`, with nothing to add. Paths of --header, --include and --document are inside
the archive (for example cJSON-1.7.19/cJSON.h).

Then: review the drafts, write the tests, run `python3 tools/surface.py check <lib>`,
`python3 tools/test_module.py <lib>`, `python3 tools/check_repo.py` and
`python3 tools/gen_readme.py`. docs/contributing.md is the whole procedure.
"""

from __future__ import annotations

import argparse
import re
import hashlib
import json
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import MODULE_NAME, ROOT, load_toml  # noqa: E402
import surface  # noqa: E402


def toml_list(values: list[str]) -> str:
    return "[" + ", ".join(json.dumps(v) for v in values) + "]"


def write(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")
    print(f"wrote {path.relative_to(ROOT)}")


def tests(lib: str, comment: str) -> None:
    write(ROOT / "modules" / lib / "tests" / "mcpp.toml", f"""# The tests of the {lib} feature: a consumer of the collection, by path.{comment}
[package]
name    = "{lib}-tests"
version = "0.0.0"

[dependencies]
mcpplibs.mwrap = {{ path = "../../..", features = ["{lib}"] }}
""")
    write(ROOT / "modules" / lib / "tests" / "tests" / f"{lib}_test.cpp", f"""// TODO: exercise a real contract of the library through the module (see modules/cjson/tests).
import mcpplibs.mwrap.{lib};

int main() {{ return 0; }}
""")


def add_feature(lib: str, body: str, deps: str) -> None:
    path = ROOT / "mcpp.toml"
    text = path.read_text(encoding="utf-8")
    features_end = text.index("\n\n", text.index("[features]"))
    text = text[:features_end] + f"\n{lib.ljust(11)} = {body}" + text[features_end:]
    # Before the deploy entries and the comment block that heads them.
    anchor = text.index("\n[[runtime.deploy]]") if "\n[[runtime.deploy]]" in text else len(text)
    while text.rfind("\n", 0, anchor) >= 0 and text[text.rfind("\n", 0, anchor) + 1:anchor].startswith("#"):
        anchor = text.rfind("\n", 0, anchor)
    text = text[:anchor].rstrip("\n") + f"\n\n[feature-deps.{lib}]\n{deps}\n" + text[anchor:]
    path.write_text(text, encoding="utf-8")
    print(f"added the feature {lib} to mcpp.toml")


def add_catalog(fields: dict[str, object]) -> None:
    path = ROOT / "catalog.toml"
    width = max(len(k) for k in fields)
    lines = ["", "[[library]]"]
    for key, value in fields.items():
        if value is None:
            continue
        lines.append(f"{key.ljust(width)} = {toml_list(value) if isinstance(value, list) else json.dumps(value)}")
    path.write_text(path.read_text(encoding="utf-8").rstrip("\n") + "\n" + "\n".join(lines) + "\n", encoding="utf-8")
    print(f"added {fields['name']} to catalog.toml")


def surface_toml(lib: str, arguments: argparse.Namespace, inline_upstream: bool) -> None:
    text = (f"# The export audit (tools/surface.py check {lib}).\n"
            f"headers  = {toml_list(arguments.header)}\n"
            f"include  = {toml_list(arguments.include or sorted({str(Path(h).parent) for h in arguments.header}))}\n"
            f"prefixes = {toml_list(arguments.prefix)}\n")
    if inline_upstream:
        text += f'\n[upstream]\nsource = "{arguments.source}"\nsha256 = "{arguments.sha256}"\n'
    text += "\n[skip]\n# NAME = \"why it is left out\"\n"
    write(ROOT / "modules" / lib / "surface.toml", text)


def builtin(lib: str, arguments: argparse.Namespace) -> None:
    archive = surface.fetch(arguments.source, arguments.sha256)
    record = [f"# Where modules/{lib} comes from. tools/check_repo.py checks the documents below.",
              f'name     = "{arguments.title}"', f'version  = "{arguments.upstream or arguments.compat_version}"',
              f'license  = "{arguments.license}"', f'source   = "{arguments.source}"',
              f'sha256   = "{arguments.sha256}"', f'provider = "compat.{lib}@{arguments.compat_version}"']
    for document in arguments.document:
        inside = Path(document)
        kept = Path(*inside.parts[1:])  # without the archive's top directory
        target = ROOT / "upstreams" / lib / kept
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(archive / inside, target)
        record += ["", "[[document]]", f'path   = "{kept.as_posix()}"',
                   f'source = "TODO: the URL of {kept.as_posix()} at the release tag"',
                   f'sha256 = "{hashlib.sha256(target.read_bytes()).hexdigest()}"']
    write(ROOT / "upstreams" / lib / "upstream.toml", "\n".join(record) + "\n")
    surface_toml(lib, arguments, inline_upstream=False)
    tests(lib, "")
    add_feature(lib, f'{{ sources = ["modules/{lib}/src/*.cppm"] }}', f'compat.{lib} = "{arguments.compat_version}"')
    add_catalog({"name": lib, "title": arguments.title, "category": arguments.category, "kind": "builtin",
                 "upstream": arguments.upstream or arguments.compat_version,
                 "maintainers": arguments.maintainer or None})
    surface.skeleton(lib, f"mcpplibs.mwrap.{lib}")


def official(lib: str, arguments: argparse.Namespace, listed: dict | None) -> None:
    """A wrapper of its own repository becomes a feature; the catalog may list it already."""
    version = arguments.version or (listed or {}).get("version")
    tests(lib, f"\n# The library is the official package mcpplibs.mwrap.{lib}; the tests check the feature brings it.")
    if re.fullmatch(r"\d+(\.\d+)*", version):
        pin = f'mcpplibs.mwrap.{lib} = "{version}"'
    else:  # mcpp --strict refuses a version string that is not a range: pin the release tag
        repo = (listed or {}).get("repo", f"mcpplibs/{lib}-m")
        pin = f'mcpplibs.mwrap.{lib} = {{ git = "https://github.com/{repo}.git", tag = "mwrap-{version}" }}'
    add_feature(lib, "[]", pin)
    if listed is None:
        add_catalog({"name": lib, "title": arguments.title, "category": arguments.category, "kind": "official",
                     "package": f"mcpplibs.mwrap.{lib}", "version": version,
                     "upstream": arguments.upstream, "repo": f"mcpplibs/{lib}-m"})


def third_party(lib: str, arguments: argparse.Namespace) -> None:
    owner = arguments.package.split(".mwrap.")[0]
    if not arguments.package.endswith(f".mwrap.{lib}") or owner.startswith("mcpplibs"):
        raise SystemExit(f"--package must be <owner>.mwrap.{lib}, outside mcpplibs")
    surface_toml(lib, arguments, inline_upstream=True)
    write(ROOT / "modules" / lib / "layer.toml",
          f'# A certified third-party library, rendered by tools/layer.py.\n'
          f'title  = "{arguments.title}"\nmodule = "{arguments.package}"\n'
          f'macros = "{arguments.package.replace(".", "::")}::macros"\n')
    tests(lib, "")
    add_feature(lib, f'{{ sources = ["modules/{lib}/src/*.cppm"] }}',
                f'{arguments.package} = {{ git = "https://github.com/{arguments.repo}.git", tag = "mwrap-{arguments.version}" }}')
    add_catalog({"name": lib, "title": arguments.title, "category": arguments.category, "kind": "third-party",
                 "package": arguments.package, "version": arguments.version, "upstream": arguments.upstream,
                 "repo": arguments.repo, "status": "candidate" if arguments.candidate else None, "maintainers": arguments.maintainer or None})
    import layer  # noqa: PLC0415  (after the files it reads exist)
    for path, text in layer.render(lib).items():
        write(path, text)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("kind", choices=("builtin", "official", "third-party"))
    parser.add_argument("lib")
    parser.add_argument("--title")
    parser.add_argument("--category")
    for option in ("--compat-version", "--source", "--sha256", "--license", "--version", "--upstream",
                   "--package", "--repo"):
        parser.add_argument(option)
    parser.add_argument("--candidate", action="store_true",
                        help="third-party: tested here before the decision to admit it (status = candidate)")
    for option in ("--header", "--include", "--prefix", "--document", "--maintainer"):
        parser.add_argument(option, action="append", default=[])
    arguments = parser.parse_args()
    lib = arguments.lib
    if not MODULE_NAME.match(lib):
        raise SystemExit(f"{lib}: a library name is a module name segment ([a-z][a-z0-9_]*)")
    catalog = load_toml(ROOT / "catalog.toml")
    listed = next((e for e in catalog.get("library", []) if e["name"] == lib), None)
    # An official wrapper the catalog lists without a feature yet is the one case of an existing name.
    promoting = arguments.kind == "official" and listed is not None and listed.get("kind") == "official"
    if (ROOT / "modules" / lib).exists() or (listed is not None and not promoting):
        raise SystemExit(f"{lib}: already a library of the collection")
    categories = [c["id"] for c in catalog.get("category", [])]
    if not promoting and arguments.category not in categories:
        raise SystemExit(f"--category must be one of {', '.join(categories)}")
    needed = {"builtin": ("title", "compat_version", "source", "sha256", "license", "header", "prefix", "document"),
              "official": () if promoting else ("title", "version", "upstream"),
              "third-party": ("title", "package", "version", "upstream", "repo", "header", "prefix", "source", "sha256")}
    missing = [name for name in needed[arguments.kind] if not getattr(arguments, name)]
    if missing:
        raise SystemExit(f"{arguments.kind} needs: {', '.join('--' + m.replace('_', '-') for m in missing)}")
    if arguments.kind == "official":
        official(lib, arguments, listed)
    else:
        {"builtin": builtin, "third-party": third_party}[arguments.kind](lib, arguments)
    return 0


if __name__ == "__main__":
    sys.exit(main())
