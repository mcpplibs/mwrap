#!/usr/bin/env python3
"""Start a library of the collection: its directory, feature, catalog entry and records.

    new_lib.py builtin <lib> --title T --category C --compat-version V --source URL --sha256 H
                       --license SPDX --header PATH [--header PATH ...] --prefix P [--prefix P ...]
                       (a C++ library: --namespace NS [--namespace NS ...] [--exclude-namespace NS ...] [--std c++23],
                       --prefix then names the macros only)
                       [--include DIR ...] --document PATH [--document PATH ...]
                       [--associate-maintainer LOGIN | --maintainer LOGIN]
                       [--candidate]
    new_lib.py standalone <lib> [--title T --category C --version V --upstream U] [--sub-feature NAME ...]
                       (the options only for a wrapper the catalog does not list yet; --sub-feature mirrors a feature of the
                       package, `<lib>-NAME`, which implies <lib> and forwards to the package's NAME)

A built-in library is wrapped here; a standalone one is a complex wrapper of its own repository
mcpplibs/<lib>-m (vendored sources, build.mcpp, patches, build-time tools), kept there and forwarded
here as a feature. A wrapper that has a repository already, official or personal, is brought in with
tools/migrate_repo.py instead. A developer's own <owner>/<lib>-m is only listed: a catalog entry, no
feature (docs/contributing.md).

What it writes (it refuses to touch a library that exists):

- builtin      modules/<lib>/{surface.toml, tests/}, upstreams/<lib>/upstream.toml and the
               --document files copied from the unpacked archive, then the drafts of
               src/<lib>.cppm and src/macros.cppm (tools/surface.py skeleton); --source-file
               adds a module-side source to the feature, and --patch / --patch-root put
               mcpp's dependency-edge patch fields on [feature-deps.<lib>];
- standalone   modules/<lib>/README.md (the package, its repository, the feature; fill in what a user of the feature
               must know) and the feature `<lib> = []` with [feature-deps.<lib>] pinned to --version (or the
               catalog's version for a wrapper it lists already), and a sub-feature `<lib>-NAME` for each --sub-feature;
               a test project is optional, by hand;

and for both the feature and [feature-deps.<lib>] in mcpp.toml and the [[library]] entry in
catalog.toml (a standalone wrapper the catalog lists already keeps its entry; --candidate marks
a built-in one to be tested before the decision to admit it). A built-in library's documents are
deployed by the root manifest's glob `upstreams/*/**`, with nothing to add. Paths of --header,
--include and --document are inside the archive (for example cJSON-1.7.19/cJSON.h).

Then: review the drafts, write the tests and a template (templates/<lib>/) of a built-in library, run
`python3 tools/surface.py check <lib>` (built in), `python3 tools/test_module.py <lib>`,
`python3 tools/gen_umbrella.py`, `python3 tools/check_repo.py` and `python3 tools/gen_readme.py`. docs/contributing.md is the
whole procedure.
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
from mwrap_repo import MODULE_NAME, MTEST_VERSION, ROOT, load_toml  # noqa: E402
import surface  # noqa: E402


def toml_list(values: list[str]) -> str:
    return "[" + ", ".join(json.dumps(v) for v in values) + "]"


def write(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")
    print(f"wrote {path.relative_to(ROOT)}")


def tests(lib: str, comment: str, indices: bool = False) -> None:
    redirect = ('\n# compat comes from this repository (docs/collection.md, "compat descriptors"), not from the published index.\n'
                '[indices]\ncompat = { path = "../../../mcpp/index" }\n') if indices else ""
    write(ROOT / "modules" / lib / "tests" / "mcpp.toml", f"""# The tests of the {lib} feature: a consumer of the collection, by path.{comment}
[package]
name    = "{lib}-tests"
version = "0.0.0"

[dependencies]
mcpplibs.mwrap = {{ path = "../../..", features = ["{lib}"] }}

[dev-dependencies]
mcpplibs.mtest = "{MTEST_VERSION}"

[test]
# The sources are beside this manifest.
discover = ["*.cpp"]
{redirect}""")
    write(ROOT / "modules" / lib / "tests" / f"{lib}_test.cpp", f"""// TODO: exercise a real contract of the library through the module: mtest's cases, one `UTest` for each
// behaviour (see modules/lua/tests, docs/contributing.md "Tests").
import mcpplibs.mwrap.{lib};
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest first_contract{{"a first contract", [] {{ expect(false) << "write the test"; }}}};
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


