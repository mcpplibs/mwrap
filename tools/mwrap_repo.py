"""What the repository's own tools share: where things are and how they are named."""

from __future__ import annotations

import re
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MODULE_NAME = re.compile(r"^[a-z][a-z0-9_]*$")
# builtin: wrapped here. standalone: a complex wrapper of its own repository under mcpplibs.
KINDS = ("builtin", "standalone")
# certified: in the collection's next version. candidate: tested in this repository, not yet
# admitted (a release refuses it).
STATUSES = ("certified", "candidate")
# The test library of every test project: mtest (docs/contributing.md, "Tests"). GoogleTest is not used.
MTEST_VERSION = "0.11.6"
# What a test run does not hold a library to, and why (docs/contributing.md, "When a rule does not fit"). Each entry is a deviation
# with a reason that ends: remove it when the reason does.
#   NOT_STRICT: `mcpp test` runs without --strict. With the compat packages redirected to mcpp/index (a project-level index), mcpp
#               reports the GL/X11 run-time libraries of glfw and glx-runtime as degraded on a host that has no libGL; the same
#               packages from the published index are not reported. Run-time behaviour is unchanged; the cause is being traced.
#   NOT_ON:     the test project is not run on that platform. mtest's graph is openkal; on Windows glfw requires kernel-abi windows.
NOT_STRICT = {"imgui": "compat.glfw and compat.glx-runtime are reported degraded under the redirect on a host without libGL"}
NOT_ON = {"imgui": {"windows": "glfw requires kernel-abi windows, and mtest's graph is openkal"}}
# The repository maintainers (docs/maintainers.md): the default code owners of every path, and on every row.
REPOSITORY_MAINTAINERS = ("Sunrisepeak",)


def module_names(root: Path = ROOT) -> list[str]:
    """The libraries that have a directory under modules/."""
    directory = root / "modules"
    if not directory.is_dir():
        return []
    return sorted(p.name for p in directory.iterdir() if p.is_dir() and p.name[0] not in "._")


def load_toml(path: Path) -> dict:
    with path.open("rb") as stream:
        return tomllib.load(stream)


def feature_module(feature: str, modules: list[str]) -> str | None:
    """The library a feature belongs to: `<lib>` itself or a sub-feature `<lib>-<name>`."""
    best = None
    for name in modules:
        if feature == name or feature.startswith(name + "-"):
            if best is None or len(name) > len(best):
                best = name
    return best
