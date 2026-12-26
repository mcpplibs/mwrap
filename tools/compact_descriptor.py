#!/usr/bin/env python3
"""The generated C of a compat descriptor, without what no compiler reads.

    compact_descriptor.py <name> [<name> ...]     rewrite mcpp/index/pkgs/compat/<name>.lua
    compact_descriptor.py --check                 every descriptor over 2,000 lines is as this writes it

A descriptor carries what a release archive lacks: the output of Bison and flex, of configure, of a library's own
generators. That output is made for a debugger that has the grammar beside it, and half of it is layout. In the files
a library compiles and in its private headers

  * comments go, the first that states a licence or a copyright excepted; blanks are one, lines begin at their first
    word, and there is no empty one. What `#line' gives to the grammar keeps its lines: a library's messages name them;
  * a table of terminal descriptions (ncurses' fallback.c) names its entries by index and leaves the absent out, which
    are zero.

A header the library's users include keeps its comments, except those that hold a definition configure did not make
(`/* #undef X */').

What a file means is held to what it meant: the words of each, and the ends of its directives, are compared, and a
table is compared entry by entry. A file that would differ is an error and nothing is written.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import ROOT  # noqa: E402

PACKAGES = ROOT / "mcpp" / "index" / "pkgs" / "compat"
LONG = 2000

PIECE = re.compile(r"""(?P<comment>//(?:\\\n|[^\n])*|/\*.*?\*/)|(?P<text>"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')|(?P<other>.)""", re.S)
WORD = re.compile(r"""(?:u8|[uUL])?"(?:\\.|[^"\\\n])*"|(?:u8|[uUL])?'(?:\\.|[^'\\\n])*'|\.?\d(?:[eEpP][+-]|[\w.])*|\w+|\#\#|<<=|>>=|\.\.\.|->|\+\+|--|<<|>>|[<>=!+\-*/%&|^]=|&&|\|\||\S""", re.S)
STATES = re.compile(r"copyright|licen[cs]e|spdx", re.I)
UNDEF = re.compile(r"/\*\s*#\s*undef\s+\w+\s*\*/|//\s*#\s*undef\s+\w+\s*")
FILE = re.compile(r'(?P<head>\["(?P<path>mcpp_generated/[^"]+)"\]\s*=\s*)\[(?P<eq>=*)\[(?P<body>.*?)\](?P=eq)\]', re.S)
TABLE = re.compile(r"static (?P<type>char \*|char|NCURSES_INT2) (?P<name>\w+_(?:string|bool|number)_data)\[(?P<size>\d*)\] = \{\n(?P<entries>.*?)\n\};", re.S)
LINE = re.compile(r'\s*#\s*line\s+\d+\s+"(?P<file>[^"]+)"')
ENDED = "\0"
ABSENT = {"char *": "ABSENT_STRING", "char": "FALSE"}       # both are zero; an absent number is -1 and stays


def without_comments(text, every=True):
    """The text with a blank for each comment; `every' false: for those of a definition that is not made."""
    kept = False
    out = []
    for m in PIECE.finditer(text):
        comment = m["comment"]
        if comment is None:
            out.append(m[0])
        elif not (every or UNDEF.fullmatch(comment)):
            out.append(comment)
        elif every and not kept and STATES.search(comment):
            kept = True
            out.append(comment)
        else:
            # The ends of line within it are marked, where the count of lines is kept (`compact').
            out.append(" " + ENDED * comment.count("\n") if every else " ")
    return "".join(out)


def meaning(text):
    """What a compiler reads: the words, with the ends of the directives, and whether a macro takes arguments."""
    text = re.sub(r"\\\n", " ", "".join(" " if m["comment"] else m[0] for m in PIECE.finditer(text)))
    out = []
    for line in text.split("\n"):
        directive = line.lstrip().startswith("#")
        out += WORD.findall(line)
        if directive:
            out.append("(" if re.match(r"\s*#\s*define\s+\w+\(", line) else ".")
            out.append("\n")
    return out


def compact(text, name=""):
    """`name': the file's own, which its `#line' gives back what the grammar does not have."""
    lines, in_comment, of_grammar = [], False, False
    for line in without_comments(text).split("\n"):
        # The comment that stays, as it is.
        if in_comment or re.match(r"\s*(/\*|//)", line):
            in_comment = "*/" not in line and not line.lstrip().startswith("//")
            lines.append(line.rstrip())
            continue
        ended, line = line.count(ENDED), line.replace(ENDED, "")
        line = "".join(m[0] if m["text"] else re.sub(r"[ \t]+", " ", m[0]) for m in
                       re.finditer(r"""(?P<text>"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')|[^"']+|["']""", line)).strip()
        if given := LINE.match(line):
            of_grammar = Path(given["file"]).name != name
        # An empty line ends a macro whose last line is continued.
        if line or of_grammar or lines and lines[-1].endswith("\\"):
            lines += [line] + [""] * (ended if of_grammar else 0)
    return "\n".join(lines).strip("\n") + "\n"


def entries_of(body):
    """The entries of a table of one word each, by index; `[n] = word' states where it stands."""
    out, at = {}, 0
    for item in filter(None, (i.strip() for i in body.replace("\n", " ").split(","))):
        placed = re.fullmatch(r"\[(\d+)\] = (\S+)", item)
        at, word = (int(placed[1]), placed[2]) if placed else (at, item)
        out[at] = word
        at += 1
    return out


def sparse_tables(text):
    def table(m):
        absent = ABSENT.get(m["type"])
        entries = entries_of(m["entries"])
        if absent is None or m["size"] or not entries:
            return m[0]
        out, expected = [], 0
        for at, word in sorted(entries.items()):
            if word == absent:
                continue
            out.append(word if at == expected else f"[{at}] = {word}")
            expected = at + 1
        size = max(entries) + 1
        new = f"static {m['type']} {m['name']}[{size}] = {{\n{', '.join(out)}\n}};"
        again = entries_of(TABLE.fullmatch(new)["entries"])
        assert {i: again.get(i, absent) for i in range(size)} == entries, m["name"]
        return new
    return TABLE.sub(table, text)


def public_dirs(descriptor):
    def dirs(key):
        m = re.search(rf"^ {{8}}{key}\s*=\s*\{{(.*?)\}}", descriptor, re.S | re.M)
        return set(re.findall(r'"([^"]+)"', m[1])) if m else set()
    return dirs("include_dirs") - dirs("private_include_dirs")


def rewritten(descriptor):
    public = public_dirs(descriptor)

    def one(m):
        path, body = m["path"], m["body"].removeprefix("\n")
        if not re.search(r"\.(c|h)$", path):
            return m[0]
        if path.endswith(".h") and any(path.startswith(d + "/") for d in public):
            new = re.sub(r"\n{3,}", "\n\n", re.sub(r"(?m)^[ \t]+$", "", without_comments(body, every=False)))
        else:
            new = compact(body, Path(path).name)
        if meaning(new) != meaning(body):
            raise SystemExit(f"{path}: the file would read otherwise")
        if path.endswith("/fallback.c"):
            new = sparse_tables(new)
        return f"{m['head']}[{m['eq']}[\n{new}]{m['eq']}]"
    return FILE.sub(one, descriptor)


def main(argv):
    if argv == ["--check"]:
        long = [p for p in sorted(PACKAGES.glob("*.lua")) if p.read_text(encoding="utf-8").count("\n") > LONG]
        late = [p.stem for p in long if rewritten(p.read_text(encoding="utf-8")) != p.read_text(encoding="utf-8")]
        for name in late:
            print(f"mcpp/index/pkgs/compat/{name}.lua: run tools/compact_descriptor.py {name}", file=sys.stderr)
        return 1 if late else 0
    if not argv or argv[0].startswith("-"):
        sys.exit(__doc__)
    for name in argv:
        path = PACKAGES / f"{name}.lua"
        before = path.read_text(encoding="utf-8")
        after = rewritten(before)
        path.write_text(after, encoding="utf-8")
        print(f"{name}: {len(before):,} -> {len(after):,} bytes, {before.count(chr(10)):,} -> {after.count(chr(10)):,} lines")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
