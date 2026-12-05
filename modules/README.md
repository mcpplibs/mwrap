# modules

One directory per library the collection wraps itself. The directory name is the library's
short name, a module name segment (`[a-z][a-z0-9_]*`), and also its feature in the root
`mcpp.toml` and its entry in `catalog.toml`.

```text
modules/<lib>/
  src/<lib>.cppm                    root module, mcpplibs.mwrap.<lib>
  src/macros.cppm                   macros that map to constants and functions
  include/mwrap/<lib>/macros.hpp    macros that have to stay macros
  tests/mcpp.toml                   the library's test project
  tests/tests/*.cpp
  templates/<name>/                 a runnable template
  README.md
```

The root manifest adds the library's units behind its feature, and its implementation as a
feature dependency:

```toml
[features]
<lib> = { sources = ["modules/<lib>/src/*.cppm"] }

[feature-deps.<lib>]
compat.<lib> = "<upstream version>"
```

The test project depends on this package by path, with that feature. The key is quoted so
that a `mcpplibs.mwrap.<other>` package can stand beside it in the same table (mcpp
docs/05-dependencies.md: a package and a package of its namespace):

```toml
[dependencies]
# Quoted: mcpplibs.mwrap is also the namespace of the mcpplibs.mwrap.<lib> packages.
"mcpplibs.mwrap" = { path = "../../..", features = ["<lib>"] }
```

Upstream version, source hash and license are recorded in [`upstreams/<lib>/`](../upstreams/README.md),
not here. `python3 tools/test_module.py <lib>` runs a library's tests as CI does;
`python3 tools/check_repo.py` checks that the directory, the feature, the catalog entry and the
upstream record agree.
