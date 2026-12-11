# xz

[XZ Utils (liblzma)](https://github.com/tukaani-project/xz) 5.8.3, built in: lZMA2 compression (.xz, .lzma).
The implementation is `compat.xz@5.8.3`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/xz](../../upstreams/xz/upstream.toml).

| Feature | What it adds |
|---|---|
| `xz` | the modules below |

Modules:

- [`import mcpplibs.mwrap.xz;`](src/xz.cppm)
- [`import mcpplibs.mwrap.xz.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/xz/macros.hpp>`](../../include/mwrap/xz/macros.hpp) (include before the imports).

Templates: [`xz`](../../templates/xz) (`mcpp new app --template mcpplibs.mwrap@<version>:xz`).

Tests: [tests/](tests) (`python3 tools/test_module.py xz`).

Migrated from [mcpplibs/xz-m](https://github.com/mcpplibs/xz-m) at `mwrap-5.8.3.2`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
