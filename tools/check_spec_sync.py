#!/usr/bin/env python3
"""Compare spec/ with the same documents in mcpp-index (docs/).

    check_spec_sync.py                     against mcpp-index main on GitHub
    check_spec_sync.py --index <checkout>  against a local mcpp-index checkout

The two repositories carry the mwrap specification as the same bytes (spec/README.md).
"""

from __future__ import annotations

import argparse
import sys
import urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import ROOT  # noqa: E402

RAW = "https://raw.githubusercontent.com/mcpplibs/mcpp-index/main/docs/"
DOCUMENTS = ("mwrap.md", "mwrap-readme.md", "mwrap-licensing.md")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--index", type=Path, help="a local mcpp-index checkout")
    arguments = parser.parse_args()

    different = []
    for relative in [*DOCUMENTS, *(f"zh/{name}" for name in DOCUMENTS)]:
        here = (ROOT / "spec" / relative).read_bytes()
        if arguments.index:
            there = (arguments.index / "docs" / relative).read_bytes()
        else:
            with urllib.request.urlopen(RAW + relative, timeout=60) as response:
                there = response.read()
        if here != there:
            different.append(relative)
    if different:
        for relative in different:
            print(f"spec/{relative} differs from mcpp-index docs/{relative}", file=sys.stderr)
        return 1
    print(f"spec/ and mcpp-index docs/ agree ({2 * len(DOCUMENTS)} documents)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
