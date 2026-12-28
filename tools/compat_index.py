#!/usr/bin/env python3
"""The compat descriptors of the collection: mcpp/index, and how it reaches mcpp-index.

    compat_index.py check [--index <mcpp-index checkout>] [--no-parse]
    compat_index.py adopt <name> [<name> ...] --index <checkout> [--ref <rev>]
    compat_index.py adopt --needed --index <checkout> [--ref <rev>]
    compat_index.py sync --index <checkout> [--version <mwrap version> --sha256 <of its tag's archive>]
                         [--acknowledge-hotfix]

The collection's built-in libraries run on `compat.<lib>` packages. The descriptors of the ones
mwrap needs, and the ones those need, are kept here, in mcpp/index/pkgs/compat/<name>.lua, and
are the source of what mcpp-index serves from pkgs/mwrap-compat/ (docs/collection.md, "compat
descriptors"; .agents/docs/2026-12-12-mwrap-mcpp-index-compat-design.md).

  check    mcpp/index is well formed and closed: every descriptor is `compat.<name>` in <name>.lua,
           carries the licence line, has no extensions.autoupdate, and `mcpp xpkg parse`s; every compat
           package a manifest of this repository names (the root manifest, the test projects, the
           templates) is there, and so is everything those descriptors depend on; every test project of
           a built-in library redirects `compat` to mcpp/index; each descriptor that is not adopted has
           its header test (modules/<lib>/tests/compat). With --index it also compares with the
           checkout: no name in both pkgs/compat and pkgs/mwrap-compat, and the mirror's SYNC.toml
           is what its files hash to.
  adopt    copy descriptors (and their compat dependencies) from a mcpp-index checkout into mcpp/index,
           without extensions.autoupdate and with the licence line. --needed takes every compat package
           this repository's manifests name.
  sync     what a submission of a mwrap version to mcpp-index needs, written into the checkout:
           pkgs/mwrap-compat/ is made a copy of mcpp/index/pkgs/compat/ (only added or changed files; a
           deletion is refused), tools/mwrap-compat/SYNC.toml records the version and the tree hash, and with
           --version pkgs/mwrap/mwrap.lua gets that version (and no extensions.autoupdate) and
           tools/mwrap-compat/LIBRARIES.toml lists the catalog's libraries for the site. The pull request is
           opened by a person. A repository administrator may, in a special case, change the mirror
           in mcpp-index directly: the pull request updates SYNC.toml (tree_sha256, and `hotfix = "<why>"`),
           `check --index` then fails until the change is made in mcpp/index too, and the next sync
           needs --acknowledge-hotfix once it has been.

The tree hash is the SHA-256 of the lines `<name>.lua NUL <sha256 of the file> LF` in name order.
"""

from __future__ import annotations

import argparse
import datetime
import hashlib
import os
import re
import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import ROOT, load_toml  # noqa: E402

INDEX = ROOT / "mcpp" / "index"
PACKAGES = INDEX / "pkgs" / "compat"
MIRROR = "pkgs/mwrap-compat"
# The notes and SYNC.toml are not in pkgs/: the site build of mcpp-index takes every file there for a package.
RECORDS = "tools/mwrap-compat"
LICENCE = "-- SPDX-License-Identifier: CC0-1.0"
NOTE = ("-- Maintained in mcpplibs/mwrap (mcpp/index) and mirrored into mcpp-index at each mwrap release;\n"
        "-- report problems and send changes there. No extensions.autoupdate: the version moves with mwrap's pins.")


# ---------------------------------------------------------------------------- descriptors

# The most lines a descriptor may have (docs/collection.md, "Short"): it says how a library is built, and what is generated
# at length is a repository's, `mcpplibs/<lib>-m`, whose release archive the descriptor names.
MOST_LINES = 2000
# Those written before there was a limit, each with the lines it has. The list becomes shorter and never longer: a number is
# lowered with its descriptor, and goes when the library has moved to its repository.
OVER_LIMIT = {
    "gmp": 5078,
    "libidn2": 2203,
    "libnl": 8187,
    "liboqs": 6969,
    "libpcap": 8598,
    "ncurses": 17300,
    "tinycc": 5998,
}