def add_subfeature(lib: str, package: str, name: str) -> None:
    """`<lib>-<name>`: the package's own feature of that name, which implies the library and forwards to the package."""
    path = ROOT / "mcpp.toml"
    text = path.read_text(encoding="utf-8")
    features_end = text.index("\n\n", text.index("[features]"))
    feature = f"{lib}-{name}"
    text = text[:features_end] + f'\n{feature} = {{ implies = ["{lib}"], forward = ["{package}/{name}"] }}' + text[features_end:]
    path.write_text(text, encoding="utf-8")
    print(f"added the sub-feature {feature} to mcpp.toml")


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
    if arguments.namespace:  # a C++ library: Clang reads the declarations of these namespaces (tools/surface.py)
        text = text.replace("\nheaders ", f'\nlang     = "c++"\nstd      = "{arguments.std or "c++23"}"\nheaders ', 1)
        text += (f"namespaces         = {toml_list(arguments.namespace)}\n"
                 f"exclude-namespaces = {toml_list(arguments.exclude_namespace)}\n")
    if inline_upstream:
        text += f'\n[upstream]\nsource = "{arguments.source}"\nsha256 = "{arguments.sha256}"\n'
    text += "\n[skip]\n# NAME = \"why it is left out\"\n"
    write(ROOT / "modules" / lib / "surface.toml", text)


def document_url(source: str, file: str) -> str | None:
    """The page of a file of the archive on GitHub, from the archive's address (`.../archive/<ref>.tar.gz`,
    `.../archive/refs/tags/<tag>.tar.gz`); None for another host, which the author writes by hand."""
    found = re.fullmatch(r"https://github\.com/([^/]+/[^/]+)/archive/(?:refs/tags/)?([^/]+?)\.(?:tar\.gz|zip)", source)
    return f"https://github.com/{found.group(1)}/blob/{found.group(2)}/{file}" if found else None


def builtin(lib: str, arguments: argparse.Namespace) -> None:
    archive = surface.fetch(arguments.source, arguments.sha256)
    record = [f"# Where modules/{lib} comes from. tools/check_repo.py checks the documents below.",
              f'name     = "{arguments.title}"', f'version  = "{arguments.upstream or arguments.compat_version}"',
              f'license  = "{arguments.license}"', f'source   = "{arguments.source}"',
              f'sha256   = "{arguments.sha256}"', f'provider = "compat.{lib}@{arguments.compat_version}"']
    for document in arguments.document:
        inside = Path(document)
        kept = Path(lib, *inside.parts[1:])  # upstreams/<lib>/<lib>/<file>, without the archive's top directory
        target = ROOT / "upstreams" / lib / kept
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(archive / inside, target)
        url = document_url(arguments.source, Path(*inside.parts[1:]).as_posix())
        record += ["", "[[document]]", f'path   = "{kept.as_posix()}"',
                   f'source = "{url or "TODO: the URL of " + kept.as_posix() + " at the release tag"}"',
                   f'sha256 = "{hashlib.sha256(target.read_bytes()).hexdigest()}"']
    write(ROOT / "upstreams" / lib / "upstream.toml", "\n".join(record) + "\n")
    surface_toml(lib, arguments, inline_upstream=False)
    tests(lib, "", indices=True)
    sources = [f"modules/{lib}/src/*.cppm", *(f"modules/{lib}/src/{s}" for s in arguments.source_file)]
    patch = arguments.patch
    if patch:
        fields = {"version": arguments.compat_version, "patches": patch}
        if arguments.patch_root:
            fields["patch_root"] = arguments.patch_root
        dependency = f"compat.{lib} = {{ " + ", ".join(f"{k} = {toml_list(v) if isinstance(v, list) else json.dumps(v)}" for k, v in fields.items()) + " }"
    else:
        dependency = f'compat.{lib} = "{arguments.compat_version}"'
    add_feature(lib, f'{{ sources = {toml_list(sources)} }}', dependency)
    add_catalog({"name": lib, "title": arguments.title, "category": arguments.category, "kind": "builtin",
                 "upstream": arguments.upstream or arguments.compat_version,
                 "status": "candidate" if arguments.candidate else None,
                 "maintainers": arguments.maintainer or None,
                 "associate-maintainers": arguments.associate_maintainer or None})
    surface.skeleton(lib, f"mcpplibs.mwrap.{lib}")
    if not (ROOT / "mcpp" / "index" / "pkgs" / "compat" / f"{lib}.lua").is_file():
        print(f"compat.{lib} has no descriptor in mcpp/index/pkgs/compat/: write {lib}.lua there (a header test goes in "
              f"modules/{lib}/tests/compat/), or `python3 tools/compat_index.py adopt {lib} --index <mcpp-index checkout>`")


