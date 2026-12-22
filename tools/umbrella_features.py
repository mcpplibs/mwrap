#!/usr/bin/env python3
"""Turn off, in tests/all-features/mcpp.toml, the features of the libraries Windows on ARM64 does not build
(tools/mwrap_repo.py, NOT_ON). The file is rewritten in place: CI runs this before the umbrella's build on that runner."""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import NOT_ON, ROOT, feature_module, load_toml, module_names  # noqa: E402

PROJECT = ROOT / "tests" / "all-features" / "mcpp.toml"


def left_out(features: list[str], known: list[str]) -> list[str]:
    """The features of `features` whose library is not built on Windows on ARM64."""
    return [f for f in features if "windows-arm64" in NOT_ON.get(feature_module(f, known) or "", {})]


def main() -> int:
    text = PROJECT.read_text(encoding="utf-8")
    features = load_toml(PROJECT)["dependencies"]["mcpplibs"]["mwrap"]["features"]
    known = module_names()
    for feature in left_out(features, known):
        text = text.replace(f'"{feature}", ', "", 1) if f'"{feature}", ' in text else text.replace(f', "{feature}"', "", 1)
        library = feature_module(feature, known)
        print(f"off: {feature}: {NOT_ON[library]['windows-arm64']}")
    PROJECT.write_text(text, encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
