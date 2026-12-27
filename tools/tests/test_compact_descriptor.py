"""What compact_descriptor.py leaves out of generated C is what no compiler reads, and it says so where it is not."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import compact_descriptor as c  # noqa: E402

PARSER = '''/* A Bison parser. */

/* Copyright (C) 1984 the skeleton's authors. */

#line 2 "grammar.y"
#define INPUT(buf) \\
\t{ \\
\t  read (buf);   /* a comment */ \\
\t} \\
\\

#ifndef DONE
#define DONE  (1) // done
#endif

static const int   table[] =
{
     0,    1,   -2,
};
static const char *text = "a  /* no comment */  b";
'''


def descriptor(body, path="mcpp_generated/src/parser.c", public='"mcpp_generated/public"'):
    return (f'    mcpp = {{\n        include_dirs = {{ {public}, "*" }},\n        private_include_dirs = {{ "*" }},\n'
            f'        generated_files = {{\n            ["{path}"] = [==[\n{body}]==],\n        }},\n')


class Compact(unittest.TestCase):
    def test_the_words_of_a_file_stay_and_its_layout_goes(self):
        out = c.compact(PARSER)
        self.assertEqual(c.meaning(out), c.meaning(PARSER))
        self.assertIn("Copyright (C) 1984", out)
        for gone in ("a comment", "// done", "     0"):
            self.assertNotIn(gone, out)
        self.assertIn('"a  /* no comment */  b"', out)

    def test_what_the_grammar_has_keeps_its_lines(self):
        body = ('#line 7 "g.y"\n    { a (); /* b\n   c */\n\n      d ();\n    }\n#line 90 "out/parser.c"\n\n\n    break;\n')
        self.assertEqual(c.compact(body, "parser.c"),
                         '#line 7 "g.y"\n{ a ();\n\n\nd ();\n}\n#line 90 "out/parser.c"\nbreak;\n')

    def test_an_empty_line_that_ends_a_macro_stays(self):
        self.assertIn("} \\\n\\\n\n#ifndef DONE", c.compact(PARSER))
        self.assertNotEqual(c.meaning("#define A \\\n\n#endif\n"), c.meaning("#define A \\\n#endif\n"))

    def test_a_blank_that_makes_a_macro_an_object_is_part_of_its_meaning(self):
        self.assertNotEqual(c.meaning("#define A (x) 1\n"), c.meaning("#define A(x) 1\n"))

    def test_a_table_names_its_entries_and_leaves_the_absent_out(self):
        table = ("static char * vt_string_data[] = {\n\tvt_s_a,\n\tABSENT_STRING,\n\tABSENT_STRING,\n\tvt_s_b,\n\tvt_s_c,\n\tABSENT_STRING,\n};\n"
                 "static NCURSES_INT2 vt_number_data[] = {\n\tABSENT_NUMERIC,\n\t8,\n};\n")
        out = c.sparse_tables(table)
        self.assertIn("vt_string_data[6] = {\nvt_s_a, [3] = vt_s_b, vt_s_c\n};", out)
        self.assertIn("ABSENT_NUMERIC,\n\t8,", out)          # -1, which is no zero
        self.assertEqual(c.sparse_tables(out), out)

    def test_a_header_its_users_include_keeps_its_comments(self):
        body = "/* What f does. */\nint f(void);\n/* #undef HAVE_G */\n"
        out = c.rewritten(descriptor(body, "mcpp_generated/public/f.h"))
        self.assertIn("/* What f does. */", out)
        self.assertNotIn("#undef", out)
        self.assertNotIn("What f does", c.rewritten(descriptor(body, "mcpp_generated/private/f.h")))

    def test_what_it_writes_it_writes_again(self):
        once = c.rewritten(descriptor(PARSER))
        self.assertEqual(c.rewritten(once), once)

    def test_the_long_descriptors_are_as_it_writes_them(self):
        self.assertEqual(c.main(["--check"]), 0)


if __name__ == "__main__":
    unittest.main()
