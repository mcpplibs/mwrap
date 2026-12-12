---
name: mwrap-add-library
description: Add a library to the mwrap collection (mcpplibs/mwrap), end to end - admission check, a new built-in wrapper (tools/new_lib.py), an existing wrapper brought in from its repository (tools/migrate_repo.py) or a complex standalone one wired in, export audit, macro mapping, tests and templates on GCC and Clang, records, README, pull request. Use when asked to add, wrap, migrate or promote a library in mwrap, or to move a library's pin.
---

# Add a library to the mwrap collection

The procedure for people is [docs/contributing.md](../../../docs/contributing.md); the rules are
[docs/collection.md](../../../docs/collection.md). This skill is the same procedure with the
checks an agent has to make and the traps already met.

## 1. Decide before writing anything

- Admission (docs/collection.md, "How a library joins"): a known infrastructure library (upstream 1000+ stars or equal
  standing, or the developer's own `-m` repository at 100+ stars over a headers-only upstream), not an application or
  framework, no C++ modules upstream (an upstream with modules goes to mcpp-index directly). If it fails, stop and say so;
  encourage a repository of the developer's own first, `<owner>/<lib>-m`, package `<owner>.mwrap.<lib>`, which may go to mcpp-index.
- A complex wrapper stays a repository of its own (`mcpplibs/<lib>-m`, or the developer's `<owner>/<lib>-m`) with its own sheet; the
  collection only lists it: a `catalog.toml` entry, no feature, no re-export, no pinned version. Stars are a reference, not a check.
- An issue first (the add-a-library form), then one pull request that closes it. You prepare the pull request; the author reviews
  it by hand at least once, runs the tests locally and leaves the comment the template asks for. Say so to the user, list what
  to review, and do not write that comment for them or claim it was made.
- Kind (only two; the collection depends on no personal repository):
  - **builtin**, the default: `compat.<lib>` exists in mcpp-index (`pkgs/c/compat.<lib>.lua`) and
    the wrapper is module units and macro mappings. Read the descriptor: version, archive URL,
    sha256, `include_dirs`, the defines/features it gives consumers (e.g. `UTF8PROC_STATIC`).
    Check that it builds on Windows (a header that turns its API into `dllimport` or function
    pointers without a define, like bzlib.h, rules a library out until the descriptor handles it).
    A wrapper that already has a repository (`mcpplibs/<lib>-m`, or a personal `<owner>.mwrap.<lib>`)
    is brought in with `tools/migrate_repo.py` at its release tag, not rewritten.
  - **standalone**: the wrapper is complex (vendored sources, `build.mcpp`, patches or a port layer,
    build-time tools or plugins, target-dependent dependencies, a very large surface) and lives in
    `mcpplibs/<lib>-m`; opencv-m and ffmpeg-m are the type. The collection only lists it (a `catalog.toml` entry).
- The name is the upstream's short name, a module segment `[a-z][a-z0-9_]*`, and is never reused.

## 2. Scaffold

`python3 tools/new_lib.py builtin <lib> …` (options in its `--help` and in docs/contributing.md); a complex library is listed, not
scaffolded: add its `catalog.toml` entry and run `python3 tools/gen_readme.py`.
Run it from the repository root. With the xlings toolchain as `cc`, the preprocessor may lack a
sysroot; the audit's tool is Clang from xlings (`xlings install xim:llvm`; CI sets `CC=clang CXX=clang++`), or set
`CC=/usr/bin/gcc` (any system C compiler) for a C library in `new_lib.py` and `surface.py`.

## 3. Builtin: finish the surface

Loop on `python3 tools/surface.py check <lib>` until it passes:

- Object-like macros: the skeleton captures them as `inline constexpr auto value_X = (X);` in the
  global module fragment, `#undef`s them, and exports `inline constexpr auto X = value_X;` in
  `mcpplibs::mwrap::<lib>::macros`. Give struct initializers their type
  (`inline constexpr LZ4F_preferences_t …`), strings `const char*`, and a cast of an integer to a
  pointer `inline const` (it is not a constant expression).
- Function-like macros: a computation becomes a function in the macros namespace (`#undef` it in
  the fragment first; evaluate each argument once; `constexpr` when the macro was usable in constant
  expressions). A loop, `#`/`##` or conditional compilation stays a macro in
  `include/mwrap/<lib>/macros.hpp`: upstream's definition unchanged, plus the headers it needs (a
  macro that names `NULL` needs `<stddef.h>`).
- `[skip]` only with a reason: declaration/visibility macros, deprecation attributes,
  stringification helpers, build switches.
- Never edit an export to make a test pass; the audit compares against the headers.
- A C++ library (`lang = "c++"` in `surface.toml`; `new_lib.py --namespace NS`): Clang reads the declarations of the
  `namespaces`, so the names are qualified (`spdlog::logger`) and exported as `export namespace spdlog { using ::spdlog::logger; }`;
  an unscoped enumerator is a name of its own, one using-declaration covers every overload, `exclude-namespaces` leaves out
  `details`. `clang++` or `$CXX` must exist; the macros are handled as for C.
- A rule that cannot be met yet is a **Deviation** in the pull request, with its reason and its end
  (docs/contributing.md, "When a rule does not fit"); the licence, the SHA-256, passing tests and the author's review are not.

## 4. Bringing in an existing wrapper

`tools/migrate_repo.py <lib> --clone <checkout at mwrap-<version>> --index <mcpp-index>` (and
`--rename <owner>.mwrap=mcpplibs.mwrap` for a personal one). Then: the catalog entry becomes
`kind = "builtin"` with `migrated-from` and `maintainers` (the wrapper's author, if not the repository maintainer, is an
`associate-maintainers`; `docs/maintainers.md`); look for tests that include files outside
`tests/` (move them beside the test), features whose `MCPP_FEATURE_<F>` the tool renamed, nested test
projects, and templates (each must ask for `features = ["<lib>", ...]`). Do not touch the old
repository or its index entries; archiving it is a separate step after the merge.

## 5. Tests

- `modules/<lib>/tests/tests/*.cpp`, one program each, returning the number of failures. Exercise a
  real contract (a round trip, a parse, a query), `static_assert` the macro constants, include the
  macro header before the imports when there is one.
- Standalone: a short use that proves the feature brings the package (`modules/slint/tests`).
- A template per library, `templates/<lib>/`; `tools/test_module.py` renders and runs it.
- `python3 tools/test_module.py <lib>` and `python3 tools/test_module.py <lib> -- --toolchain llvm@23.1.3`.
  CI adds macOS and Windows; report what ran where, and never claim a leg that did not run.

## 6. Records and pull request

- `python3 tools/gen_umbrella.py` (writes the umbrella module `mcpplibs.mwrap` from the features), then
  `python3 tools/check_repo.py`, `python3 tools/gen_readme.py`, `python3 -m unittest discover -s tools/tests`.
  `gen_readme.py` writes the library tables of README.md and README.zh.md and the feature list of
  `docs/skill.md` (the collection's sheet for agents): never edit those blocks by hand. Add the
  catalog entry's `summary` and `summary_zh`; the rest of the READMEs is not touched by a new library.
- A new built-in library also goes into `tests/all-features/mcpp.toml` (every library on at once, through
  `import mcpplibs.mwrap;`); `check_repo.py` demands it. If it clashes with another (a header name two
  `compat.*` packages share, a name two modules both export), do not hide it: leave the library out there with its
  reason in `ALL_FEATURES_EXCLUDED` and in the manifest comment, and say so in the pull request.
- When writing user code that turns on several libraries, import the modules you use, not the umbrella.
- Prompts and technical terms (feature, import, template, skill) stay English in both READMEs.
- `modules/<lib>/README.md` (see the others), the document `source` URLs in `upstreams/<lib>/upstream.toml`.
- The collection's key in manifests is unquoted (`mcpplibs.mwrap = { … }`); quote one key only when
  the same table also names a `mcpplibs.mwrap.<lib>` package.
- One library per pull request. CI selects only that library (tools/select_modules.py); wait for
  the `CI` check before calling it done.
