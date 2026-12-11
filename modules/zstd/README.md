# zstd

[Zstandard](https://github.com/facebook/zstd) 1.5.7, built in: fast compression with high ratios.
The implementation is `compat.zstd@1.5.7`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/zstd](../../upstreams/zstd/upstream.toml).

| Feature | What it adds |
|---|---|
| `zstd` | the modules below |

Modules:

- [`import mcpplibs.mwrap.zstd;`](src/zstd.cppm)
- [`import mcpplibs.mwrap.zstd.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/zstd/macros.hpp>`](../../include/mwrap/zstd/macros.hpp) (include before the imports).

Templates: [`zstd`](../../templates/zstd) (`mcpp new app --template mcpplibs.mwrap@<version>:zstd`).

Tests: [tests/](tests) (`python3 tools/test_module.py zstd`).

Migrated from [mcpplibs/zstd-m](https://github.com/mcpplibs/zstd-m) at `mwrap-1.5.7.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
