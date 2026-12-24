#!/usr/bin/env python3
"""The headers the compat packages put on their consumers' include path.

A directory on that path is searched before the toolchain's own, by every consumer of the package, so a header there
must not have the name of a C, C++ or system header, or of a header another package puts there. A descriptor keeps the
directories of its own build in `private_include_dirs`, and where the public headers lie among internal ones it writes
one forwarding header each in `mcpp_generated/public` (compat.libpcap).

Usage, after `mcpp build` in a project that depends on the packages (tests/all-features, every library on):

    python3 tools/check_headers.py tests/all-features

It reads the project's compile_commands.json: the directories of a dependency's public headers are the `-isystem` ones.
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

# The C and C++ standard headers and POSIX's: compared without case, as macOS and Windows look a file up.
STANDARD = frozenset("""
algorithm any array atomic barrier bit bitset charconv chrono codecvt compare complex concepts condition_variable
coroutine deque exception execution expected filesystem flat_map flat_set format forward_list fstream functional future
generator initializer_list iomanip ios iosfwd iostream istream iterator latch limits list locale map mdspan memory
memory_resource mutex new numbers numeric optional ostream print queue random ranges ratio regex scoped_allocator
semaphore set shared_mutex source_location span spanstream sstream stack stacktrace stdexcept stdfloat stop_token
streambuf string string_view strstream syncstream system_error thread tuple type_traits typeindex typeinfo
unordered_map unordered_set utility valarray variant vector version
cassert cctype cerrno cfenv cfloat cinttypes climits clocale cmath csetjmp csignal cstdarg cstddef cstdint cstdio
cstdlib cstring ctime cuchar cwchar cwctype
assert.h complex.h ctype.h errno.h fenv.h float.h inttypes.h iso646.h limits.h locale.h math.h setjmp.h signal.h
stdalign.h stdarg.h stdatomic.h stdbit.h stdbool.h stdckdint.h stddef.h stdint.h stdio.h stdlib.h stdnoreturn.h
string.h tgmath.h threads.h time.h uchar.h wchar.h wctype.h
aio.h cpio.h dirent.h dlfcn.h fcntl.h fmtmsg.h fnmatch.h ftw.h glob.h grp.h iconv.h langinfo.h libgen.h monetary.h
mqueue.h ndbm.h netdb.h nl_types.h poll.h pthread.h pwd.h regex.h sched.h search.h semaphore.h spawn.h strings.h
syslog.h tar.h termios.h trace.h ulimit.h unistd.h utime.h utmpx.h wordexp.h
alloca.h argp.h byteswap.h elf.h endian.h err.h error.h features.h getopt.h libintl.h malloc.h memory.h paths.h
conio.h direct.h intrin.h io.h process.h windows.h winerror.h winsock.h winsock2.h ws2tcpip.h
""".split())
# A header below one of these directories is the C library's or the kernel's.
SYSTEM_DIRECTORIES = ("sys/", "linux/", "asm/", "asm-generic/", "bits/")
SUFFIXES = frozenset({".h", ".hpp", ".hxx", ".hh", ".ipp", ".inl", ".inc", ".tcc"})

# Deliberate: (package, header) -> why that package replaces it.
REPLACES = {
    ("libbpf", "linux/bpf.h"): "libbpf's own UAPI header, newer than the system's, which libbpf.h needs",
    ("libbpf", "linux/bpf_common.h"): "included by libbpf's linux/bpf.h",
    ("libbpf", "linux/btf.h"): "libbpf's own UAPI header, which btf.h needs",
    ("libiconv", "iconv.h"): "GNU libiconv is an implementation of <iconv.h>",
    ("libintl", "libintl.h"): "GNU libintl is an implementation of <libintl.h> (public where the C library has none)",
    ("libevent", "getopt.h"): "public on Windows alone, which has no <getopt.h>",
    ("libcap", "sys/capability.h"): "libcap's own header: it is the library's interface",
    ("libcap", "sys/securebits.h"): "libcap's own header",
    ("libacl", "sys/acl.h"): "libacl's own header: it is the library's interface",
}
# Deliberate: header -> why more than one package has it.
SHARED = {
    "khr/khrplatform.h": "the Khronos platform header, the same file in compat.glad and compat.khrplatform",
    "x11/extensions/xkbgeom.h": "libX11's header and xorgproto's, whose further part is under XKB_IN_SERVER (the X "
                                "server's build): a client reads the same declarations from either",
}


def public_directories(project: Path) -> dict[str, set[Path]]:
    """compat package -> the directories its consumers search, as the project's compile commands name them."""
    databases = [p for p in project.glob("target/*/*/compile_commands.json")]
    found: dict[str, set[Path]] = {}
    for database in databases:
        for entry in json.loads(database.read_text(encoding="utf-8")):
            arguments = iter(entry.get("arguments") or entry["command"].split())
            for argument in arguments:
                if not argument.startswith("-isystem"):
                    continue
                directory = Path(argument[len("-isystem"):] or next(arguments))
                for part in directory.parts:
                    if part.startswith("compat-x-"):
                        found.setdefault(part[len("compat-x-"):], set()).add(directory)
    return found


def headers(directory: Path) -> list[str]:
    out = []
    for path in directory.rglob("*"):
        suffix = path.suffix.lower()
        if (suffix in SUFFIXES or (not suffix and path.name.lower() in STANDARD)) and path.is_file():
            out.append(path.relative_to(directory).as_posix())
    return out


def problems(directories: dict[str, set[Path]]) -> list[str]:
    found: list[str] = []
    owners: dict[str, dict[str, Path]] = {}
    for package, roots in sorted(directories.items()):
        for root in sorted(roots):
            for name in headers(root):
                key = name.lower()
                owners.setdefault(key, {}).setdefault(package, root)
                if (key in STANDARD or key.startswith(SYSTEM_DIRECTORIES)) and (package, key) not in REPLACES:
                    found.append(f"compat.{package}: {root} puts <{name}> on its consumers' include path, "
                                 "which replaces the toolchain's")
    for key, packages in sorted(owners.items()):
        if len(packages) > 1 and key not in SHARED:
            where = ", ".join(f"compat.{p} ({d})" for p, d in sorted(packages.items()))
            found.append(f"<{key}> is on the include path of more than one package: {where}")
    return found


def main(argv: list[str]) -> int:
    if len(argv) != 1:
        print(__doc__, file=sys.stderr)
        return 2
    directories = public_directories(Path(argv[0]))
    if not directories:
        print(f"error: {argv[0]} has no compile_commands.json naming a compat package; build it first", file=sys.stderr)
        return 2
    found = problems(directories)
    for problem in found:
        print(f"error: {problem}", file=sys.stderr)
    if found:
        return 1
    print(f"ok: the public headers of {len(directories)} compat packages shadow and repeat nothing")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
