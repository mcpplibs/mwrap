#!/usr/bin/env python3
"""Put the libraries a run tests into jobs: a few shards for each leg, not one job for each library.

A matrix holds 256 jobs and an organization on the free plan runs 20 at once (5 on macOS): a job for each library and leg
(73 on four legs) cannot be created and would hold every runner for hours. tools/test_module.py runs the libraries of a
shard one after another, goes on after a failure and lists each library with its time in the job's summary.

A leg has at most `most` shards, and no more than one for each MINUTES_PER_SHARD of work, so that a change to a few
libraries is one job a leg. Libraries are placed longest first, each into the shard with the least work.
"""

from __future__ import annotations

import math
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import not_on, platforms  # noqa: E402

# (runner, toolchain, most shards). The slower legs have more.
LEGS = (("ubuntu-24.04", "gcc@16.2.0", 4), ("ubuntu-24.04", "llvm@23.1.3", 2), ("macos-15", "llvm@23.1.3", 2),
        ("windows-2025", "llvm@23.1.3", 4))
# The platforms of the core and umbrella jobs (.github/workflows/ci.yml).
CORE_LEGS = (("ubuntu-24.04", "gcc@16.2.0"), ("ubuntu-24.04", "llvm@23.1.3"), ("macos-15", "llvm@23.1.3"),
             ("windows-2025", "llvm@23.1.3"), ("windows-11-arm", "msvc@system"))
# Windows on ARM64, with cl.exe (msvc@system): tested library by library where no rule requires it (.github/workflows/ci.yml).
ARM_LEGS = (("windows-11-arm", "msvc@system", 4),)
# openkal runs on one kind of runner (.github/workflows/openkal.yml).
OPENKAL_LEGS = (("ubuntu-24.04", "llvm@23.1.3", 2),)
MINUTES_PER_SHARD = 20

# Minutes a library's tests and templates take on the slower legs, for those that take long; every other counts DEFAULT.
# Measured in a full run of 57 libraries (run 50671616016); a shard's job summary has the current times.
MINUTES = {
    "protobuf": 45, "grpc": 35, "godot_cpp": 25, "imgui": 7, "llamacpp": 7, "abseil": 6, "openssl": 5,
    "basis_universal": 3, "harfbuzz": 3, "libarchive": 3, "libwebp": 3, "manifold": 3,
}
DEFAULT = 1.5


def on_runners(legs, macos: bool):
    """The legs of `legs` that one workflow runs: macOS's in .github/workflows/ci-macos.yml, which no rule requires
    (GitHub often picks up no macOS runner for a job), and every other in ci.yml."""
    return tuple(leg for leg in legs if leg[0].startswith("macos") == macos)


def minutes(name: str, runner: str) -> float:
    """The work a library is on this runner: none when its tests are not run there."""
    return 0 if not_on(name, platforms(runner, runner)) else MINUTES.get(name, DEFAULT)


def pack(modules: list[str], count: int, runner: str) -> list[list[str]]:
    """`modules` in at most `count` groups of about equal work."""
    shards: list[list[str]] = [[] for _ in range(count)]
    load = [0.0] * count
    for name in sorted(modules, key=lambda m: (-minutes(m, runner), m)):
        lightest = min(range(count), key=lambda i: (load[i], len(shards[i])))
        shards[lightest].append(name)
        load[lightest] += minutes(name, runner)
    return [sorted(shard) for shard in shards if shard]


def plan(modules: list[str], legs=LEGS) -> list[dict]:
    """The `include` list of a job matrix: {os, toolchain, label, modules}; empty when no library is tested."""
    jobs: list[dict] = []
    if not modules:
        return jobs
    for runner, toolchain, most in legs:
        work = sum(minutes(name, runner) for name in modules)
        count = max(1, min(most, len(modules), math.ceil(work / MINUTES_PER_SHARD)))
        shards = pack(modules, count, runner)
        for number, shard in enumerate(shards, 1):
            label = ", ".join(shard) if len(shard) <= 3 else f"{len(shard)} libraries, shard {number} of {len(shards)}"
            jobs.append({"os": runner, "toolchain": toolchain, "label": label, "modules": " ".join(shard)})
    return jobs
