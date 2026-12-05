# fribidi

[GNU FriBidi](https://github.com/fribidi/fribidi) 1.0.16, built in: the Unicode bidirectional algorithm.
The implementation is `compat.fribidi@1.0.16`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/fribidi](../../upstreams/fribidi/upstream.toml).

| Feature | What it adds |
|---|---|
| `fribidi` | the modules below |

Modules:

- [`import mcpplibs.mwrap.fribidi;`](src/fribidi.cppm)
- [`import mcpplibs.mwrap.fribidi.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/fribidi/macros.hpp>`](../../include/mwrap/fribidi/macros.hpp) (include before the imports).

Templates: [`fribidi`](../../templates/fribidi) (`mcpp new app --template mcpplibs.mwrap@<version>:fribidi`).

Tests: [tests/](tests) (`python3 tools/test_module.py fribidi`).

Migrated from [mcpplibs/fribidi-m](https://github.com/mcpplibs/fribidi-m) at `mwrap-1.0.16.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