STANDALONE_README = """# {lib}

{title}: TODO one sentence on what it is. A standalone library: a complex wrapper that is kept, built and tested in its own
repository, [{repo}](https://github.com/{repo}), as the package `{package}`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["{lib}"]`. The feature depends on the package at the release that `[feature-deps.{lib}]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.{subfeatures}
- Use it: `import mcpplibs.mwrap.{lib};` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `{package}` itself.
- TODO what a user of the feature must know: a platform it lacks (then NOT_ON in tools/mwrap_repo.py), a license, a feature
  of the package that is not on by default. Name no version: the pin is the one place.

This directory holds only this file.
"""


def standalone(lib: str, arguments: argparse.Namespace, listed: dict | None) -> None:
    """A complex wrapper of its own repository becomes a feature; the catalog may list it already."""
    version = arguments.version or (listed or {}).get("version")
    repo = (listed or {}).get("repo", f"mcpplibs/{lib}-m")
    if repo.split("/")[0].lower() != "mcpplibs":
        raise SystemExit(f"{repo} is a developer's repository: the collection lists it (a catalog entry, no feature) and "
                         "locks the version only of a repository of mcpplibs")
    sub_text = ""
    if arguments.sub_feature:
        names = ", ".join(f"`{lib}-{n}`" for n in arguments.sub_feature)
        sub_text = (f"\n- The package's own features are the sub-features {names}: each turns on the package's feature of the\n"
                    "  same name. TODO say what each is for.")
    write(ROOT / "modules" / lib / "README.md",
          STANDALONE_README.format(lib=lib, title=(listed or {}).get("title") or arguments.title, repo=repo,
                                   package=f"mcpplibs.mwrap.{lib}", subfeatures=sub_text))
    if re.fullmatch(r"\d+(\.\d+)*", version):
        pin = f'mcpplibs.mwrap.{lib} = "{version}"'
    else:  # mcpp --strict refuses a version string that is not a range: pin the release tag
        pin = f'mcpplibs.mwrap.{lib} = {{ git = "https://github.com/{repo}.git", tag = "mwrap-{version}" }}'
    add_feature(lib, "[]", pin)
    for name in arguments.sub_feature:
        add_subfeature(lib, f"mcpplibs.mwrap.{lib}", name)
    if listed is None:
        add_catalog({"name": lib, "title": arguments.title, "category": arguments.category, "kind": "standalone",
                     "package": f"mcpplibs.mwrap.{lib}", "version": version,
                     "upstream": arguments.upstream, "repo": f"mcpplibs/{lib}-m"})


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("kind", choices=("builtin", "standalone"))
    parser.add_argument("lib")
    parser.add_argument("--title")
    parser.add_argument("--category")
    for option in ("--compat-version", "--source", "--sha256", "--license", "--version", "--upstream"):
        parser.add_argument(option)
    parser.add_argument("--candidate", action="store_true",
                        help="builtin: tested here before the decision to admit it (status = candidate)")
    parser.add_argument("--std", help="builtin, a C++ library: the language standard Clang reads the headers in")
    for option in ("--header", "--include", "--prefix", "--document", "--maintainer", "--associate-maintainer",
                   "--namespace", "--exclude-namespace", "--source-file", "--patch", "--sub-feature"):
        parser.add_argument(option, action="append", default=[])
    parser.add_argument("--patch-root", help="builtin: patch_root for the dependency edge")
    arguments = parser.parse_args()
    lib = arguments.lib
    if not MODULE_NAME.match(lib):
        raise SystemExit(f"{lib}: a library name is a module name segment ([a-z][a-z0-9_]*)")
    catalog = load_toml(ROOT / "catalog.toml")
    listed = next((e for e in catalog.get("library", []) if e["name"] == lib), None)
    # A standalone wrapper the catalog lists without a feature yet is the one case of an existing name.
    promoting = arguments.kind == "standalone" and listed is not None and listed.get("kind") == "standalone"
    if (ROOT / "modules" / lib).exists() or (listed is not None and not promoting):
        raise SystemExit(f"{lib}: already a library of the collection")
    categories = [c["id"] for c in catalog.get("category", [])]
    if not promoting and arguments.category not in categories:
        raise SystemExit(f"--category must be one of {', '.join(categories)} (catalog.toml); a library that fits none: "
                         "add a [[category]] there in the same pull request")
    needed = {"builtin": ("title", "compat_version", "source", "sha256", "license", "header", "prefix", "document"),
              "standalone": () if promoting else ("title", "version", "upstream")}
    missing = [name for name in needed[arguments.kind]
               if not getattr(arguments, name) and not (name == "prefix" and arguments.namespace)]
    if missing:
        raise SystemExit(f"{arguments.kind} needs: {', '.join('--' + m.replace('_', '-') for m in missing)}")
    if arguments.kind == "standalone":
        standalone(lib, arguments, listed)
    else:
        builtin(lib, arguments)
    return 0


if __name__ == "__main__":
    sys.exit(main())
