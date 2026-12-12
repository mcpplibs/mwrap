#!/usr/bin/env python3
"""Write .github/CODEOWNERS from the catalog: who reviews a change, by the paths it touches.

    gen_codeowners.py            rewrite .github/CODEOWNERS
    gen_codeowners.py --check    fail when it is not what the catalog says

The repository maintainers own every path. A built-in library that has a maintainer besides them
(`maintainers` of its catalog entry: an application was confirmed, docs/maintainers.md) has a row for
its directories that names the repository maintainers and the library's maintainers; one approval of
any of them satisfies the row. An associate maintainer and an inactive maintainer have no row: neither
reviews. GitHub reads CODEOWNERS only for an owner with write access, which is given when an
application is confirmed; the file is written in the same pull request that confirms it.
"""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import REPOSITORY_MAINTAINERS, ROOT, load_toml  # noqa: E402

TARGET = ROOT / ".github" / "CODEOWNERS"
HEADER = """\
# Written by tools/gen_codeowners.py from catalog.toml (docs/branch-protection.md). Do not edit by hand.
#
# The last row that matches a path wins: the repository maintainers own everything, and a library
# that has maintainers of its own has a row for its directories, naming them and the repository
# maintainers. One approval of any owner of the row satisfies it.
"""


def row(path: str, owners: list[str]) -> str:
    return f"{path.ljust(34)}{' '.join('@' + o for o in owners)}"


def wanted(catalog: dict) -> str:
    repository = list(REPOSITORY_MAINTAINERS)
    lines = [HEADER, row("*", repository)]
    for entry in catalog.get("library", []):
        if entry.get("kind") != "builtin":
            continue
        people = [m for m in entry.get("maintainers", []) if m.lower() not in {r.lower() for r in repository}]
        if not people:
            continue
        name = entry["name"]
        owners = repository + people
        lines += ["", f"# {name}"]
        lines += [row(path, owners) for path in (f"/modules/{name}/", f"/upstreams/{name}/", f"/include/mwrap/{name}/",
                                                 f"/templates/{name}/", f"/templates/{name}-*/")]
    return "\n".join(lines) + "\n"


def main() -> int:
    new = wanted(load_toml(ROOT / "catalog.toml"))
    current = TARGET.read_text(encoding="utf-8") if TARGET.is_file() else None
    if new == current:
        print("up to date")
        return 0
    if sys.argv[1:] == ["--check"]:
        print(".github/CODEOWNERS is not what catalog.toml says (run tools/gen_codeowners.py)", file=sys.stderr)
        return 1
    TARGET.write_text(new, encoding="utf-8")
    print("wrote .github/CODEOWNERS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
