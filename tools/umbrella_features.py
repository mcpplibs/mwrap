#!/usr/bin/env python3
"""Turn off, in tests/all-features/mcpp.toml, the features this machine does not build: outside Linux, the libraries that
exist for Linux only (tools/mwrap_repo.py, LINUX_ONLY), on Windows those without a Windows release (NO_WINDOWS), and
on Windows on ARM64 also those of its NOT_ON entries. The file is rewritten in place: CI runs this before the umbrella's
build on a runner that is not Linux."""

from __future__ import annotations

import os
import platform
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import (LINUX_ONLY, NO_WINDOWS, NOT_ON, ROOT, feature_module, load_toml, module_names,  # noqa: E402
                        platforms)

PROJECT = ROOT / "tests" / "all-features" / "mcpp.toml"


def why_off(library: str, machine: tuple[str, ...]) -> str | None:
    """Why `library` is not built on the machine known by `machine` (platforms()), or None. A NOT_ON entry for `windows`
    or `macos` alone is about a library's tests, not its build, and leaves it on."""
    if "linux" not in machine and library in LINUX_ONLY:
        return LINUX_ONLY[library]
    if "windows" in machine and library in NO_WINDOWS:
        return NO_WINDOWS[library]
    return NOT_ON.get(library, {}).get("windows-arm64") if "windows-arm64" in machine else None


def left_out(features: list[str], known: list[str], machine: tuple[str, ...] = ("windows", "windows-arm64")) -> list[str]:
    """The features of `features` that are not built on `machine`, Windows on ARM64 when it is not said."""
    return [f for f in features if why_off(feature_module(f, known) or "", machine)]


def main() -> int:
    text = PROJECT.read_text(encoding="utf-8")
    features = load_toml(PROJECT)["dependencies"]["mcpplibs"]["mwrap"]["features"]
    machine = platforms(sys.platform, os.environ.get("RUNNER_ARCH") or platform.machine())
    known = module_names()
    for feature in left_out(features, known, machine):
        text = text.replace(f'"{feature}", ', "", 1) if f'"{feature}", ' in text else text.replace(f', "{feature}"', "", 1)
        print(f"off: {feature}: {why_off(feature_module(feature, known), machine)}")
    PROJECT.write_text(text, encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
