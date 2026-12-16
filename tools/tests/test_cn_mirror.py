"""python3 -m unittest discover -s tools/tests"""

import hashlib
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import cn_mirror as cm  # noqa: E402

DESCRIPTOR = '''-- SPDX-License-Identifier: CC0-1.0
package = {
    spec = "1",
    namespace = "compat",
    name = "demo",
    xpm = {
        linux = {
            ["1.2.3"] = {
                url = "https://example.org/demo-1.2.3.tar.gz",
                sha256 = "%s",
                -- a comment mentioning GLOBAL = "not a url"
            },
            ["2.0.0"] = {
                url = {
                    GLOBAL = "https://example.org/demo-2.0.0.tar.gz",
                    CN = "https://gitcode.com/mcpp-res/demo/releases/download/2.0.0/demo-2.0.0.tar.gz",
                },
                sha256 = "%s",
            },
        },
        macosx = { ref = "linux" },
        windows = { ref = "linux" },
    },
}
''' % ("a" * 64, "b" * 64)


class Parsing(unittest.TestCase):
    def test_version_entries_read_the_plain_and_table_forms(self):
        entries = cm.version_entries(DESCRIPTOR)
        self.assertEqual([e["version"] for e in entries], ["1.2.3", "2.0.0"])
        self.assertEqual(entries[0]["global"], "https://example.org/demo-1.2.3.tar.gz")
        self.assertIsNone(entries[0]["cn"])
        self.assertEqual(entries[1]["global"], "https://example.org/demo-2.0.0.tar.gz")
        self.assertEqual(entries[1]["cn"],
                         "https://gitcode.com/mcpp-res/demo/releases/download/2.0.0/demo-2.0.0.tar.gz")


class Planning(unittest.TestCase):
    def test_a_plan_has_a_release_then_its_asset(self):
        with tempfile.TemporaryDirectory() as scratch:
            base = Path(scratch)
            payload = b"archive bytes"
            sha = hashlib.sha256(payload).hexdigest()
            entry = {"version": "1.2.3", "sha256": sha, "global": "https://example.org/demo-1.2.3.tar.gz", "cn": None}
            plan = cm.plan_for([("demo", entry)], base, fetch=lambda url: payload)
            self.assertEqual(plan[0], {"platform": "gitcode", "org": "mcpp-res", "repo": "demo", "tag": "1.2.3"})
            self.assertEqual(plan[1]["after"], 0)
            asset = plan[1]["assets"][0]
            self.assertEqual(asset["file"], "demo-1.2.3.tar.gz")
            self.assertEqual(asset["sha256"], sha)
            self.assertTrue(Path(asset["path"]).is_file())

    def test_a_wrong_archive_digest_is_refused(self):
        with tempfile.TemporaryDirectory() as scratch:
            entry = {"version": "1.2.3", "sha256": "0" * 64, "global": "https://example.org/demo-1.2.3.tar.gz", "cn": None}
            with self.assertRaises(SystemExit):
                cm.plan_for([("demo", entry)], Path(scratch), fetch=lambda url: b"other")

    def test_an_existing_cn_entry_is_verify_only(self):
        entry = {"version": "2.0.0", "sha256": "b" * 64, "global": "https://example.org/demo-2.0.0.tar.gz",
                 "cn": "https://gitcode.com/mcpp-res/demo/releases/download/2.0.0/demo-2.0.0.tar.gz"}
        plan = cm.plan_for([("demo", entry)], Path("."), fetch=lambda url: b"unused", download_global=False)
        asset = plan[1]["assets"][0]
        self.assertNotIn("path", asset)
        self.assertEqual(asset["file"], "demo-2.0.0.tar.gz")

    def test_verify_compares_the_cn_bytes(self):
        payload = b"same bytes"
        sha = hashlib.sha256(payload).hexdigest()
        entry = {"version": "2.0.0", "sha256": sha, "global": "https://example.org/demo-2.0.0.tar.gz",
                 "cn": "https://gitcode.com/mcpp-res/demo/releases/download/2.0.0/demo-2.0.0.tar.gz"}
        self.assertEqual(cm.verify_entries([("demo", entry)], fetch=lambda url: payload), [])
        self.assertEqual(len(cm.verify_entries([("demo", entry)], fetch=lambda url: b"different")), 1)

    def test_a_descriptor_without_cn_fails_verify(self):
        entry = {"version": "1.2.3", "sha256": "a" * 64, "global": "https://example.org/demo-1.2.3.tar.gz", "cn": None}
        self.assertEqual(len(cm.verify_entries([("demo", entry)], fetch=lambda url: b"x")), 1)


if __name__ == "__main__":
    unittest.main()
