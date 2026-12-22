"""The feature resolve of tools/test_module.py, with mcpp replaced by canned results."""
import contextlib
import io
import subprocess
import sys
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import test_module  # noqa: E402

PASSED = subprocess.CompletedProcess([], 0, "", "")
EARLY_HOOK = subprocess.CompletedProcess([], 1, "", "xlings reported: E_INTERNAL: [glx-runtime] failed: install hook failed: x\n")
OTHER = subprocess.CompletedProcess([], 1, "", "error: no such version\n")


class Resolve(unittest.TestCase):
    def resolve(self, *results):
        with mock.patch.object(test_module.subprocess, "run", side_effect=list(results)) as run, \
                contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            return test_module.resolve_feature("cjson", "mcpp", ["cjson"]), run.call_count

    def test_a_hook_that_ran_early_is_tried_once_more(self):
        self.assertEqual(self.resolve(EARLY_HOOK, PASSED), (True, 2))
        self.assertEqual(self.resolve(EARLY_HOOK, EARLY_HOOK), (False, 2))

    def test_any_other_failure_is_not(self):
        self.assertEqual(self.resolve(OTHER), (False, 1))
        self.assertEqual(self.resolve(PASSED), (True, 1))


if __name__ == "__main__":
    unittest.main()
