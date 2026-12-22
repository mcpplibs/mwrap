#!/usr/bin/env python3
"""Build and run one library's tests the way CI does.

    test_module.py <lib> [<lib> ...] [-- <arguments for mcpp test>]
    test_module.py --all

A library's tests are their own mcpp project, modules/<lib>/tests, which depends on this
package by path with the library's feature: what a consumer of the collection writes. A nested
project, modules/<lib>/tests/<name>/mcpp.toml, tests another combination of its features;
the library's templates (templates/<lib>, templates/<lib>-<name>) are rendered, built and run.
A standalone library is built and tested by its own repository, so what this repository owes is the
feature: a consumer project with the feature and every sub-feature that mirrors one of the package's on
is resolved, which finds a pin that names no release of the package on this platform, and a sub-feature
that forwards to a feature the package does not have (mcpp only warns of that; here it fails). A
standalone library with no test project of its own here (most) is only resolved.
The mcpp to run is $MCPP, or `mcpp` on PATH.
"""

from __future__ import annotations

import json
import os
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import NOT_ON, ROOT, feature_module, load_toml, module_names  # noqa: E402


# What mcpp says, as a warning that leaves the exit status 0, of a `forward` to a feature the package lacks.
DANGLING = "does not declare requested feature"
# On a machine with no GL stack yet, mcpp 2026.12.22.1 runs the install hook of compat.glx-runtime before `xim:graphics` is
# complete: the first resolve fails and the next one passes (mcpp#1115, W5). Every CI runner is such a machine, so this failure,
# and no other, is tried a second time. Remove when mcpp orders the two.
HOOK_BEFORE_ITS_STACK = "[glx-runtime] failed: install hook failed"


def here() -> str:
    return "windows" if sys.platform.startswith("win") else "macos" if sys.platform == "darwin" else "linux"


def is_standalone(name: str) -> bool:
    """A standalone library of the collection: its repository builds and tests it."""
    listed = next((e for e in load_toml(ROOT / "catalog.toml").get("library", []) if e["name"] == name), {})
    return listed.get("kind") == "standalone"


def resolve_feature(name: str, mcpp: str, known: list[str]) -> bool:
    """A consumer project that depends on this package by path with the feature and its sub-features on, resolved: the package
    the feature pins is a release of the index on this platform, its own dependencies resolve with it, and each sub-feature
    forwards to a feature the package has."""
    if here() in NOT_ON.get(name, {}):
        print(f"==> {name}: the feature is not resolved on {here()}: {NOT_ON[name][here()]}", flush=True)
        return True
    manifest = load_toml(ROOT / "mcpp.toml").get("features", {})
    features = [name, *sorted(f for f in manifest if f != name and feature_module(f, known) == name)]
    print(f"==> {name}: a consumer project with {len(features)} feature(s) on, resolved: {' '.join(features)}", flush=True)
    with tempfile.TemporaryDirectory(prefix=f"mwrap-{name}-") as scratch:
        project = Path(scratch)
        (project / "src").mkdir()
        (project / "src" / "main.cpp").write_text("int main() {}\n", encoding="utf-8")
        (project / "mcpp.toml").write_text(
            f"[package]\nname    = \"{name}-feature\"\nversion = \"0.0.0\"\n\n[dependencies]\n"
            f"mcpplibs.mwrap = {{ path = '{ROOT.as_posix()}', features = {json.dumps(features)} }}\n", encoding="utf-8")
        command = [mcpp, "resolve", "--explain"]
        result = subprocess.run(command, cwd=project, capture_output=True, text=True)
        if result.returncode != 0 and HOOK_BEFORE_ITS_STACK in result.stdout + result.stderr:
            print(result.stdout + result.stderr, end="")
            print(f"==> {name}: glx-runtime's hook ran before its stack was complete (mcpp#1115); resolving once more", flush=True)
            result = subprocess.run(command, cwd=project, capture_output=True, text=True)
    print(result.stdout, end="")
    print(result.stderr, end="", file=sys.stderr)
    if DANGLING in result.stdout + result.stderr:
        print(f"{name}: a sub-feature forwards to a feature the package does not have", file=sys.stderr)
        return False
    return result.returncode == 0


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
        if is_standalone(name):
            if not resolve_feature(name, mcpp, known):
                failed.append(f"{name} (resolve)")
            if not (project / "mcpp.toml").is_file():
                continue  # no test project here: its repository tests the library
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
