"""python3 -m unittest discover -s tools/tests"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import gen_codeowners  # noqa: E402
from check_repo import discover_problems, maintainer_problems, openkal_problems, workflow_jobs  # noqa: E402
from mwrap_repo import ROOT  # noqa: E402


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


CATALOG = {"library": [
    {"name": "zlib", "kind": "builtin", "maintainers": ["Sunrisepeak"]},
    {"name": "lz4", "kind": "builtin", "maintainers": ["sunrisepeak", "alice"], "associate-maintainers": ["bob"]},
    {"name": "spdlog", "kind": "builtin", "associate-maintainers": ["bob"]},
    {"name": "slint", "kind": "standalone", "maintainers": ["carol"]},
]}


class CodeOwners(unittest.TestCase):
    def test_the_repository_maintainers_own_everything(self):
        self.assertRegex(gen_codeowners.wanted(CATALOG), r"(?m)^\*\s+@Sunrisepeak$")

    def test_a_library_with_a_maintainer_of_its_own_has_a_row(self):
        text = gen_codeowners.wanted(CATALOG)
        self.assertRegex(text, r"(?m)^/modules/lz4/\s+@Sunrisepeak @alice$")
        self.assertRegex(text, r"(?m)^/templates/lz4-\*/\s+@Sunrisepeak @alice$")

    def test_no_row_for_an_associate_a_standalone_library_or_the_repository_maintainer_alone(self):
        text = gen_codeowners.wanted(CATALOG)
        for name in ("zlib", "spdlog", "slint", "bob", "carol"):
            self.assertNotIn(name, text.replace("# Written", ""), name)

    def test_the_file_is_what_the_catalog_says(self):
        from mwrap_repo import load_toml
        self.assertEqual((ROOT / ".github" / "CODEOWNERS").read_text(encoding="utf-8"),
                         gen_codeowners.wanted(load_toml(ROOT / "catalog.toml")))


class Workflow(unittest.TestCase):
    def test_the_check_the_ruleset_names_is_a_job(self):
        names = {job.get("name") or key for key, job in workflow_jobs(ROOT / ".github" / "workflows" / "ci.yml").items()}
        self.assertIn("CI", names)


class TestDiscovery(unittest.TestCase):
    def test_the_sources_beside_the_manifest_are_found(self):
        self.assertEqual(discover_problems({"test": {"discover": ["*.cpp"]}}), [])

    def test_a_manifest_without_discover_finds_no_test(self):
        self.assertEqual(len(discover_problems({})), 1)
        self.assertEqual(len(discover_problems({"test": {}})), 1)

    def test_another_pattern_is_not_the_layout(self):
        self.assertEqual(len(discover_problems({"test": {"discover": ["tests/*.cpp"]}})), 1)


class OpenkalMembers(unittest.TestCase):
    BUILTIN = {"zlib", "lz4", "c_ares"}

    def test_a_listed_library_is_fine(self):
        data = {"members": {"zlib": "compression"}, "not_yet": {"c_ares": "-lpthread"}}
        self.assertEqual(openkal_problems(data, self.BUILTIN), [])

    def test_a_name_that_is_not_a_builtin_library_is_refused(self):
        self.assertEqual(len(openkal_problems({"members": {"nope": "x"}}, self.BUILTIN)), 1)

    def test_a_library_is_in_one_table(self):
        data = {"members": {"zlib": "x"}, "not_yet": {"zlib": "y"}}
        self.assertEqual(len(openkal_problems(data, self.BUILTIN)), 1)

    def test_a_value_is_a_text(self):
        self.assertEqual(len(openkal_problems({"members": {"zlib": ""}}, self.BUILTIN)), 1)
        self.assertEqual(len(openkal_problems({"members": {"zlib": 1}}, self.BUILTIN)), 1)

    def test_the_file_of_this_repository_is_well_formed(self):
        import tomllib
        from check_repo import load_toml
        catalog = load_toml(ROOT / "catalog.toml")["library"]
        builtin = {entry["name"] for entry in catalog if entry["kind"] == "builtin"}
        data = tomllib.loads((ROOT / "tools" / "openkal_members.toml").read_text(encoding="utf-8"))
        self.assertEqual(openkal_problems(data, builtin), [])


if __name__ == "__main__":
    unittest.main()