def identity(text: str) -> tuple[str, str]:
    namespace = re.search(r'^\s*namespace\s*=\s*"([^"]*)"', text, re.M)
    name = re.search(r'^\s*name\s*=\s*"([^"]*)"', text, re.M)
    return (namespace.group(1) if namespace else "", name.group(1) if name else "")


def block_end(text: str, open_at: int) -> int:
    """The index after the brace that closes the one at `open_at` (strings and comments are skipped)."""
    depth, i = 0, open_at
    while i < len(text):
        c = text[i]
        if c == "-" and text.startswith("--", i):
            i = text.find("\n", i)
            i = len(text) if i < 0 else i
            continue
        if c in "\"'":
            j = i + 1
            while j < len(text) and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    raise ValueError("unbalanced braces")


def dependencies(text: str) -> set[str]:
    """The compat packages a descriptor's `deps` tables name."""
    names: set[str] = set()
    for match in re.finditer(r"\bdeps\s*=\s*\{", text):
        body = text[match.end() - 1:block_end(text, match.end() - 1)]
        names |= set(re.findall(r'"compat\.([^"]+)"', body))
    return names


def strip_autoupdate(text: str) -> str:
    """The descriptor without `extensions.autoupdate` (and without `extensions` when that was all of it)."""
    match = re.search(r"^([ \t]*)autoupdate\s*=\s*\{", text, re.M)
    if not match:
        return text
    end = block_end(text, match.end() - 1)
    end = text.index("\n", end) + 1 if "\n" in text[end:end + 3] or text[end:end + 1] == "," else end
    text = text[:match.start()] + text[end:]
    empty = re.search(r"^[ \t]*extensions\s*=\s*\{\s*\},?[ \t]*\n(\n)?", text, re.M)
    return text[:empty.start()] + text[empty.end():] if empty else text


def with_notice(text: str) -> str:
    if text.startswith(LICENCE):
        return text
    return f"{LICENCE}\n{NOTE}\n{text}"


def tree_hash(directory: Path) -> str:
    digest = hashlib.sha256()
    for path in sorted(directory.glob("*.lua")):
        digest.update(path.name.encode() + b"\0" + hashlib.sha256(path.read_bytes()).hexdigest().encode() + b"\n")
    return digest.hexdigest()


# ---------------------------------------------------------------------------- what the repository needs

def manifest_compat(data: dict) -> set[str]:
    """The compat packages a parsed manifest names, however TOML nested the dotted keys."""
    found: set[str] = set()

    def walk(table: dict) -> None:
        for key, value in table.items():
            if key == "indices":
                continue  # [indices] compat = { path = ... } redirects the namespace; it names no package
            if key == "compat" and isinstance(value, dict):
                found.update(value)
            elif isinstance(key, str) and key.startswith("compat."):
                found.add(key[len("compat."):])
            elif isinstance(value, dict):
                walk(value)

    walk(data)
    return found


def manifests(root: Path = ROOT) -> list[Path]:
    """The manifests whose compat packages mwrap has to serve: the root, the test projects, all-features."""
    found = [root / "mcpp.toml", root / "tests" / "all-features" / "mcpp.toml"]
    found += sorted((root / "modules").glob("*/tests/mcpp.toml"))
    found += sorted((root / "modules").glob("*/tests/*/mcpp.toml"))
    return [p for p in found if p.is_file()]


def needed(root: Path = ROOT) -> set[str]:
    names: set[str] = set()
    for path in manifests(root):
        names |= manifest_compat(tomllib.loads(path.read_text(encoding="utf-8")))
    for path in sorted((root / "templates").glob("*/mcpp.toml.in")):
        names |= set(re.findall(r"\bcompat\.([A-Za-z0-9_-]+)", path.read_text(encoding="utf-8")))
    return names


def owned(packages: Path = PACKAGES) -> dict[str, str]:
    return {p.stem: p.read_text(encoding="utf-8") for p in sorted(packages.glob("*.lua"))} if packages.is_dir() else {}


