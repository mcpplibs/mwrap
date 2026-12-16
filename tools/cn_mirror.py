#!/usr/bin/env python3
"""Plan and verify CN source mirrors for the collection's compat descriptors.

    cn_mirror.py plan <lib>[@<version>] ... [--out target/cn/plan.json]
    cn_mirror.py verify <lib>[@<version>] ...

A compat descriptor in mcpp/index/pkgs/compat/<lib>.lua names its upstream archive as a plain
GLOBAL string or a `{ GLOBAL = ..., CN = ... }` table. This tool reads the version entries and
builds a `gitany mirror` plan for the gitcode `mcpp-res` organization (the CN mirror convention
of mcpp-index docs/cn-mirror.md):

- `plan` downloads each GLOBAL archive into target/cn/ (twice, checking the descriptor's
  sha256), derives the repo slug, release tag and asset name (`<slug>-<version>.<ext>`), and
  writes the JSON plan. An entry that already has CN gets a verify-only asset step (no path).
  The tool never runs gitany; the maintainer runs `gitany mirror --plan ... --dry-run`, then
  without `--dry-run`, then `--verify`.
- `verify` reads each CN url and compares the downloaded bytes' sha256 with the descriptor's.

Only the Python standard library is used; no network request happens for a version whose
descriptor has no GLOBAL url, and the parsing/planning functions are importable for the tests.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
import urllib.error
import urllib.request
from pathlib import Path
from typing import Callable

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import ROOT  # noqa: E402

PACKAGES = ROOT / "mcpp" / "index" / "pkgs" / "compat"
CN_BASE = "https://gitcode.com/mcpp-res"


# ---------------------------------------------------------------------------- descriptor reading

def _block_end(text: str, open_at: int) -> int:
    """The index after the brace closing the one at open_at (strings and comments skipped)."""
    depth, i, n = 0, open_at, len(text)
    while i < n:
        c = text[i]
        if c == "-" and text.startswith("--", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            continue
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    raise ValueError("unbalanced braces")


def _without_comments(text: str) -> str:
    return re.sub(r"--[^\n]*", "", text)


def version_entries(text: str) -> list[dict[str, object]]:
    """Every version entry of the descriptor's xpm table with its url and sha256."""
    match = re.search(r"(?m)^\s*xpm\s*=\s*\{", text)
    if not match:
        return []
    end = _block_end(text, text.index("{", match.start()))
    section = _without_comments(text[text.index("{", match.start()):end])
    entries: list[dict[str, object]] = []
    at = 0
    while True:
        found = re.search(r'\["([^"]+)"\]\s*=\s*\{', section[at:])
        if not found:
            break
        start = at + found.end() - 1
        stop = _block_end(section, start)
        body = section[start:stop]
        at = stop
        sha = re.search(r'\bsha256\s*=\s*"([0-9a-f]{64})"', body)
        if not sha:
            continue
        plain = re.search(r'\burl\s*=\s*"([^"]+)"', body)
        global_url = re.search(r'\bGLOBAL\s*=\s*"([^"]+)"', body)
        cn_url = re.search(r'\bCN\s*=\s*"([^"]+)"', body)
        if not (plain or global_url):
            continue
        entries.append({
            "version": found.group(1),
            "sha256": sha.group(1),
            "global": plain.group(1) if plain else global_url.group(1),
            "cn": cn_url.group(1) if cn_url else None,
        })
    # xpm.macosx/windows commonly repeat `ref = "linux"` without a sha256, so every real
    # version entry can appear under more than one OS; keep the first of each version.
    unique: dict[str, dict[str, object]] = {}
    for entry in entries:
        unique.setdefault(str(entry["version"]), entry)
    return list(unique.values())


def descriptor_entries(lib: str, packages: Path = PACKAGES) -> list[dict[str, object]]:
    path = packages / f"{lib}.lua"
    if not path.is_file():
        raise SystemExit(f"{path}: no compat descriptor")
    return version_entries(path.read_text(encoding="utf-8"))


def select_entries(lib: str, versions: list[str] | None, packages: Path = PACKAGES) -> list[dict[str, object]]:
    entries = descriptor_entries(lib, packages)
    if versions:
        by_version = {str(e["version"]): e for e in entries}
        chosen = []
        for version in versions:
            if version not in by_version:
                raise SystemExit(f"compat.{lib}@{version}: no version entry with a GLOBAL url and sha256")
            chosen.append(by_version[version])
        return chosen
    return entries


# ---------------------------------------------------------------------------- plan and verify

def archive_name(slug: str, version: str, url: str) -> str:
    for suffix in (".tar.gz", ".tar.xz", ".tar.bz2", ".tgz", ".zip"):
        if url.endswith(suffix):
            return f"{slug}-{version}{suffix}"
    return f"{slug}-{version}.tar.gz"


