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
#   NOT_ON:     the test project is not run on that platform (a standalone library with no test project: its feature is not
#               resolved there). mtest's graph is openkal; on Windows glfw requires kernel-abi windows; the package of grpc has no
#               Windows build in the index.
NOT_ON = {"imgui": {"windows": "glfw requires kernel-abi windows, and mtest's graph is openkal"},
          "grpc": {"windows": "mcpplibs.mwrap.grpc is a Linux and macOS package (its index entry has no windows)"}}
# The repository maintainers (docs/maintainers.md): the default code owners of every path, and on every row.
REPOSITORY_MAINTAINERS = ("Sunrisepeak",)


BUILD_OUTPUT = ("target", ".mcpp", ".xlings", "mcpp.lock")


def has_sources(directory: Path) -> bool:
    """Whether a directory holds anything but the output of a build (target/, .mcpp/, mcpp.lock): a library that was on
    another branch leaves such a directory behind, and it is not a library of this one."""
    if any((directory / name).exists() for name in ("src", "surface.toml", "README.md")):
        return True  # the usual case, without walking a build tree
    for path in directory.rglob("*"):
        relative = path.relative_to(directory).parts
        if path.is_file() and not any(part in BUILD_OUTPUT for part in relative):
            return True
    return False


def module_names(root: Path = ROOT) -> list[str]:
    """The libraries that have a directory under modules/."""
    directory = root / "modules"
    if not directory.is_dir():
        return []
    return sorted(p.name for p in directory.iterdir() if p.is_dir() and p.name[0] not in "._" and has_sources(p))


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