def closure(names: set[str], descriptors: dict[str, str]) -> tuple[set[str], set[str]]:
    """(everything `names` reaches through descriptors' deps, the names with no descriptor)."""
    seen, missing, todo = set(), set(), sorted(names)
    while todo:
        name = todo.pop()
        if name in seen:
            continue
        seen.add(name)
        if name not in descriptors:
            missing.add(name)
            continue
        todo += sorted(dependencies(descriptors[name]) - seen)
    return seen, missing


def users(name: str, descriptors: dict[str, str]) -> set[str]:
    """`name` and the compat packages that depend on it, at any distance."""
    reached, todo = {name}, [name]
    while todo:
        current = todo.pop()
        for other, text in descriptors.items():
            if other not in reached and current in dependencies(text):
                reached.add(other)
                todo.append(other)
    return reached


# ---------------------------------------------------------------------------- check

def adopted(index: Path = INDEX) -> set[str]:
    path = index / "owned.toml"
    return set(tomllib.loads(path.read_text(encoding="utf-8")).get("adopted", [])) if path.is_file() else set()


def xpkg_parse(path: Path) -> str | None:
    mcpp = os.environ.get("MCPP", "mcpp")
    result = subprocess.run([mcpp, "xpkg", "parse", str(path)], capture_output=True, text=True)
    return None if result.returncode == 0 else (result.stderr or result.stdout).strip().splitlines()[-1]


def over_limit(descriptors: dict[str, str], allowed: dict[str, int] = OVER_LIMIT) -> list[str]:
    """What is wrong with the length of the descriptors: one that is too long, or a stale entry of `allowed`."""
    problems = []
    for name in sorted(descriptors.keys() | allowed.keys()):
        lines = descriptors[name].count("\n") if name in descriptors else 0
        label = f"mcpp/index/pkgs/compat/{name}.lua"
        if name not in allowed:
            if lines > MOST_LINES:
                problems.append(f"{label}: {lines} lines, and a descriptor has {MOST_LINES} at most: what is generated goes to the "
                                "library's own repository, mcpplibs/<lib>-m (docs/collection.md)")
        elif lines <= MOST_LINES:
            problems.append(f"{label}: within {MOST_LINES} lines or gone: take {name!r} out of OVER_LIMIT (tools/compat_index.py)")
        elif lines > allowed[name]:
            problems.append(f"{label}: {lines} lines, and it had {allowed[name]}: a descriptor over the limit does not grow")
        elif lines < allowed[name]:
            problems.append(f"{label}: {lines} lines: write that number into OVER_LIMIT (tools/compat_index.py)")
    return problems


