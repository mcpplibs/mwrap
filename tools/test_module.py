#!/usr/bin/env python3
"""Build and run one library's tests the way CI does.

    test_module.py <lib> [<lib> ...] [-- <arguments for mcpp test>]
    test_module.py --all

A library's tests are their own mcpp project, modules/<lib>/tests, which depends on this
package by path with the library's feature: what a consumer of the collection writes. A nested
project, modules/<lib>/tests/tests/<name>/mcpp.toml, tests another combination of its features;
the library's templates (templates/<lib>, templates/<lib>-<name>) are rendered, built and run.
The mcpp to run is $MCPP, or `mcpp` on PATH.
"""

from __future__ import annotations

import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import NOT_ON, NOT_STRICT, ROOT, feature_module, module_names  # noqa: E402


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
        # The library's test project, the nested ones (a project per feature combination), and
        # its templates (templates/<lib>, templates/<lib>-<name>).
        projects = [project, *sorted(p.parent for p in (project / "tests").glob("*/mcpp.toml"))]
        here = "windows" if sys.platform.startswith("win") else "macos" if sys.platform == "darwin" else "linux"
        for directory in projects:
            if here in NOT_ON.get(name, {}):
                print(f"==> {name}: {directory.relative_to(ROOT)} is not run on {here}: {NOT_ON[name][here]}", flush=True)
                continue
            print(f"==> {name}: {directory.relative_to(ROOT)}", flush=True)
            strict = [] if name in NOT_STRICT else ["--strict"]
            if strict == [] and directory == project:
                print(f"    (without --strict: {NOT_STRICT[name]})", flush=True)
            if subprocess.run([mcpp, "test", *strict, *extra], cwd=directory).returncode != 0:
                failed.append(f"{name} ({directory.relative_to(ROOT)})")
        templates = [p.name for p in sorted((ROOT / "templates").glob("*"))
                     if p.is_dir() and (p.name == name or p.name.startswith(name + "-"))
                     and feature_module(p.name, known) == name]
        if templates and subprocess.run([sys.executable, str(ROOT / "tools" / "test_template.py"), *templates],
                                        cwd=ROOT).returncode != 0:
            failed.append(f"{name} (templates)")
    if failed:
        print(f"failed: {' '.join(failed)}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
