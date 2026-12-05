#!/usr/bin/env python3
"""Write the library tables of README.md and README.zh.md from catalog.toml.

    gen_readme.py            rewrite the block between the `libraries` markers
    gen_readme.py --check    fail when a README is not what the catalog says

The block is a short table of the featured libraries, open, then one folded table per
category whose summary gives the category and how many libraries it has. A row gives the
library's feature in the collection (its module is mcpplibs.mwrap.<feature>) and the package
that carries the library on its own.
"""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import ROOT, load_toml  # noqa: E402

BEGIN = "<!-- libraries:begin (tools/gen_readme.py writes this block from catalog.toml) -->"
END = "<!-- libraries:end -->"
TEXT = {
    "en": {
        "file": "README.md",
        "count": "{libraries} libraries in {categories} categories. Commonly used:",
        "head": "| Library | Feature | Upstream | Own package |",
        "builtin": "built in",
    },
    "zh": {
        "file": "README.zh.md",
        "count": "共 {libraries} 个库，{categories} 个分类。常用的几个：",
        "head": "| 库 | feature | 上游版本 | 独立包 |",
        "builtin": "内置",
    },
}


def row(entry: dict, text: dict) -> str:
    name = entry["name"]
    if entry["kind"] == "builtin":
        own = f"[modules/{name}](modules/{name}) · {text['builtin']}"
    else:
        own = f"[`{entry['package']}`](https://github.com/{entry['repo']}) {entry['version']}"
    return f"| {entry['title']} | `{name}` | {entry['upstream']} | {own} |"


def table(entries: list[dict], text: dict) -> list[str]:
    return [text["head"], "|---|---|---|---|", *(row(e, text) for e in entries)]


def block(catalog: dict, language: str) -> str:
    text = TEXT[language]
    libraries = catalog.get("library", [])
    categories = [c for c in catalog.get("category", []) if any(e["category"] == c["id"] for e in libraries)]
    lines = [BEGIN, "", text["count"].format(libraries=len(libraries), categories=len(categories)), ""]
    lines += table([e for e in libraries if e.get("featured")], text)
    for category in categories:
        entries = [e for e in libraries if e["category"] == category["id"]]
        lines += ["", "<details>", f"<summary>{category[language]} · {len(entries)}</summary>", ""]
        lines += table(entries, text)
        lines += ["", "</details>"]
    lines += ["", END]
    return "\n".join(lines)


def main() -> int:
    check = sys.argv[1:] == ["--check"]
    catalog = load_toml(ROOT / "catalog.toml")
    stale = []
    for language, text in TEXT.items():
        path = ROOT / text["file"]
        current = path.read_text(encoding="utf-8")
        if BEGIN not in current or END not in current:
            print(f"{text['file']}: the libraries markers are missing", file=sys.stderr)
            return 1
        before, rest = current.split(BEGIN, 1)
        after = rest.split(END, 1)[1]
        wanted = before + block(catalog, language) + after
        if wanted != current:
            stale.append(text["file"])
            if not check:
                path.write_text(wanted, encoding="utf-8")
    if check and stale:
        print(f"not what catalog.toml says: {' '.join(stale)} (run tools/gen_readme.py)", file=sys.stderr)
        return 1
    print("up to date" if not stale else f"rewrote {' '.join(stale)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
