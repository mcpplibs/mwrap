---
name: mwrap-add-library
description: Add a library to the mwrap collection (mcpplibs/mwrap) as a built-in, official or third-party feature, end to end - admission check, scaffold with tools/new_lib.py, export audit, macro mapping, tests on GCC and Clang, records, README, pull request. Use when asked to add, wrap, certify or promote a library in mwrap, or to move a library's pin.
---

# Add a library to the mwrap collection

The procedure for people is [docs/contributing.md](../../../docs/contributing.md); the rules are
[docs/collection.md](../../../docs/collection.md). This skill is the same procedure with the
checks an agent has to make and the traps already met.

## 1. Decide before writing anything

- Admission (docs/collection.md, "What is admitted"): an established infrastructure library, not a
  new one, not an application or framework, no C++ modules of its own. If it fails, stop and say
  so; a new library belongs in its own repository with native modules.
- Kind:
  - `compat.<lib>` exists in mcpp-index (`pkgs/c/compat.<lib>.lua`) and the wrapper needs only
    module units and macro mappings → **builtin**. Read the descriptor: version, archive URL,
    sha256, `include_dirs`, `defines`/features it gives consumers (e.g. `UTF8PROC_STATIC`).
    Check that it builds on Windows (a header that turns its API into `dllimport` or function
    pointers without a define, like bzlib.h, rules a library out until the descriptor handles it).
  - `pkgs/mwrap/<lib>.lua` with namespace `mcpplibs.mwrap` → **official**; the catalog already
    lists it.
  - `<owner>.mwrap.<lib>` → **third-party**; it needs a release tag `mwrap-<version>` and green CI.
    100 stars is a reference for the reviewers, not a gate; pass `--candidate` only when asked to
    test it before the decision.
- The name is the upstream's short name, a module segment `[a-z][a-z0-9_]*`, and is never reused.

## 2. Scaffold

`python3 tools/new_lib.py <kind> <lib> …` (options in its `--help` and in docs/contributing.md).
Run it from the repository root. With the xlings toolchain as `cc`, the preprocessor may lack a
sysroot; set `CC=/usr/bin/gcc` (or any system C compiler) for `new_lib.py`, `surface.py` and
`layer.py`.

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

## 4. Third-party: the naming layer

`tools/layer.py <lib>` renders `src/` from `surface.toml` and `layer.toml`; do not edit `src/`.
The layer includes the upstream header in its global module fragment as well as importing the
third-party module: GCC 16 cannot read back a module that re-exports an imported name that is both
a struct tag and a typedef (`typedef struct sqlite3 sqlite3;`). Keep that. Moving the pin: the tag
in `mcpp.toml`, `version` in the catalog, re-render, review the diff.

## 5. Tests

- `modules/<lib>/tests/tests/*.cpp`, one program each, returning the number of failures. Exercise a
  real contract (a round trip, a parse, a query), `static_assert` the macro constants, include the
  macro header before the imports when there is one.
- Official: a short use that proves the feature brings the package (`modules/zlib/tests`).
- Third-party: use only `mcpplibs.mwrap.<lib>` in one test; another may import both modules to show
  they name the same entities.
- `python3 tools/test_module.py <lib>` and `python3 tools/test_module.py <lib> -- --toolchain llvm@23.1.3`.
  CI adds macOS and Windows; report what ran where, and never claim a leg that did not run.

## 6. Records and pull request

- `python3 tools/check_repo.py`, `python3 tools/gen_readme.py`, `python3 tools/layer.py --check`,
  `python3 -m unittest discover -s tools/tests`.
- `modules/<lib>/README.md` (see the others), the document `source` URLs in `upstreams/<lib>/upstream.toml`.
- The collection's key in manifests is unquoted (`mcpplibs.mwrap = { … }`); quote one key only when
  the same table also names a `mcpplibs.mwrap.<lib>` package.
- One library per pull request. CI selects only that library (tools/select_modules.py); wait for
  the `CI` check before calling it done.
