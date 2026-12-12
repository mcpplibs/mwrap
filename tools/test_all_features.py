#!/usr/bin/env python3
"""Build and run tests/all-features: every built-in library on at once, through `import mcpplibs.mwrap;`.

    test_all_features.py                          the default toolchain
    test_all_features.py --toolchain llvm@23.1.3

The build and the run get the same toolchain. `mcpp run` without `--toolchain` after a `mcpp build --toolchain X` rebuilds
with the default one, so a Clang build followed by a bare `mcpp run` is a GCC run. CI (the `umbrella` job) runs it on four
legs; a cold run builds every library and takes a quarter of an hour or more. $MCPP, or `mcpp` on PATH.
"""

from __future__ import annotations

import argparse
import os
import subprocess
import sys

from mwrap_repo import ROOT


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--toolchain", help="for example llvm@23.1.3 (the build and the run both use it)")
    arguments = parser.parse_args()
    mcpp = os.environ.get("MCPP", "mcpp")
    extra = ["--toolchain", arguments.toolchain] if arguments.toolchain else []
    directory = ROOT / "tests" / "all-features"
    for step in (["build", "--strict"], ["run"]):
        command = [mcpp, *step, *extra]
        print("+", " ".join(command), flush=True)
        if subprocess.run(command, cwd=directory).returncode != 0:
            print(f"failed: all-features ({' '.join(step)})", file=sys.stderr)
            return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
