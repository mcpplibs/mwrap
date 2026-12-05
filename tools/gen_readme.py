#!/usr/bin/env python3
"""Write the library tables of README.md and README.zh.md from catalog.toml.

    gen_readme.py            rewrite the block between the `libraries` markers
    gen_readme.py --check    fail when a README is not what the catalog says

The block is a short table of the featured libraries, open, then one folded table per
category whose summary gives the category and how many libraries it has. A row is the library
and its feature in the collection (its module is mcpplibs.mwrap.<feature>; no feature when the
library is listed but not yet one), one sentence on what it is for, where mwrap has it (built
in, its official package, a certified third-party package) and the upstream version, linked
to the upstream project.
"""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import KINDS, ROOT, load_toml  # noqa: E402

BEGIN = "<!-- libraries:begin (tools/gen_readme.py writes this block from catalog.toml) -->"
END = "<!-- libraries:end -->"
TEXT = {
    "en": {
        "file": "README.md",
        "count": "{libraries} libraries in {categories} categories, {features} of them features of the "
                 "collection so far ({kinds}); a library shown without a `feature` is listed but not yet "
                 "one. Commonly used:",
        "kinds": {"builtin": "{n} built in", "official": "{n} official", "third-party": "{n} third party"},
        "head": "| Library / `feature` | Description | mwrap | Upstream |",
        "summary": "summary",
        "builtin": "built in",
        "third-party": "third party",
        "candidate": "candidate",
    },
    "zh": {
        "file": "README.zh.md",
        "count": "共 {libraries} 个库，{categories} 个分类，其中 {features} 个已是集合的 feature（{kinds}）；"
                 "没有标出 `feature` 的库已列入名单，尚未成为 feature。常用的几个：",
        "kinds": {"builtin": "内置 {n} 个", "official": "官方 {n} 个", "third-party": "第三方 {n} 个"},
        "head": "| 库 / `feature` | 简介 | mwrap | 上游 |",
        "summary": "summary_zh",
        "builtin": "内置",
        "third-party": "第三方",
        "candidate": "候选",
    },
}


def row(entry: dict, text: dict, features: set[str]) -> str:
    """Library / `feature` | one sentence | where mwrap has it | the upstream version, linked."""
    name = entry["name"]
    library = f"{entry['title']} / `{name}`" if name in features else entry["title"]
    if entry["kind"] == "builtin":
        mwrap = f"[{text['builtin']}](modules/{name})"
    else:
        mwrap = f"[`{entry['package']}` {entry['version']}](https://github.com/{entry['repo']})"
        if entry["kind"] == "third-party":
            mwrap += f" · {text['third-party']}"
    if entry.get("status") == "candidate":
        mwrap += f" · {text['candidate']}"
    upstream = f"[{entry['upstream']}]({entry['homepage']})"
    return f"| {library} | {entry[text['summary']]} | {mwrap} | {upstream} |"


def table(entries: list[dict], text: dict, features: set[str]) -> list[str]:
    return [text["head"], "|---|---|---|---|", *(row(e, text, features) for e in entries)]


def block(catalog: dict, language: str, features: set[str]) -> str:
    text = TEXT[language]
    libraries = catalog.get("library", [])
    categories = [c for c in catalog.get("category", []) if any(e["category"] == c["id"] for e in libraries)]
    enabled = [e for e in libraries if e["name"] in features]
    kinds = ("、" if language == "zh" else ", ").join(
        text["kinds"][kind].format(n=n) for kind in KINDS
        if (n := sum(e["kind"] == kind for e in enabled)))
    count = text["count"].format(libraries=len(libraries), categories=len(categories),
                                 features=len(enabled), kinds=kinds)
    lines = [BEGIN, "", count, ""]
    lines += table([e for e in libraries if e.get("featured")], text, features)
    for category in categories:
        entries = [e for e in libraries if e["category"] == category["id"]]
        lines += ["", "<details>", f"<summary>{category[language]} · {len(entries)}</summary>", ""]
        lines += table(entries, text, features)
        lines += ["", "</details>"]
    lines += ["", END]
    return "\n".join(lines)


def main() -> int:
    check = sys.argv[1:] == ["--check"]
    catalog = load_toml(ROOT / "catalog.toml")
    features = {k for k in load_toml(ROOT / "mcpp.toml").get("features", {}) if k != "default"}
    stale = []
    for language, text in TEXT.items():
        path = ROOT / text["file"]
        current = path.read_text(encoding="utf-8")
        if BEGIN not in current or END not in current:
            print(f"{text['file']}: the libraries markers are missing", file=sys.stderr)
            return 1
        before, rest = current.split(BEGIN, 1)
        after = rest.split(END, 1)[1]
        wanted = before + block(catalog, language, features) + after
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
