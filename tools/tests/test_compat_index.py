"""python3 -m unittest discover -s tools/tests"""

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import compat_index as ci  # noqa: E402

ACCESSKIT = '''package = {
    name        = "accesskit",
    namespace   = "compat",

    -- A new release is found by the updater.
    extensions = {
        autoupdate = {
            tag = "${version}",
            url = "https://example.org/${tag}.zip",
        },
    },

    xpm = { linux = {} },
}
'''

MIXED = '''package = {
    name = "x",
    extensions = {
        autoupdate = { tag = "v${version}", url = "https://example.org/${tag}.tgz" },
        other      = { key = "kept" },
    },
    xpm = {},
}
'''

LIBARCHIVE = '''package = {
    namespace = "compat", name = "libarchive",
    mcpp = {
        deps = {
            ["compat.zlib"]  = "1.3.2",
            ["compat.bzip2"] = "1.0.8", -- ["compat.nothing"] in a comment is still read; a descriptor does not write one
        },
        features = { ["x"] = { deps = { ["compat.xz"] = "5.8.3" } } },
    },
}
'''

MWRAP_LUA = '''package = {
    name = "mwrap",
    extensions  = {
        autoupdate = {
            tag = "v${version}",
            url = "https://github.com/mcpplibs/mwrap/archive/refs/tags/v${version}.tar.gz",
        },
    },

    xpm = {
        linux = {
            ["2026.12.12.1"] = {
                -- No CN mirror yet.
                url    = "https://github.com/mcpplibs/mwrap/archive/refs/tags/v2026.12.12.1.tar.gz",
                sha256 = "%s",
            },
        },
        macosx = { ref = "linux" },
        windows = { ref = "linux" },
    },
}
''' % ("a" * 64)


class Descriptors(unittest.TestCase):
    def test_identity(self):
        self.assertEqual(ci.identity(ACCESSKIT), ("compat", "accesskit"))

    def test_autoupdate_alone_takes_extensions_with_it(self):
        text = ci.strip_autoupdate(ACCESSKIT)
        self.assertNotIn("autoupdate", text)
        self.assertNotIn("extensions", text)
        self.assertIn("xpm = { linux = {} }", text)
        self.assertEqual(ci.block_end(text, text.index("{")), len(text.rstrip("\n")))

    def test_autoupdate_beside_another_extension_leaves_it(self):
        text = ci.strip_autoupdate(MIXED)
        self.assertNotIn("autoupdate", text)
        self.assertIn('other      = { key = "kept" }', text)
        self.assertIn("extensions = {", text)

    def test_a_descriptor_without_one_is_unchanged(self):
        self.assertEqual(ci.strip_autoupdate("package = { name = \"z\" }\n"), "package = { name = \"z\" }\n")

    def test_the_notice_is_added_once(self):
        once = ci.with_notice("package = {}\n")
        self.assertTrue(once.startswith(ci.LICENCE))
        self.assertEqual(ci.with_notice(once), once)

    def test_dependencies_are_the_compat_names_in_deps_tables(self):
        self.assertEqual(ci.dependencies(LIBARCHIVE), {"zlib", "bzip2", "nothing", "xz"})


class Closure(unittest.TestCase):
    DESCRIPTORS = {"a": 'deps = { ["compat.b"] = "1" }', "b": 'deps = { ["compat.c"] = "1" }', "c": "", "d": ""}

    def test_everything_reached(self):
        reached, missing = ci.closure({"a"}, self.DESCRIPTORS)
        self.assertEqual((reached, missing), ({"a", "b", "c"}, set()))

    def test_a_name_without_a_descriptor_is_missing(self):
        self.assertEqual(ci.closure({"a", "z"}, self.DESCRIPTORS)[1], {"z"})

    def test_users_are_the_dependents_at_any_distance(self):
        self.assertEqual(ci.users("c", self.DESCRIPTORS), {"a", "b", "c"})
        self.assertEqual(ci.users("d", self.DESCRIPTORS), {"d"})


class Manifests(unittest.TestCase):
    def test_compat_names_however_toml_nests_them(self):
        data = {"feature-deps": {"z": {"compat": {"zlib": "1.3.2"}}, "y": {"compat.cjson": "1"}},
                "dev-dependencies": {"compat": {"gtest": "1.15.2"}},
                "indices": {"compat": {"path": "../mcpp/index"}}}
        self.assertEqual(ci.manifest_compat(data), {"zlib", "cjson", "gtest"})


