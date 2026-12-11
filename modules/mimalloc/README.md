# mimalloc

[mimalloc](https://github.com/microsoft/mimalloc) 3.6.1, built in: a compact, fast general-purpose allocator.
The implementation is `compat.mimalloc@3.6.1`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/mimalloc](../../upstreams/mimalloc/upstream.toml).

| Feature | What it adds |
|---|---|
| `mimalloc` | the modules below |

Modules:

- [`import mcpplibs.mwrap.mimalloc;`](src/mimalloc.cppm)
- [`import mcpplibs.mwrap.mimalloc.macros;`](src/macros.cppm)
- [`import mcpplibs.mwrap.mimalloc.profile;`](src/profile.cppm)
- [`import mcpplibs.mwrap.mimalloc.stats;`](src/stats.cppm)

The macros that have to stay macros: [`<mwrap/mimalloc/macros.hpp>`](../../include/mwrap/mimalloc/macros.hpp) (include before the imports).

Templates: [`mimalloc`](../../templates/mimalloc) (`mcpp new app --template mcpplibs.mwrap@<version>:mimalloc`).

Tests: [tests/](tests) (`python3 tools/test_module.py mimalloc`).

Migrated from [mcpplibs/mimalloc-m](https://github.com/mcpplibs/mimalloc-m) at `mwrap-3.6.1.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
