# xxhash

[xxHash](https://github.com/Cyan4973/xxHash) 0.8.3, built in: extremely fast non-cryptographic hashing.
The implementation is `compat.xxhash@0.8.3`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/xxhash](../../upstreams/xxhash/upstream.toml).

| Feature | What it adds |
|---|---|
| `xxhash` | the modules below |

Modules:

- [`import mcpplibs.mwrap.xxhash;`](src/xxhash.cppm)
- [`import mcpplibs.mwrap.xxhash.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/xxhash/macros.hpp>`](../../include/mwrap/xxhash/macros.hpp) (include before the imports).

Templates: [`xxhash`](../../templates/xxhash) (`mcpp new app --template mcpplibs.mwrap@<version>:xxhash`).

Tests: [tests/](tests) (`python3 tools/test_module.py xxhash`).

Migrated from [mcpplibs/xxhash-m](https://github.com/mcpplibs/xxhash-m) at `mwrap-0.8.3.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
