"""python3 -m unittest discover -s tools/tests"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from check_repo import maintainer_problems  # noqa: E402


class MaintainerLists(unittest.TestCase):
    def test_a_maintainer_is_enough(self):
        self.assertEqual(maintainer_problems({"kind": "builtin", "maintainers": ["Sunrisepeak"]}), [])

    def test_the_submitter_alone_is_enough(self):
        self.assertEqual(maintainer_problems({"kind": "builtin", "associate-maintainers": ["yizhinailong"]}), [])

    def test_a_builtin_library_needs_someone(self):
        self.assertEqual(len(maintainer_problems({"kind": "builtin"})), 1)
        self.assertEqual(len(maintainer_problems({"kind": "builtin", "inactive-maintainers": ["someone"]})), 1)

    def test_a_standalone_library_is_maintained_in_its_repository(self):
        self.assertEqual(maintainer_problems({"kind": "standalone"}), [])

    def test_a_person_is_in_one_state(self):
        entry = {"kind": "builtin", "maintainers": ["Sunrisepeak"], "associate-maintainers": ["sunrisepeak"]}
        self.assertEqual(len(maintainer_problems(entry)), 1)
        entry = {"kind": "builtin", "maintainers": ["a", "a"]}
        self.assertEqual(len(maintainer_problems(entry)), 1)

    def test_a_login_is_a_github_login(self):
        for bad in ("", "-x", "x-", "two words", "@x", "a" * 40):
            self.assertTrue(maintainer_problems({"kind": "builtin", "maintainers": [bad]}), bad)
        for good in ("a", "x-y", "Sunrisepeak", "a" * 39):
            self.assertEqual(maintainer_problems({"kind": "builtin", "maintainers": [good]}), [], good)

    def test_a_list_is_a_list_of_strings(self):
        self.assertTrue(maintainer_problems({"kind": "builtin", "maintainers": "Sunrisepeak"}))
        self.assertTrue(maintainer_problems({"kind": "builtin", "maintainers": [1]}))


if __name__ == "__main__":
    unittest.main()
