#!/usr/bin/env python3
"""Write the umbrella module `mcpplibs.mwrap` (src/mwrap.cppm) from the features of mcpp.toml.

    gen_umbrella.py            rewrite the block between the markers
    gen_umbrella.py --check    fail when src/mwrap.cppm is not what the manifest says

`import mcpplibs.mwrap;` is every library whose feature is on: mcpp defines MCPP_FEATURE_<NAME>
when it compiles the package for each active feature, so the module re-exports the library's
module behind that macro. A feature's module is the one its sources declare as
`mcpplibs.mwrap.<feature>` (a sub-feature `<lib>-<name>` is `mcpplibs.mwrap.<lib>.<name>`); a
feature with no sources of its own (a standalone library) is `mcpplibs.mwrap.<feature>`. A feature
with no module (imgui-docking, a define) adds nothing: its library's module is already there.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import ROOT, load_toml  # noqa: E402

TARGET = ROOT / "src" / "mwrap.cppm"
BEGIN = "// umbrella:begin (tools/gen_umbrella.py writes this block from the features of mcpp.toml)"
END = "// umbrella:end"
DECLARATION = re.compile(r"^export module ([\w.]+);", re.M)


def macro(feature: str) -> str:
    return "MCPP_FEATURE_" + re.sub(r"[^A-Za-z0-9]", "_", feature).upper()


def declared(sources: list[str]) -> set[str]:
    names: set[str] = set()
    for pattern in sources:
        if pattern.endswith(".cppm"):
            for path in ROOT.glob(pattern):
                found = DECLARATION.search(path.read_text(encoding="utf-8", errors="ignore"))
                if found:
                    names.add(found.group(1))
    return names


def feature_modules(manifest: dict) -> list[tuple[str, str]]:
    """(feature, module) for each feature that has a module, in the manifest's order."""
    result = []
    for feature, entry in manifest.get("features", {}).items():
        if feature == "default":
            continue
        if not isinstance(entry, dict):
            module = "mcpplibs.mwrap." + feature  # `slint = []`, a standalone library: its package brings it
        else:
            head = "mcpplibs.mwrap." + feature.replace("-", ".")
            tail = "mcpplibs.mwrap." + feature.replace("-", ".", 1).replace("-", "_")
            module = next((m for m in (head, tail) if m in declared(entry.get("sources", []))), "")
        if module:
            result.append((feature, module))
    return result


def block(manifest: dict) -> str:
    lines = [BEGIN]
    for feature, module in feature_modules(manifest):
        lines += [f"#ifdef {macro(feature)}", f"export import {module};", "#endif"]
    lines.append(END)
    return "\n".join(lines)


def wanted(manifest: dict, current: str) -> str:
    before, rest = current.split(BEGIN, 1)
    return before + block(manifest) + rest.split(END, 1)[1]


def main() -> int:
    check = sys.argv[1:] == ["--check"]
    current = TARGET.read_text(encoding="utf-8")
    if BEGIN not in current or END not in current:
        print("src/mwrap.cppm: the umbrella markers are missing", file=sys.stderr)
        return 1
    new = wanted(load_toml(ROOT / "mcpp.toml"), current)
    if new == current:
        print("up to date")
        return 0
    if check:
        print("src/mwrap.cppm is not what mcpp.toml says (run tools/gen_umbrella.py)", file=sys.stderr)
        return 1
    TARGET.write_text(new, encoding="utf-8")
    print("rewrote src/mwrap.cppm")
    return 0


if __name__ == "__main__":
    sys.exit(main())