def cn_url(slug: str, version: str, asset: str) -> str:
    return f"{CN_BASE}/{slug}/releases/download/{version}/{asset}"


def download(url: str, timeout: int = 120) -> bytes:
    with urllib.request.urlopen(url, timeout=timeout) as response:
        return response.read()


def fetch_global(entry: dict[str, object], target: Path,
                 fetch: Callable[[str], bytes] = download) -> Path:
    """Download the GLOBAL archive twice; both copies must have the descriptor's sha256."""
    data = fetch(str(entry["global"]))
    again = fetch(str(entry["global"]))
    if data != again:
        raise SystemExit(f"{entry['global']}: the two downloads differ")
    digest = hashlib.sha256(data).hexdigest()
    if digest != entry["sha256"]:
        raise SystemExit(f"{entry['global']}: SHA-256 is {digest}, the descriptor says {entry['sha256']}")
    target.mkdir(parents=True, exist_ok=True)
    path = target / str(entry["asset"])
    path.write_bytes(data)
    return path


def plan_for(entries: list[tuple[str, dict[str, object]]], target: Path,
             fetch: Callable[[str], bytes] = download, download_global: bool = True) -> list[dict[str, object]]:
    """A gitany mirror plan: a release step per entry, then its asset step (`after` its index)."""
    plan: list[dict[str, object]] = []
    for lib, entry in entries:
        slug = lib
        version = str(entry["version"])
        asset = archive_name(slug, version, str(entry["global"]))
        entry = {**entry, "asset": asset}
        release = {"platform": "gitcode", "org": "mcpp-res", "repo": slug, "tag": version}
        release_index = len(plan)
        plan.append(release)
        if entry.get("cn"):
            asset_step = {"file": asset, "sha256": entry["sha256"]}
        else:
            path = fetch_global(entry, target, fetch) if download_global else target / asset
            asset_step = {"file": asset, "path": path.as_posix(), "sha256": entry["sha256"]}
        plan.append({**release, "after": release_index, "assets": [asset_step]})
    return plan


def verify_entries(entries: list[tuple[str, dict[str, object]]],
                   fetch: Callable[[str], bytes] = download) -> list[str]:
    problems = []
    for lib, entry in entries:
        version = str(entry["version"])
        cn = entry.get("cn")
        if not cn:
            problems.append(f"compat.{lib}@{version}: no CN url in the descriptor")
            continue
        try:
            data = fetch(str(cn))
        except urllib.error.HTTPError as error:
            problems.append(f"compat.{lib}@{version}: CN {cn}: HTTP {error.code}")
            continue
        except Exception as error:  # noqa: BLE001 - report any transport failure
            problems.append(f"compat.{lib}@{version}: CN {cn}: {error}")
            continue
        digest = hashlib.sha256(data).hexdigest()
        if digest != entry["sha256"]:
            problems.append(f"compat.{lib}@{version}: CN sha256 {digest}, descriptor {entry['sha256']}")
    return problems


def parse_spec(spec: str) -> tuple[str, str | None]:
    if "@" in spec:
        lib, version = spec.split("@", 1)
        return lib, version
    return spec, None


def entries_for(specs: list[str], packages: Path = PACKAGES) -> list[tuple[str, dict[str, object]]]:
    wanted: dict[str, list[str]] = {}
    all_versions: set[str] = set()
    for spec in specs:
        lib, version = parse_spec(spec)
        wanted.setdefault(lib, [])
        if version is None:
            all_versions.add(lib)
        elif version not in wanted[lib]:
            wanted[lib].append(version)
    result = []
    for lib, versions in wanted.items():
        chosen = select_entries(lib, None if lib in all_versions else versions, packages)
        for entry in chosen:
            result.append((lib, entry))
    return result


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=("plan", "verify"))
    parser.add_argument("specs", nargs="+", metavar="lib[@version]")
    parser.add_argument("--out", type=Path, default=Path("target/cn/plan.json"))
    arguments = parser.parse_args()
    entries = entries_for(arguments.specs)
    if arguments.command == "plan":
        plan = plan_for(entries, arguments.out.parent)
        arguments.out.parent.mkdir(parents=True, exist_ok=True)
        arguments.out.write_text(json.dumps(plan, indent=2) + "\n", encoding="utf-8")
        print(f"wrote {arguments.out}: {len(plan)} steps for {len(entries)} archives")
        return 0
    problems = verify_entries(entries)
    for problem in problems:
        print(f"error: {problem}", file=sys.stderr)
    if not problems:
        print(f"ok: {len(entries)} CN archives match their descriptors")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
