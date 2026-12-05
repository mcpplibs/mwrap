#!/usr/bin/env python3
"""Write the library tables of README.md and README.zh.md from catalog.toml.

    gen_readme.py            rewrite the block between the `libraries` markers
    gen_readme.py --check    fail when a README is not what the catalog says

The block is a short table of the featured libraries, open, then one folded table per
category whose summary gives the category and how many libraries it has. A row gives the
library's feature in the collection (its module is mcpplibs.mwrap.<feature>), or — when the
library is listed but not yet a feature, and where the library comes from: built in, its own
official package, or a certified third-party package.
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
                 "collection so far ({kinds}); a feature of — is a library listed but not yet a feature. "
                 "Commonly used:",
        "kinds": {"builtin": "{n} built in", "official": "{n} official", "third-party": "{n} third party"},
        "head": "| Library | Feature | Upstream | Source |",
        "builtin": "built in",
        "third-party": "third party",
        "candidate": "candidate",
    },
    "zh": {
        "file": "README.zh.md",
        "count": "共 {libraries} 个库，{categories} 个分类，其中 {features} 个已是集合的 feature（{kinds}）；"
                 "feature 为 — 的库已列入名单，尚未成为 feature。常用的几个：",
        "kinds": {"builtin": "内置 {n} 个", "official": "官方 {n} 个", "third-party": "第三方 {n} 个"},
        "head": "| 库 | feature | 上游版本 | 来源 |",
        "builtin": "内置",
        "third-party": "第三方",
        "candidate": "候选",
    },
}


def row(entry: dict, text: dict, features: set[str]) -> str:
    name = entry["name"]
    if entry["kind"] == "builtin":
        source = f"[{text['builtin']}](modules/{name})"
    else:
        source = f"[`{entry['package']}`](https://github.com/{entry['repo']}) {entry['version']}"
        if entry["kind"] == "third-party":
            source += f" · {text['third-party']}"
    if entry.get("status") == "candidate":
        source += f" · {text['candidate']}"
    feature = f"`{name}`" if name in features else "—"
    return f"| {entry['title']} | {feature} | {entry['upstream']} | {source} |"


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
