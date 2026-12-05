# zlib

[zlib](https://github.com/madler/zlib) 1.3.2, built in: deflate compression and gzip/zlib streams.
The implementation is `compat.zlib@1.3.2`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/zlib](../../upstreams/zlib/upstream.toml).

| Feature | What it adds |
|---|---|
| `zlib` | the modules below |

Modules:

- [`import mcpplibs.mwrap.zlib;`](src/zlib.cppm)
- [`import mcpplibs.mwrap.zlib.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/zlib/macros.hpp>`](../../include/mwrap/zlib/macros.hpp) (include before the imports).

Templates: [`zlib`](../../templates/zlib) (`mcpp new app --template mcpplibs.mwrap@<version>:zlib`).

Tests: [tests/](tests) (`python3 tools/test_module.py zlib`).

Migrated from [mcpplibs/zlib-m](https://github.com/mcpplibs/zlib-m) at `mwrap-1.3.2.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
