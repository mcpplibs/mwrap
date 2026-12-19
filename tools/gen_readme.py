#!/usr/bin/env python3
"""Write the library tables of README.md and README.zh.md from catalog.toml.

    gen_readme.py            rewrite the block between the `libraries` markers
                             (and the `features` block of docs/skill.md)
    gen_readme.py --check    fail when a README is not what the catalog says

The block is a short table of the featured libraries, open, then one folded table per
category whose summary gives the category and how many libraries it has. A row is the library,
its feature in the collection (a standalone library's links to its README under modules/;
empty for a library that is no feature: a developer's own repository, which is listed only),
one sentence on what it is for, its module `import mcpplibs.mwrap.<lib>;` linked to the root
module's code (here, or in its own repository) and the upstream version, linked to the upstream
project.
"""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import ROOT, load_toml  # noqa: E402

BEGIN = "<!-- libraries:begin (tools/gen_readme.py writes this block from catalog.toml) -->"
END = "<!-- libraries:end -->"
SKILL = "docs/skill.md"
SKILL_BEGIN = "<!-- features:begin (tools/gen_readme.py writes this block from catalog.toml and mcpp.toml) -->"
SKILL_END = "<!-- features:end -->"
TEXT = {
    "en": {
        "file": "README.md",
        "count": "{libraries} libraries in {categories} categories: {builtin} built in, {standalone} standalone (the "
                 "complex ones, each kept in a repository of its own: the feature only forwards the dependency, at the "
                 "release this version of the collection locks). A module links to its code.",
        "head": "| Library | Feature | Description | mwrap | Upstream |",
        "summary": "summary",
        "candidate": "candidate",
    },
    "zh": {
        "file": "README.zh.md",
        "count": "共 {libraries} 个库，{categories} 个分类：内置 {builtin} 个，独立仓库 {standalone} 个（复杂的封装，"
                 "各自在独立仓库维护：feature 只转发依赖，版本随本版本的集合锁定）。模块名链接到其代码。",
        "head": "| 库 | feature | 简介 | mwrap | 上游 |",
        "summary": "summary_zh",
        "candidate": "候选",
    },
}


def module_link(entry: dict) -> str:
    """The root module of the library: here, or in its repository at the listed release."""
    name = entry["name"]
    if entry["kind"] == "builtin":
        return f"modules/{name}/src/{name}.cppm"
    return f"https://github.com/{entry['repo']}"


def row(entry: dict, text: dict, features: set[str]) -> str:
    """Library | feature | one sentence | `import mcpplibs.mwrap.<lib>;`, linked | upstream version, linked."""
    name = entry["name"]
    feature = f"`{name}`" if name in features else ""
    if feature and entry["kind"] == "standalone":
        feature = f"[{feature}](modules/{name}/README.md)"
    mwrap = f"[`import {entry.get('package') or 'mcpplibs.mwrap.' + name};`]({module_link(entry)})"
    if entry.get("status") == "candidate":
        mwrap += f" · {text['candidate']}"
    upstream = f"[{entry['upstream']}]({entry['homepage']})"
    return f"| {entry['title']} | {feature} | {entry[text['summary']]} | {mwrap} | {upstream} |"


def alphabetical(entries: list[dict]) -> list[dict]:
    """The rows of a table, by the title that is shown (the name for a tie)."""
    return sorted(entries, key=lambda e: (e["title"].casefold(), e["name"]))


def categories_in_order(catalog: dict) -> list[dict]:
    """The categories, by their English title in both languages, so that the two READMEs list them alike."""
    return sorted(catalog.get("category", []), key=lambda c: c["en"].casefold())


def table(entries: list[dict], text: dict, features: set[str]) -> list[str]:
    return [text["head"], "|---|---|---|---|---|", *(row(e, text, features) for e in alphabetical(entries))]


def block(catalog: dict, language: str, features: set[str]) -> str:
    text = TEXT[language]
    libraries = catalog.get("library", [])
    categories = [c for c in categories_in_order(catalog) if any(e["category"] == c["id"] for e in libraries)]
    count = text["count"].format(libraries=len(libraries), categories=len(categories),
                                 builtin=sum(e["kind"] == "builtin" for e in libraries),
                                 standalone=sum(e["kind"] == "standalone" for e in libraries))
    lines = [BEGIN, "", count, ""]
    lines += table([e for e in libraries if e.get("featured")], text, features)
    for category in categories:
        entries = [e for e in libraries if e["category"] == category["id"]]
        lines += ["", "<details>", f"<summary>{category[language]} · {len(entries)}</summary>", ""]
        lines += table(entries, text, features)
        lines += ["", "</details>"]
    lines += ["", END]
    return "\n".join(lines)


def skill_block(catalog: dict, features: set[str]) -> str:
    """For an agent: the features by category, which of them are standalone, and the libraries that are no feature."""
    libraries = catalog.get("library", [])
    lines = [SKILL_BEGIN, "", "Turn on by name, `features = [\"<feature>\", ...]`:", ""]
    for category in categories_in_order(catalog):
        names = sorted(e["name"] for e in libraries if e["category"] == category["id"] and e["name"] in features)
        if names:
            lines.append(f"- {category['en']}: " + ", ".join(f"`{n}`" for n in names))
    # a sub-feature belongs to its library: cjson-utils, libwebp-demux, imgui-docking, ...
    names = {e["name"] for e in libraries}
    subs = sorted(f for f in features if f not in names)
    if subs:
        lines.append("- Sub-features: " + ", ".join(f"`{n}`" for n in subs))
    standalone = [e for e in libraries if e["kind"] == "standalone" and e["name"] in features]
    if standalone:
        lines += ["", "Standalone features (complex wrappers, each kept in a repository of its own; the feature only forwards the "
                  "dependency, at the release this version of the collection locks): "
                  + ", ".join(f"`{e['name']}`" for e in sorted(standalone, key=lambda e: e["name"])) + ". "
                  "`mcpp info <package> --agent-skill-doc` prints a package's own sheet and how to use it; the package is "
                  "`mcpplibs.mwrap.<feature>`. A feature of the package itself that the collection mirrors is the sub-feature `<feature>-<name>` "
                  "(in the list above, and in modules/<feature>/README.md); a program that wants another release, or a feature "
                  "that is not mirrored, depends on the package directly."]
    waiting = [e for e in libraries if e["name"] not in features]
    if waiting:
        lines += ["", "Listed, not features (a developer's own repository, which the collection does not lock): depend on the "
                  "package directly; `mcpp info <package> --agent-skill-doc` prints its sheet. Packages: "
                  + ", ".join(f"`{e.get('package') or 'mcpplibs.mwrap.' + e['name']}`" for e in waiting) + "."]
    lines += ["", SKILL_END]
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
    path = ROOT / SKILL
    current = path.read_text(encoding="utf-8")
    if SKILL_BEGIN not in current or SKILL_END not in current:
        print(f"{SKILL}: the features markers are missing", file=sys.stderr)
        return 1
    before, rest = current.split(SKILL_BEGIN, 1)
    wanted = before + skill_block(catalog, features) + rest.split(SKILL_END, 1)[1]
    if wanted != current:
        stale.append(SKILL)
        if not check:
            path.write_text(wanted, encoding="utf-8")
    if check and stale:
        print(f"not what catalog.toml says: {' '.join(stale)} (run tools/gen_readme.py)", file=sys.stderr)
        return 1
    print("up to date" if not stale else f"rewrote {' '.join(stale)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