def check(index: Path | None = None, parse: bool = True) -> list[str]:
    problems: list[str] = []
    descriptors = owned()
    where = INDEX.relative_to(ROOT).as_posix()
    if not (INDEX / "index.toml").is_file():
        problems.append(f"{where}/index.toml is missing (the index version contract: [index] min_mcpp)")
    for name, text in descriptors.items():
        label = f"{where}/pkgs/compat/{name}.lua"
        if identity(text) != ("compat", name):
            problems.append(f"{label}: declares {identity(text)}, not ('compat', {name!r}); the file is <name>.lua")
        if not text.startswith(LICENCE):
            problems.append(f"{label}: starts without `{LICENCE}`")
        if re.search(r"\bautoupdate\b\s*=", text):
            problems.append(f"{label}: has extensions.autoupdate (a descriptor kept here moves with mwrap's pins)")
        if parse and shutil.which(os.environ.get("MCPP", "mcpp")):
            failure = xpkg_parse(PACKAGES / f"{name}.lua")
            if failure:
                problems.append(f"{label}: mcpp xpkg parse: {failure}")
    problems += over_limit(descriptors)
    reached, missing = closure(needed(), descriptors)
    if missing:
        problems.append(f"{where}/pkgs/compat: no descriptor for {', '.join(sorted(missing))} (named by a manifest of "
                        "this repository, or a dependency of a descriptor; python3 tools/compat_index.py adopt)")
    for path in manifests():
        relative = path.relative_to(ROOT)
        if relative.parts[0] == "modules" and not (ROOT / "modules" / relative.parts[1] / "src").is_dir():
            continue  # a standalone library's test project: it depends on a package, not on compat
        entry = tomllib.loads(path.read_text(encoding="utf-8")).get("indices", {}).get("compat")
        target = (path.parent / entry["path"]).resolve() if isinstance(entry, dict) and "path" in entry else None
        if relative.as_posix() != "mcpp.toml" and target != INDEX.resolve():
            problems.append(f"{relative}: [indices] compat = {{ path = ... }} must point to {where} "
                            "(the test project resolves compat from this repository)")
    legacy = adopted()
    tested: set[str] = set()
    for path in sorted((ROOT / "modules").glob("*/tests/compat/mcpp.toml")):
        tested |= manifest_compat(tomllib.loads(path.read_text(encoding="utf-8")))
    for name in sorted(set(descriptors) - legacy - tested):
        problems.append(f"{where}/pkgs/compat/{name}.lua: no header test (modules/<lib>/tests/compat/ depends on "
                        f"compat.{name}); a descriptor adopted from mcpp-index is listed in {where}/owned.toml")
    for name in sorted(legacy - set(descriptors)):
        problems.append(f"{where}/owned.toml lists {name!r}, which has no descriptor")
    if index is not None:
        problems += check_checkout(index, descriptors)
    return problems


def check_checkout(index: Path, descriptors: dict[str, str]) -> list[str]:
    problems: list[str] = []
    generic, mirror = index / "pkgs" / "compat", index / MIRROR
    for name in sorted(descriptors):
        if (generic / f"{name}.lua").exists() or list((index / "pkgs").glob(f"*/compat.{name}.lua")):
            problems.append(f"compat.{name} is in mcpp-index outside {MIRROR}/ (one owner: move it with the first sync)")
    sync = index / RECORDS / "SYNC.toml"
    if mirror.is_dir():
        record = tomllib.loads(sync.read_text(encoding="utf-8")) if sync.is_file() else {}
        recorded = record.get("tree_sha256")
        if record.get("hotfix"):
            problems.append(f"{RECORDS}/SYNC.toml records a hotfix made in mcpp-index ({record['hotfix']}): "
                            "make the same change in mcpp/index")
        if recorded != tree_hash(mirror):
            problems.append(f"{MIRROR}/ is not what {RECORDS}/SYNC.toml records (edited by hand, or SYNC.toml is stale)")
        extra = sorted(p.stem for p in mirror.glob("*.lua") if p.stem not in descriptors)
        if extra:
            problems.append(f"{MIRROR}/ has descriptors that mcpp/index does not: {', '.join(extra)} "
                            "(a change made in mcpp-index: bring it here; a deletion is refused)")
    return problems


# ---------------------------------------------------------------------------- adopt and sync

def read_from(index: Path, name: str, ref: str | None) -> str:
    candidates = [f"pkgs/compat/{name}.lua", f"{MIRROR}/{name}.lua", f"pkgs/{name[0]}/compat.{name}.lua"]
    if ref:
        listing = subprocess.run(["git", "-C", str(index), "ls-tree", "-r", "--name-only", ref, "pkgs"],
                                 capture_output=True, text=True, check=True).stdout.split()
        candidates += [p for p in listing if p.endswith(f"/compat.{name}.lua")]
        for path in candidates:
            if path in listing:
                return subprocess.run(["git", "-C", str(index), "show", f"{ref}:{path}"], capture_output=True,
                                      text=True, check=True).stdout
    else:
        candidates += [p.relative_to(index).as_posix() for p in (index / "pkgs").glob(f"*/compat.{name}.lua")]
        for path in candidates:
            if (index / path).is_file():
                return (index / path).read_text(encoding="utf-8")
    raise SystemExit(f"compat.{name}: no descriptor in {index}" + (f" at {ref}" if ref else ""))


