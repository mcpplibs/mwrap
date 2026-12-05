#!/usr/bin/env python3
"""Build and run one library's tests the way CI does.

    test_module.py <lib> [<lib> ...] [-- <arguments for mcpp test>]
    test_module.py --all

A library's tests are their own mcpp project, modules/<lib>/tests, which depends on this
package by path with the library's feature: what a consumer of the collection writes.
The mcpp to run is $MCPP, or `mcpp` on PATH.
"""

from __future__ import annotations

import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import ROOT, module_names  # noqa: E402


def main() -> int:
    arguments = sys.argv[1:]
    extra: list[str] = []
    if "--" in arguments:
        split = arguments.index("--")
        arguments, extra = arguments[:split], arguments[split + 1:]
    known = module_names()
    wanted = known if arguments == ["--all"] else arguments
    if not wanted and arguments != ["--all"]:
        print(__doc__, file=sys.stderr)
        return 2
    unknown = sorted(set(wanted) - set(known))
    if unknown:
        print(f"no such library under modules/: {' '.join(unknown)}", file=sys.stderr)
        return 2

    mcpp = os.environ.get("MCPP", "mcpp")
    failed = []
    for name in wanted:
        project = ROOT / "modules" / name / "tests"
        if not (project / "mcpp.toml").is_file():
            print(f"{name}: modules/{name}/tests/mcpp.toml is missing", file=sys.stderr)
            failed.append(name)
            continue
        print(f"==> {name}", flush=True)
        if subprocess.run([mcpp, "test", "--strict", *extra], cwd=project).returncode != 0:
            failed.append(name)
    if failed:
        print(f"failed: {' '.join(failed)}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
