"""python3 -m unittest discover -s tools/tests"""

import sys
import unittest
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from ci_shards import ARM_LEGS, CORE_LEGS, LEGS, MINUTES, OPENKAL_LEGS, on_runners, plan  # noqa: E402
from mwrap_repo import NOT_ON, module_names, not_on, platforms  # noqa: E402
from umbrella_features import PROGRAM_USES, left_out, outside  # noqa: E402

ALL = module_names()


def by_leg(jobs):
    legs = {}
    for job in jobs:
        legs.setdefault((job["os"], job["toolchain"]), []).append(job["modules"].split())
    return legs


class Plan(unittest.TestCase):
    def test_every_library_once_on_every_leg(self):
        legs = by_leg(plan(ALL))
        self.assertEqual(len(legs), len(LEGS))
        for shards in legs.values():
            self.assertEqual(Counter(name for shard in shards for name in shard), Counter(ALL))

    def test_the_whole_collection_is_a_few_jobs(self):
        self.assertEqual(len(plan(ALL)), sum(most for _, _, most in LEGS))
        self.assertLessEqual(len(plan(ALL)), 12)
        for legs in (ARM_LEGS, OPENKAL_LEGS):
            self.assertLessEqual(len(plan(ALL, legs)), legs[0][2])

    def test_a_few_libraries_are_one_job_a_leg(self):
        jobs = plan(["cjson", "lz4"])
        self.assertEqual(len(jobs), len(LEGS))
        self.assertEqual({job["label"] for job in jobs}, {"cjson, lz4"})
        self.assertEqual({job["modules"] for job in plan(["cjson"])}, {"cjson"})

    def test_each_workflow_gets_its_own_runners(self):
        for legs in (LEGS, CORE_LEGS):
            macos, others = on_runners(legs, macos=True), on_runners(legs, macos=False)
            self.assertEqual([leg[0] for leg in macos], ["macos-15"])
            self.assertEqual(sorted(macos + others), sorted(legs))
            self.assertFalse(any(leg[0].startswith("macos") for leg in others))

    def test_no_library_no_job(self):
        self.assertEqual(plan([]), [])

    def test_the_longest_libraries_are_apart(self):
        heaviest = sorted((m for m in MINUTES if m in ALL), key=MINUTES.get, reverse=True)[:3]
        for (runner, _), shards in by_leg(plan(ALL)).items():
            run = [m for m in heaviest if not (runner.startswith("windows") and "windows" in NOT_ON.get(m, {}))]
            homes = [next(i for i, shard in enumerate(shards) if m in shard) for m in run]
            self.assertEqual(len(set(homes)), min(len(run), len(shards)), runner)

    def test_every_weighted_library_exists(self):
        self.assertEqual(sorted(set(MINUTES) - set(ALL)), [])



class Platforms(unittest.TestCase):
    def test_windows_on_arm64_is_windows_too(self):
        self.assertEqual(platforms("windows-11-arm", "windows-11-arm"), ("windows", "windows-arm64"))
        self.assertEqual(platforms("win32", "ARM64"), ("windows", "windows-arm64"))
        self.assertEqual(platforms("windows-2025", "windows-2025"), ("windows",))
        self.assertEqual(platforms("win32", "X64"), ("windows",))
        self.assertEqual(platforms("darwin", "arm64"), ("macos",))
        self.assertEqual(platforms("linux", "aarch64"), ("linux",))

    def test_a_windows_entry_holds_on_arm64_and_an_arm64_entry_on_arm64_only(self):
        arm, x64 = ("windows", "windows-arm64"), ("windows",)
        self.assertTrue(not_on("grpc", arm))
        self.assertTrue(not_on("abseil", arm))
        self.assertIsNone(not_on("abseil", x64))
        self.assertIsNone(not_on("zlib", arm))

    def test_the_umbrella_turns_off_every_feature_of_a_library_left_out(self):
        known = module_names()
        self.assertEqual(left_out(["zlib", "imgui", "imgui-docking", "concurrentqueue-c-api"], known),
                         ["imgui", "imgui-docking", "concurrentqueue-c-api"])

    def test_the_umbrella_with_some_libraries_keeps_their_features_and_what_the_program_calls(self):
        known = module_names()
        features = [*PROGRAM_USES, "imgui", "imgui-docking", "lua"]
        self.assertEqual(outside(features, known, ["imgui"]), ["lua"])
        self.assertEqual(outside(features, known, []), ["imgui", "imgui-docking", "lua"])


if __name__ == "__main__":
    unittest.main()
