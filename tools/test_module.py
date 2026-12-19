#!/usr/bin/env python3
"""Build and run one library's tests the way CI does.

    test_module.py <lib> [<lib> ...] [-- <arguments for mcpp test>]
    test_module.py --all

A library's tests are their own mcpp project, modules/<lib>/tests, which depends on this
package by path with the library's feature: what a consumer of the collection writes. A nested
project, modules/<lib>/tests/<name>/mcpp.toml, tests another combination of its features;
the library's templates (templates/<lib>, templates/<lib>-<name>) are rendered, built and run.
A standalone library has no test project here when its repository tests it (its directory holds a
README): what this repository owes is the feature, so a consumer project with the feature on is
resolved, which finds a pin that names no release of the package on this platform.
The mcpp to run is $MCPP, or `mcpp` on PATH.
"""

from __future__ import annotations

import os
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import NOT_ON, ROOT, feature_module, load_toml, module_names  # noqa: E402


def here() -> str:
    return "windows" if sys.platform.startswith("win") else "macos" if sys.platform == "darwin" else "linux"


def standalone_without_tests(name: str) -> bool:
    """A standalone library of the collection whose repository does the testing (no test project here)."""
    listed = next((e for e in load_toml(ROOT / "catalog.toml").get("library", []) if e["name"] == name), {})
    return listed.get("kind") == "standalone" and not (ROOT / "modules" / name / "tests" / "mcpp.toml").is_file()


def resolve_feature(name: str, mcpp: str) -> bool:
    """A consumer project that depends on this package by path with the feature on, resolved: the package the feature
    pins is a release of the index on this platform, and its own dependencies resolve with it."""
    if here() in NOT_ON.get(name, {}):
        print(f"==> {name}: the feature is not resolved on {here()}: {NOT_ON[name][here()]}", flush=True)
        return True
    print(f"==> {name}: a consumer project with the feature on, resolved (its repository tests the library)", flush=True)
    with tempfile.TemporaryDirectory(prefix=f"mwrap-{name}-") as scratch:
        project = Path(scratch)
        (project / "src").mkdir()
        (project / "src" / "main.cpp").write_text("int main() {}\n", encoding="utf-8")
        (project / "mcpp.toml").write_text(
            f"[package]\nname    = \"{name}-feature\"\nversion = \"0.0.0\"\n\n[dependencies]\n"
            f"mcpplibs.mwrap = {{ path = '{ROOT.as_posix()}', features = [\"{name}\"] }}\n", encoding="utf-8")
        return subprocess.run([mcpp, "resolve", "--explain"], cwd=project).returncode == 0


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
        if standalone_without_tests(name):
            if not resolve_feature(name, mcpp):
                failed.append(f"{name} (resolve)")
            continue
        if not (project / "mcpp.toml").is_file():
            print(f"{name}: modules/{name}/tests/mcpp.toml is missing", file=sys.stderr)
            failed.append(name)
            continue
        # The library's test project, the nested ones (a project per feature combination), and
        # its templates (templates/<lib>, templates/<lib>-<name>).
        projects = [project, *sorted(p.parent for p in project.glob("*/mcpp.toml"))]
        for directory in projects:
            if here() in NOT_ON.get(name, {}):
                print(f"==> {name}: {directory.relative_to(ROOT)} is not run on {here()}: {NOT_ON[name][here()]}", flush=True)
                continue
            print(f"==> {name}: {directory.relative_to(ROOT)}", flush=True)
            if subprocess.run([mcpp, "test", "--strict", *extra], cwd=directory).returncode != 0:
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
