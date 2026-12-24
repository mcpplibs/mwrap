"""python3 -m unittest discover -s tools/tests"""

import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import check_headers  # noqa: E402


class PublicHeaders(unittest.TestCase):
    def project(self, root: Path, packages: dict[str, list[str]]) -> Path:
        """A project whose compile commands name each package's directory of these headers."""
        arguments = ["cc", "-I" + str(root / "own")]
        for package, names in packages.items():
            directory = root / f"compat-x-{package}" / "1.0" / "include"
            for name in names:
                (directory / name).parent.mkdir(parents=True, exist_ok=True)
                (directory / name).write_text("")
            arguments.append(f"-isystem{directory}")
        database = root / "target" / "triple" / "hash" / "compile_commands.json"
        database.parent.mkdir(parents=True)
        database.write_text(json.dumps([{"file": "main.cpp", "arguments": arguments}]))
        return root

    def check(self, packages: dict[str, list[str]]) -> list[str]:
        with tempfile.TemporaryDirectory() as tmp:
            project = self.project(Path(tmp), packages)
            return check_headers.problems(check_headers.public_directories(project))

    def test_the_librarys_own_headers_pass(self):
        self.assertEqual(self.check({"a": ["a.h", "a/detail.h"], "b": ["b.h"]}), [])

    def test_a_standard_header_is_shadowed_whatever_its_case(self):
        found = self.check({"libpcap": ["VERSION", "pcap.h"]})
        self.assertEqual(len(found), 1)
        self.assertIn("<VERSION>", found[0])

    def test_a_system_header_is_shadowed_unless_it_is_deliberate(self):
        self.assertIn("<sys/queue.h>", self.check({"libevent": ["sys/queue.h"]})[0])
        self.assertEqual(self.check({"libcap": ["sys/capability.h"]}), [])

    def test_two_packages_cannot_both_have_a_header(self):
        found = self.check({"a": ["config.h"], "b": ["Config.h"]})
        self.assertEqual(len(found), 1)
        self.assertIn("compat.a", found[0])
        self.assertIn("compat.b", found[0])


if __name__ == "__main__":
    unittest.main()