class Mirror(unittest.TestCase):
    def test_the_tree_hash_follows_names_and_contents(self):
        with tempfile.TemporaryDirectory() as scratch:
            directory = Path(scratch)
            (directory / "a.lua").write_text("one", encoding="utf-8")
            (directory / "b.lua").write_text("two", encoding="utf-8")
            first = ci.tree_hash(directory)
            self.assertEqual(first, ci.tree_hash(directory))
            (directory / "b.lua").write_text("three", encoding="utf-8")
            self.assertNotEqual(first, ci.tree_hash(directory))
            (directory / "README.md").write_text("not a descriptor", encoding="utf-8")
            self.assertEqual(ci.tree_hash(directory), ci.tree_hash(directory))

    def test_a_version_is_added_after_the_last_and_the_pattern_is_kept(self):
        text = ci.add_version(ci.strip_autoupdate(MWRAP_LUA), "2026.12.13.1", "b" * 64)
        self.assertIn('["2026.12.13.1"] = {', text)
        self.assertIn("v2026.12.13.1.tar.gz", text)
        self.assertIn("b" * 64, text)
        self.assertLess(text.index("2026.12.12.1"), text.index("2026.12.13.1"))
        self.assertIn("macosx = { ref = \"linux\" }", text)
        self.assertNotIn("autoupdate", text)
        self.assertEqual(ci.add_version(text, "2026.12.13.1", "c" * 64), text)

    def test_sync_copies_records_and_refuses_a_deletion(self):
        with tempfile.TemporaryDirectory() as scratch:
            base = Path(scratch)
            packages, index = base / "owned", base / "index"
            packages.mkdir()
            (index / "pkgs" / "mwrap").mkdir(parents=True)
            (index / "pkgs" / "mwrap" / "mwrap.lua").write_text(MWRAP_LUA, encoding="utf-8")
            (packages / "zlib.lua").write_text("zlib", encoding="utf-8")
            (packages / "lz4.lua").write_text("lz4", encoding="utf-8")
            self.assertEqual(ci.sync(index, "2026.12.13.1", "d" * 64, packages), ["lz4", "zlib"])
            mirror = index / ci.MIRROR
            self.assertEqual((mirror / "zlib.lua").read_text(encoding="utf-8"), "zlib")
            record = (index / ci.RECORDS / "SYNC.toml").read_text(encoding="utf-8")
            self.assertIn(ci.tree_hash(mirror), record)
            self.assertIn('version     = "2026.12.13.1"', record)
            self.assertIn("[builtin]", (index / ci.RECORDS / "LIBRARIES.toml").read_text(encoding="utf-8"))
            self.assertIn("2026.12.13.1", (index / "pkgs" / "mwrap" / "mwrap.lua").read_text(encoding="utf-8"))
            self.assertEqual(ci.check_checkout(index, {"zlib": "", "lz4": ""}), [])
            # a second sync changes nothing
            self.assertEqual(ci.sync(index, None, None, packages), [])
            # a change made in the mirror is found, and a deletion in mcpp/index is refused
            (mirror / "zlib.lua").write_text("edited in mcpp-index", encoding="utf-8")
            self.assertTrue(any("SYNC.toml" in p for p in ci.check_checkout(index, {"zlib": "", "lz4": ""})))
            (packages / "lz4.lua").unlink()
            with self.assertRaises(SystemExit):
                ci.sync(index, None, None, packages)

    def test_the_library_list_keeps_the_first_day_of_each_library(self):
        with tempfile.TemporaryDirectory() as scratch:
            base = Path(scratch)
            catalog, record = base / "catalog.toml", base / "LIBRARIES.toml"
            entry = '[[library]]\nname = "{}"\nkind = "{}"\n'
            catalog.write_text(entry.format("zlib", "builtin") + entry.format("openssl", "standalone"), encoding="utf-8")
            record.write_text(ci.library_list(catalog, record, "2026-12-01"), encoding="utf-8")
            catalog.write_text(entry.format("zlib", "standalone") + entry.format("openssl", "standalone") +
                               entry.format("lz4", "builtin"), encoding="utf-8")
            data = ci.tomllib.loads(ci.library_list(catalog, record, "2026-12-25"))
            self.assertEqual(data["builtin"], {"lz4": "2026-12-25"})
            # a library that left the collection's own tree keeps the day it first came
            self.assertEqual(data["standalone"], {"openssl": "2026-12-01", "zlib": "2026-12-01"})

    def test_a_hotfix_in_mcpp_index_blocks_the_next_sync_until_acknowledged(self):
        with tempfile.TemporaryDirectory() as scratch:
            base = Path(scratch)
            packages, index = base / "owned", base / "index"
            packages.mkdir()
            (packages / "zlib.lua").write_text("zlib", encoding="utf-8")
            ci.sync(index, None, None, packages)
            mirror = index / ci.MIRROR
            (mirror / "zlib.lua").write_text("zlib, patched by an administrator", encoding="utf-8")
            (index / ci.RECORDS / "SYNC.toml").write_text(
                f'source = "mcpplibs/mwrap"\nhotfix = "a build fix"\ntree_sha256 = "{ci.tree_hash(mirror)}"\n', encoding="utf-8")
            found = ci.check_checkout(index, {"zlib": "zlib"})
            self.assertTrue(any("hotfix" in p for p in found))
            self.assertFalse(any("not what" in p for p in found))
            with self.assertRaises(SystemExit):
                ci.sync(index, None, None, packages)
            self.assertEqual(ci.sync(index, None, None, packages, acknowledge_hotfix=True), ["zlib"])
            self.assertEqual(ci.check_checkout(index, {"zlib": "zlib"}), [])

    def test_a_name_in_both_directories_is_refused(self):
        with tempfile.TemporaryDirectory() as scratch:
            index = Path(scratch)
            (index / "pkgs" / "compat").mkdir(parents=True)
            (index / "pkgs" / "compat" / "zlib.lua").write_text("x", encoding="utf-8")
            self.assertTrue(any("outside" in p for p in ci.check_checkout(index, {"zlib": ""})))


class Repository(unittest.TestCase):
    def test_a_descriptor_has_a_limit_and_one_over_it_does_not_grow(self):
        def lines(n):
            return "\n" * n
        most = ci.MOST_LINES
        self.assertEqual(ci.over_limit({"a": lines(most), "long": lines(most + 9)}, {"long": most + 9}), [])
        new = ci.over_limit({"a": lines(most + 1)}, {})
        self.assertEqual(len(new), 1)
        self.assertIn("-m", new[0])
        self.assertIn("does not grow", ci.over_limit({"long": lines(most + 10)}, {"long": most + 9})[0])
        self.assertIn("write that number", ci.over_limit({"long": lines(most + 5)}, {"long": most + 9})[0])
        for short in ({"long": lines(most)}, {}):
            self.assertIn("take 'long' out", ci.over_limit(short, {"long": most + 9})[0])

    def test_this_repository_is_closed_and_well_formed(self):
        self.assertEqual(ci.check(parse=False), [])


if __name__ == "__main__":
    unittest.main()
