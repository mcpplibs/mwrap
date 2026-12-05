# libpng

[libpng](https://github.com/pnggroup/libpng) 1.6.43, built in: reading and writing PNG images.
The implementation is `compat.libpng@1.6.43`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/libpng](../../upstreams/libpng/upstream.toml).

| Feature | What it adds |
|---|---|
| `libpng` | the modules below |

Modules:

- [`import mcpplibs.mwrap.libpng;`](src/libpng.cppm)
- [`import mcpplibs.mwrap.libpng.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/libpng/macros.hpp>`](../../include/mwrap/libpng/macros.hpp) (include before the imports).

Templates: [`libpng`](../../templates/libpng) (`mcpp new app --template mcpplibs.mwrap@<version>:libpng`).

Tests: [tests/](tests) (`python3 tools/test_module.py libpng`).

Migrated from [mcpplibs/libpng-m](https://github.com/mcpplibs/libpng-m) at `mwrap-1.6.43.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
