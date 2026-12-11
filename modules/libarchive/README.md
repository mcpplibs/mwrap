# libarchive

[libarchive](https://github.com/libarchive/libarchive) 3.8.7, built in: reading and writing tar, zip, 7z and other archives.
The implementation is `compat.libarchive@3.8.7`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/libarchive](../../upstreams/libarchive/upstream.toml).

| Feature | What it adds |
|---|---|
| `libarchive` | the modules below |

Modules:

- [`import mcpplibs.mwrap.libarchive;`](src/libarchive.cppm)
- [`import mcpplibs.mwrap.libarchive.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/libarchive/macros.hpp>`](../../include/mwrap/libarchive/macros.hpp) (include before the imports).

Templates: [`libarchive`](../../templates/libarchive) (`mcpp new app --template mcpplibs.mwrap@<version>:libarchive`).

Tests: [tests/](tests) (`python3 tools/test_module.py libarchive`).

Migrated from [mcpplibs/libarchive-m](https://github.com/mcpplibs/libarchive-m) at `mwrap-3.8.7.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