def adopt(names: list[str], index: Path, ref: str | None, packages: Path = PACKAGES) -> list[str]:
    taken: dict[str, str] = {}
    todo = sorted(names)
    while todo:
        name = todo.pop()
        if name in taken:
            continue
        text = read_from(index, name, ref)
        if identity(text) != ("compat", name):
            raise SystemExit(f"compat.{name}: the descriptor declares {identity(text)}")
        taken[name] = with_notice(strip_autoupdate(text))
        todo += sorted(dependencies(text) - set(taken))
    packages.mkdir(parents=True, exist_ok=True)
    for name, text in sorted(taken.items()):
        (packages / f"{name}.lua").write_text(text, encoding="utf-8", newline="\n")
    return sorted(taken)


def add_version(text: str, version: str, sha256: str) -> str:
    """mwrap.lua with `version` added under xpm.linux, after the last entry, which it copies."""
    start = text.index("linux = {", text.index("xpm"))
    end = block_end(text, text.index("{", start))
    body = text[start:end]
    entries = list(re.finditer(r'^( +)\["([^"]+)"\] = \{', body, re.M))
    if any(m.group(2) == version for m in entries):
        return text
    last = entries[-1]
    stop = block_end(body, last.end() - 1)
    stop = body.index("\n", stop) + 1 if body[stop:stop + 1] == "," else stop
    entry = body[last.start():stop]
    entry = entry.replace(last.group(2), version)
    entry = re.sub(r'(sha256\s*=\s*)"[0-9a-f]{64}"', rf'\1"{sha256}"', entry)
    return text[:start] + body[:stop] + ("" if entry.endswith("\n") else "\n") + entry + body[stop:] + text[end:]


def library_list(catalog: Path, recorded: Path, today: str) -> str:
    """LIBRARIES.toml: the catalog's libraries, each with the day a release first carried it (a recorded day is kept).

    The collection is one package to mcpp-index; its site reads this list to count the libraries.
    """
    days: dict[str, str] = {}
    if recorded.is_file():
        data = tomllib.loads(recorded.read_text(encoding="utf-8"))
        days = {**data.get("builtin", {}), **data.get("standalone", {})}
    rows = tomllib.loads(catalog.read_text(encoding="utf-8"))["library"]
    lines = ["# Written by tools/compat_index.py sync (mcpplibs/mwrap). Do not edit.",
             "# The libraries of the mwrap collection and the day a release first carried each."]
    for kind in ("builtin", "standalone"):
        lines += ["", f"[{kind}]"]
        lines += [f'"{name}" = "{days.get(name, today)}"'
                  for name in sorted(row["name"] for row in rows if row["kind"] == kind)]
    return "\n".join(lines) + "\n"


