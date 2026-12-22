"""python3 -m unittest discover -s tools/tests

The C++ side of the export audit: the names Clang's AST gives for a header, and the names a module unit exports.
The Clang tests are skipped where there is no clang++ ($CXX)."""

import os
import shutil
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import new_lib  # noqa: E402
import surface  # noqa: E402

HEADER = """
#pragma once
#define LIB_VERSION 3
#define LIB_SQUARE(x) ((x) * (x))
#define OTHER_MACRO 1
struct apiTag {};
void* operator new(decltype(sizeof(0)), apiTag);
enum apiState { API_OK, API_ERROR };
#include "dependency.h"
namespace lib {
inline namespace v1 { struct widget {}; }
class logger {};
struct options {};
template <class T> class box {};
template <class T> T twice(T v);
template <class T> inline constexpr bool is_box = false;
template <class T> using boxed = box<T>;
void flush();
void flush(int);
logger& operator<<(logger&, int);
enum level { trace, debug };
enum class mode { fast, slow };
using handle = int;
typedef long ticks;
inline int counter = 0;
namespace sinks { class sink {}; }
namespace details { class hidden {}; void helper(); }
namespace { void internal(); }
static void file_local();
namespace alias = sinks;
}
namespace elsewhere { void other(); }
"""

CONFIG = {"lang": "c++", "headers": ["lib.h"], "namespaces": ["lib"], "exclude-namespaces": ["lib::details"],
          "prefixes": ["LIB_"]}


@unittest.skipUnless(shutil.which(os.environ.get("CXX", "clang++")), "no clang++")
class Declarations(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.scratch = tempfile.TemporaryDirectory()
        (Path(cls.scratch.name) / "dependency.h").write_text("void apiForeign();\n", encoding="utf-8")
        (Path(cls.scratch.name) / "lib.h").write_text(HEADER, encoding="utf-8")
        cls.names = surface.header_names(Path(cls.scratch.name), CONFIG)

    @classmethod
    def tearDownClass(cls):
        cls.scratch.cleanup()

    def test_types_templates_functions_and_variables(self):
        kinds = {"lib::logger": "class", "lib::options": "struct", "lib::box": "class-template",
                 "lib::twice": "function-template", "lib::is_box": "variable-template",
                 "lib::boxed": "alias-template", "lib::flush": "function", "lib::operator<<": "function",
                 "lib::level": "enum", "lib::mode": "enum", "lib::handle": "typedef", "lib::ticks": "typedef",
                 "lib::counter": "variable", "lib::sinks::sink": "class", "lib::alias": "namespace-alias"}
        for name, kind in kinds.items():
            self.assertEqual(self.names.get(name), kind, name)

    def test_an_inline_namespace_is_left_out_of_the_name(self):
        self.assertEqual(self.names.get("lib::widget"), "struct")
        self.assertNotIn("lib::v1::widget", self.names)

    def test_an_unscoped_enumerator_is_a_name_of_the_namespace_and_a_scoped_one_is_not(self):
        self.assertEqual(self.names.get("lib::trace"), "enumerator")
        self.assertNotIn("lib::fast", self.names)
        self.assertNotIn("lib::mode::fast", self.names)

    def test_what_is_not_interface_is_not_a_name(self):
        for name in ("lib::details::hidden", "lib::details::helper", "lib::details", "lib::internal",
                     "lib::file_local", "elsewhere::other"):
            self.assertNotIn(name, self.names, name)

    def test_one_name_for_every_overload(self):
        self.assertEqual(sum(1 for n in self.names if n == "lib::flush"), 1)

    def test_macros_are_those_with_the_prefix(self):
        self.assertEqual(self.names.get("LIB_VERSION"), "macro")
        self.assertEqual(self.names.get("LIB_SQUARE"), "function-macro")
        self.assertNotIn("OTHER_MACRO", self.names)

    def test_global_cpp_names_come_from_the_listed_headers(self):
        config = dict(CONFIG, namespaces=[""], prefixes=[])
        names = surface.header_names(Path(self.scratch.name), config)
        self.assertEqual(set(names), {"apiTag", "apiState", "API_OK", "API_ERROR", "operator new"})
        self.assertEqual(surface.exported_names("\n".join(surface.cxx_exports(names, {})), True), set(names))

    def test_what_an_include_brings_into_extern_c_is_not_the_headers(self):
        with tempfile.TemporaryDirectory() as scratch:
            (Path(scratch) / "system.h").write_text("typedef int foreign_t;\n", encoding="utf-8")
            (Path(scratch) / "lib.h").write_text(
                'extern "C" {\n#include "system.h"\ntypedef int own_t;\nvoid own(own_t);\n}\n', encoding="utf-8")
            config = dict(CONFIG, namespaces=[""], prefixes=[])
            self.assertEqual(set(surface.header_names(Path(scratch), config)), {"own_t", "own"})

    def test_the_skeleton_exports_each_namespace(self):
        text = "\n".join(surface.cxx_exports(self.names, {"lib::counter": "a reason"}))
        self.assertIn("export namespace lib {", text)
        self.assertIn("export namespace lib::sinks {", text)
        self.assertIn("using ::lib::logger;", text)
        self.assertIn("using ::lib::operator<<;", text)
        self.assertNotIn("lib::counter", text)
        self.assertNotIn("LIB_VERSION", text)


class Exports(unittest.TestCase):
    def test_c_keeps_the_global_form(self):
        self.assertEqual(surface.exported_names("export using ::zlibVersion;\nusing ::hidden;", cxx=False), {"zlibVersion"})

    def test_a_namespace_block_qualifies_nothing_by_itself(self):
        text = """
        module; #include <lib.h>
        export module m;
        export namespace lib {
        using ::lib::logger;   // a comment: using ::lib::commented;
        /* using ::lib::block; */
        using ::lib::operator <<;
        namespace sinks { using ::lib::sinks::sink; }
        }
        namespace lib { using ::lib::not_exported; }
        export using ::lib::alone;
        export { using ::lib::grouped; }
        using ::lib::private_one;
        """
        self.assertEqual(surface.exported_names(text, cxx=True),
                         {"lib::logger", "lib::operator<<", "lib::sinks::sink", "lib::alone", "lib::grouped"})


class NewLibWritesTheAuditConfig(unittest.TestCase):
    def written(self, **options):
        arguments = type("Arguments", (), {"header": ["lib-1/include/lib/lib.h"], "include": ["lib-1/include"], "prefix": [],
                                           "namespace": [], "exclude_namespace": [], "std": None, "source": "", "sha256": ""})()
        for name, value in options.items():
            setattr(arguments, name, value)
        out = {}
        original, new_lib.write = new_lib.write, lambda path, text: out.update(text=text)
        try:
            new_lib.surface_toml("lib", arguments, inline_upstream=False)
        finally:
            new_lib.write = original
        return surface.tomllib.loads(out["text"])

    def test_a_c_library_has_no_language(self):
        config = self.written(prefix=["LIB_"])
        self.assertNotIn("lang", config)
        self.assertEqual(config["prefixes"], ["LIB_"])

    def test_a_cxx_library_names_its_namespaces(self):
        config = self.written(namespace=["lib"], exclude_namespace=["lib::details"], prefix=["LIB_"])
        self.assertEqual((config["lang"], config["std"]), ("c++", "c++23"))
        self.assertEqual((config["namespaces"], config["exclude-namespaces"]), (["lib"], ["lib::details"]))
        self.assertEqual(config["skip"], {})


if __name__ == "__main__":
    unittest.main()
