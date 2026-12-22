"""python3 -m unittest discover -s tools/tests"""

import sys
import unittest
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from ci_shards import ARM_LEGS, LEGS, MINUTES, OPENKAL_LEGS, plan  # noqa: E402
from mwrap_repo import NOT_ON, module_names  # noqa: E402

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


if __name__ == "__main__":
    unittest.main()