def sync(index: Path, version: str | None, sha256: str | None, packages: Path = PACKAGES,
         acknowledge_hotfix: bool = False, catalog: Path = ROOT / "catalog.toml") -> list[str]:
    descriptors = owned(packages)
    record = index / RECORDS / "SYNC.toml"
    if record.is_file() and tomllib.loads(record.read_text(encoding="utf-8")).get("hotfix") and not acknowledge_hotfix:
        raise SystemExit(f"{RECORDS}/SYNC.toml records a hotfix made in mcpp-index: make the same change in mcpp/index, "
                         "then sync with --acknowledge-hotfix (the mirror is overwritten)")
    problems = check_checkout(index, descriptors)
    problems = [p for p in problems if "SYNC.toml" not in p and "mcpp/index does not" not in p and "hotfix" not in p]
    if any(" outside " in p for p in problems):
        raise SystemExit("\n".join(problems))
    removed = sorted(p.stem for p in (index / MIRROR).glob("*.lua") if p.stem not in descriptors) \
        if (index / MIRROR).is_dir() else []
    if removed:
        raise SystemExit(f"{MIRROR}/ has {', '.join(removed)}, which mcpp/index does not: a deletion is not synced; "
                         "bring the change back to mcpp/index first")
    mirror = index / MIRROR
    mirror.mkdir(parents=True, exist_ok=True)
    changed = []
    for name, text in descriptors.items():
        target = mirror / f"{name}.lua"
        if not target.exists() or target.read_text(encoding="utf-8") != text:
            target.write_text(text, encoding="utf-8", newline="\n")
            changed.append(name)
    if version:
        if not sha256 or not re.fullmatch(r"[0-9a-f]{64}", sha256):
            raise SystemExit("--version needs --sha256: the SHA-256 of the archive of the tag v<version>")
        target = next((p for p in (index / "pkgs" / "mwrap" / "mwrap.lua", index / "pkgs" / "m" / "mwrap.lua") if p.is_file()),
                      index / "pkgs" / "mwrap" / "mwrap.lua")
        target.write_text(add_version(strip_autoupdate(target.read_text(encoding="utf-8")), version, sha256),
                          encoding="utf-8", newline="\n")
    (index / RECORDS).mkdir(parents=True, exist_ok=True)
    if version:
        record = index / RECORDS / "LIBRARIES.toml"
        today = datetime.datetime.now(datetime.timezone.utc).date().isoformat()
        record.write_text(library_list(catalog, record, today), encoding="utf-8", newline="\n")
    (index / RECORDS / "README.md").write_text(
        "# pkgs/mwrap-compat (the notes are here, not in pkgs/: the site's build takes every file of pkgs/ for a package)\n\n"
        "The `compat.*` packages that the mwrap collection needs. They are written in\n"
        "[mcpplibs/mwrap](https://github.com/mcpplibs/mwrap) (`mcpp/index`) and copied to `pkgs/mwrap-compat/` by\n"
        "`tools/compat_index.py sync` when a mwrap version is submitted: do not edit them there, and report problems or\n"
        "send changes to mwrap. `SYNC.toml` (here) records the version and the hash of that directory, and\n"
        "`LIBRARIES.toml` the libraries of the collection, which the site counts.\n", encoding="utf-8")
    (index / RECORDS / "SYNC.toml").write_text(
        "# Written by tools/compat_index.py sync (mcpplibs/mwrap). Do not edit.\n"
        'source      = "mcpplibs/mwrap"\n' + (f'version     = "{version}"\n' if version else "") +
        f"files       = {len(descriptors)}\n" + f'tree_sha256 = "{tree_hash(mirror)}"\n', encoding="utf-8")
    return changed


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=("check", "adopt", "sync"))
    parser.add_argument("names", nargs="*")
    parser.add_argument("--index", type=Path, help="a mcpp-index checkout")
    parser.add_argument("--ref", help="adopt: read the descriptors at this revision of the checkout")
    parser.add_argument("--needed", action="store_true", help="adopt: every compat package the manifests name")
    parser.add_argument("--no-parse", action="store_true", help="check: skip `mcpp xpkg parse`")
    parser.add_argument("--version")
    parser.add_argument("--sha256")
    parser.add_argument("--acknowledge-hotfix", action="store_true")
    arguments = parser.parse_args()
    if arguments.command == "check":
        problems = check(arguments.index, parse=not arguments.no_parse)
        for problem in problems:
            print(f"error: {problem}", file=sys.stderr)
        if not problems:
            print(f"ok: {len(owned())} compat descriptors in mcpp/index")
        return 1 if problems else 0
    if arguments.index is None:
        parser.error(f"{arguments.command} needs --index <mcpp-index checkout>")
    if arguments.command == "adopt":
        names = sorted(needed()) if arguments.needed else arguments.names
        if not names:
            parser.error("adopt: name the packages, or --needed")
        taken = adopt(names, arguments.index, arguments.ref)
        print(f"adopted {len(taken)} descriptors into mcpp/index/pkgs/compat/ (list the new ones in owned.toml)")
        return 0
    changed = sync(arguments.index, arguments.version, arguments.sha256, acknowledge_hotfix=arguments.acknowledge_hotfix)
    print(f"synced into {arguments.index}: {len(changed)} descriptors written ({', '.join(changed) or 'none'})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
