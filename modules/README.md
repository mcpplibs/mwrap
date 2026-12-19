# modules

One directory per library that is a feature of the collection. The directory name is the
library's short name, a module name segment (`[a-z][a-z0-9_]*`), and also its feature in the root
`mcpp.toml` and its entry in `catalog.toml`. What the directory holds depends on where the
library comes from (the entry's `kind`):

| Kind | `modules/<lib>/` | Root manifest |
|---|---|---|
| builtin | `src/<lib>.cppm` and the other units, `tests/`, `README.md`, `surface.toml` (the export audit; a migrated library gets one); the upstream record in [`upstreams/<lib>/`](../upstreams/README.md), the macros that stay macros in `include/mwrap/<lib>/`, the templates in `templates/<lib>[-<name>]/` | `<lib> = { sources = ["modules/<lib>/src/*.cppm", ...] }`, `[feature-deps.<lib>] compat.<lib> = "<version>"`; the documents are deployed by the glob `upstreams/*/**` |
| standalone | `README.md` (what it is, the package, the repository, its sub-features, anything a user of the feature must know); `tests/` only when the collection builds a program with the feature (slint, llamacpp) | `<lib> = []`, `[feature-deps.<lib>] mcpplibs.mwrap.<lib> = "<version>"` (or the `mwrap-<version>` tag by `git`; `reexport = true` when the package hands a build rule to a consumer), the release the collection locks; a mirrored feature of the package, `<lib>-<name> = { implies = ["<lib>"], forward = ["mcpplibs.mwrap.<lib>/<name>"] }` |

A standalone library is a complex wrapper of its own repository under the organization,
`mcpplibs/<lib>-m`, kept there: the directory holds no source, and the feature only forwards the package; [which of the
package's own features are mirrored](../docs/collection.md#a-standalone-librarys-own-features) is one rule for all. Everything
else is built in. A developer's own `<owner>/<lib>-m` has no directory: the catalog lists it.

A sub-feature of a library is `<lib>-<name>` and takes its units from a subdirectory of
`src/` (for example `cjson-utils`, `modules/cjson/src/utils/`); it implies `<lib>`, and its units see
`MCPP_FEATURE_<LIB>_<NAME>`. A test project of another feature combination is nested,
`tests/<name>/mcpp.toml` (`modules/libwebp/tests/anim`), and runs with the library.

The macro headers live under `include/mwrap/<lib>/`, at the repository root, and not here: a
feature cannot add an include directory, so `[build] include_dirs = ["include"]` serves them all.

The test project depends on this package by path, with the library's feature, as a consumer of
the collection writes it:

```toml
[dependencies]
# Unquoted. Quote it only when the same table also names a mcpplibs.mwrap.<other> package.
mcpplibs.mwrap = { path = "../../..", features = ["<lib>"] }
```

Commands (all of them are what CI runs):

| Command | What it does |
|---|---|
| `python3 tools/new_lib.py <kind> <lib> …` | starts a library: directory, feature, catalog entry, records, drafts |
| `python3 tools/migrate_repo.py <lib> --clone … --index …` | brings in a wrapper that has a repository of its own |
| `python3 tools/surface.py check <lib>` | every public name of the upstream headers is exported, mapped or skipped with a reason |
| `python3 tools/test_module.py <lib>` | the library's tests, nested test projects and templates; for a standalone library without a test project, a program with the feature on is resolved |
| `python3 tools/check_repo.py` | the directory, the feature, the catalog entry and the upstream record agree |

The whole procedure is in [docs/contributing.md](../docs/contributing.md).
