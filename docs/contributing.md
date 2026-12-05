# Contributing: adding a library

[简体中文](zh/contributing.md)

Check the library against [what is admitted](collection.md#what-is-admitted) first. Then pick its
kind: **builtin** when `compat.<lib>` exists in mcpp-index and the wrapper is only module units and
macro mappings; **official** when `mcpplibs/<lib>-m` publishes `mcpplibs.mwrap.<lib>`;
**third-party** when the wrapper is `<owner>.mwrap.<lib>` in its author's repository.

The tools need Python 3.13 and mcpp, both pinned in `.xlings.json` (`xlings install` in the
repository installs them; CI does the same), and a C preprocessor (`$CC`, or `cc`).

## A built-in library

1. Start it. The archive and its SHA-256 are those of the `compat.<lib>` descriptor in mcpp-index;
   paths are inside the archive.

   ```sh
   python3 tools/new_lib.py builtin yyjson --title yyjson --category rpc \
     --compat-version 0.13.0 --license MIT \
     --source https://github.com/ibireme/yyjson/archive/refs/tags/0.13.0.tar.gz \
     --sha256 34e0f62a2bc11ab20d601e8ca1cc2b2079503aa45119a19133d89d19b94a0fae \
     --header yyjson-0.13.0/src/yyjson.h --prefix yyjson --prefix YYJSON \
     --document yyjson-0.13.0/LICENSE --document yyjson-0.13.0/README.md --maintainer <you>
   ```

   It writes `upstreams/<lib>/` (fill in each document's `source` URL), `modules/<lib>/surface.toml`,
   a test project, the feature with its `compat.<lib>` dependency, the catalog entry (the
   documents are deployed by the root manifest's glob `upstreams/*/**`), and drafts of `src/<lib>.cppm` and `src/macros.cppm`.
2. Review the drafts. `python3 tools/surface.py check <lib>` lists what is left:
   - an object-like macro that is not a constant expression becomes `inline const` of its type;
   - a function-like macro that computes becomes a function in the macros namespace that evaluates
     each argument once (`cJSON_SetNumberValue`);
   - a macro that must stay one (a loop, token pasting, stringification, conditional compilation)
     goes to `include/mwrap/<lib>/macros.hpp`, upstream's definition unchanged;
   - a declaration helper (`LZ4LIB_API`), a build switch or an internal name goes under `[skip]` in
     `surface.toml`, with the reason.
3. Write the tests in `modules/<lib>/tests/tests/`: a real contract of the library through the
   module (a round trip, a parse, a query), the macro constants with `static_assert`, the macro
   header when there is one. Run them with GCC and Clang:

   ```sh
   python3 tools/test_module.py <lib>
   python3 tools/test_module.py <lib> -- --toolchain llvm@23.1.3
   ```

4. Write `modules/<lib>/README.md` (feature, modules, macros, one example).
5. `python3 tools/check_repo.py` and `python3 tools/gen_readme.py`, then open the pull request.
   CI runs the records, the export audit and this library's tests on Linux (GCC, Clang), macOS
   and Windows, and nothing else.

## An official library

The catalog lists every official wrapper; making one a feature is one command:

```sh
python3 tools/new_lib.py official xz
```

It writes the test project and the feature, which depends on the package at the version the
catalog lists; a version that is not numeric (llama.cpp's `b10069.2`) is pinned by the release
tag instead, since mcpp `--strict` refuses a version string that is not a range. Replace the placeholder test with a short use of the library that shows the
feature brings it (`modules/zlib/tests`), and run it. A wrapper not in the catalog yet takes
`--title`, `--category`, `--version` and `--upstream` too.

## A third-party library

The wrapper must already have a release tag `mwrap-<version>` and pass its own CI.

```sh
python3 tools/new_lib.py third-party sqlite3 --title SQLite --category database \
  --package sunrisepeak.mwrap.sqlite3 --version 3.45.3 --upstream 3.45.3 \
  --repo Sunrisepeak/sqlite3-m \
  --source https://sqlite.org/2024/sqlite-amalgamation-3450300.zip \
  --sha256 ea170e73e447703e8359308ca2e4366a3ae0c4304a8665896f068c736781c651 \
  --header sqlite-amalgamation-3450300/sqlite3.h --prefix sqlite3 --prefix SQLITE_ --maintainer <you>
```

It writes `surface.toml` and `layer.toml`, the feature with a `git` dependency on the release tag,
the catalog entry (`--candidate` marks it a candidate, to be tested before the decision), and renders the naming layer (`tools/layer.py`): a
module `mcpplibs.mwrap.<lib>` that imports the third-party module and exports every name the
headers declare, and `mcpplibs.mwrap.<lib>.macros` with the third party's macro constants. Keep the
third party's `[skip]` list in `surface.toml`, write the tests (`modules/sqlite3/tests`), and check
that the audit passes. Merging the reviewed pull request admits it; a candidate is admitted by
removing its `status`.

Moving the pin: change the tag in `mcpp.toml` and the `version` in the catalog, re-render with
`python3 tools/layer.py <lib>`; the difference of `src/` is what the review reads.

## Rules that CI holds you to

- `tools/check_repo.py`: the directory, the feature, the catalog entry and the upstream record
  agree; an official pin is the catalog's version; a third-party pin is the tag of the catalog's
  version; every upstream document is deployed.
- `tools/surface.py check --all`: every public name of every library's headers is exported, mapped,
  kept as a macro or skipped with a reason; nothing is exported that the headers do not declare.
- `tools/layer.py --check`: a naming layer is what its records render.
- `tools/gen_readme.py --check`: the README tables are what the catalog says.
- `tools/test_module.py <lib>` on four legs; `tools/test_template.py` for the templates.
