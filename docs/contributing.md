# Contributing: adding a library

[简体中文](zh/contributing.md)

Start with an issue (the add-a-library form), and a repository of your own if you have none: `<owner>/<lib>-m`, package
`<owner>.mwrap.<lib>`, may go to mcpp-index as it is. The collection takes a library that is [known and fits](collection.md#how-a-library-joins)
(1000+ stars upstream, or your own `-m` repository at 100+ stars over a headers-only upstream; an upstream with modules goes to
mcpp-index). The pull request closes the issue, and its author reviews it by hand at least once, runs the tests locally and says
so in a comment, whoever or whatever wrote it. Then pick
the way in: **a new built-in library** when `compat.<lib>` exists in mcpp-index and the wrapper is
only module units and macro mappings; **an existing wrapper**, the organization's or a personal
one, brought in from its repository; **a standalone library** when the wrapper is complex and lives
in `mcpplibs/<lib>-m`.

## With an Agent

The procedure below, with the checks an agent has to make and the traps already met, is
[the add-a-library skill](../.agents/skills/mwrap-add-library/SKILL.md). Give an agent this:

```text
Read .agents/skills/mwrap-add-library/SKILL.md in https://github.com/mcpplibs/mwrap, then check
whether <library> is admitted to the collection. If it is, add it as a built-in library, test it with
GCC and Clang, and prepare the pull request; if not, say why and stop.
```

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

4. Write `modules/<lib>/README.md` (feature, modules, macros, one example) and a template,
   `templates/<lib>/` (its manifest asks for `features = ["<lib>"]`).
5. `python3 tools/gen_umbrella.py` (the umbrella module `mcpplibs.mwrap` re-exports each feature's module), then
   `python3 tools/check_repo.py` and `python3 tools/gen_readme.py` (it writes the README tables of both languages
   and the feature list of the agent sheet, `docs/skill.md`), then open the pull request.
   CI runs the records, the export audit and this library's tests on Linux (GCC, Clang), macOS
   and Windows, and nothing else.

## An existing wrapper

A wrapper that has a repository of its own and is not complex moves in at a release tag:

```sh
git clone --depth 1 --branch mwrap-1.3.2.1 https://github.com/mcpplibs/zlib-m.git /tmp/zlib-m
python3 tools/migrate_repo.py zlib --clone /tmp/zlib-m --index <mcpp-index checkout>
# a personal wrapper is renamed into the collection:
python3 tools/migrate_repo.py sqlite3 --clone /tmp/sqlite3-m --index <mcpp-index checkout> \
  --rename sunrisepeak.mwrap=mcpplibs.mwrap
```

It moves the units, the macro headers, the tests (with their data and nested test projects), the
templates (as `templates/<lib>[-<name>]`) and the upstream documents, writes the feature, its
sub-features `<lib>-<f>` and `[feature-deps.<lib>]`, and the upstream record from the compat
descriptors (`migrated-from = "<repo>@<tag>"`). Then add or update the catalog entry (`kind =
"builtin"`, `migrated-from`, `maintainers`), run `python3 tools/test_module.py <lib>`, and check
what the tool reports: a test that includes a file outside `tests/` (box2d's example scenes) needs
it beside the test. examples/ and conformance/ of the repository stay there. Once the pull request
is merged, the old repository is archived; its published packages are not touched.

## A standalone library

The catalog lists every standalone wrapper; making one a feature is one command:

```sh
python3 tools/new_lib.py standalone md4c
```

It writes the test project and the feature, which depends on the package at the version the
catalog lists; a version that is not numeric (llama.cpp's `b10069.2`) is pinned by the release
tag instead, since mcpp `--strict` refuses a version string that is not a range. Replace the
placeholder test with a short use of the library that shows the feature brings it
(`modules/slint/tests`), and run it. A new standalone wrapper is created as `mcpplibs/<lib>-m`
under the specification first, and takes `--title`, `--category`, `--version` and `--upstream`.

## Rules that CI holds you to

- `tools/check_repo.py`: the directory, the feature, the catalog entry and the upstream record
  agree; a standalone library is `mcpplibs/<...>-m` and is pinned at the catalog's version (or its
  `mwrap-<version>` tag); every upstream document is deployed; a template names its library.
- `tools/surface.py check --all`: every public name of the headers of every library that has a
  `surface.toml` is exported, mapped, kept as a macro or skipped with a reason; nothing is exported
  that the headers do not declare. A new built-in library has one; a migrated one gets one.
- `tools/gen_readme.py --check`: the README tables and the feature list of `docs/skill.md` are what the catalog and the manifest say.
- `tools/gen_umbrella.py --check` (inside `check_repo.py`): `src/mwrap.cppm` is what the features say; a new
  built-in library joins `tests/all-features`, which turns every library on at once (CI, four legs), or is left out
  there with its reason in `ALL_FEATURES_EXCLUDED`.
- `tools/check_repo.py` also holds the agent sheet: `[package] agent_skill_doc` names a file with its front matter, under 120
  lines, and the mcpp pinned in `.xlings.json` is one that knows the key (2026.12.6.1 and later).
- `tools/test_module.py <lib>` on four legs: the test project, the nested ones, the library's templates.
