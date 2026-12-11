# libc

[C standard library](https://www.iso.org/standard/74528.html) ISO C17, built in: the C standard library of ISO C17, from the target.
The implementation is the target's C library; these units make it modules, the names unchanged.
Upstream record: [upstreams/libc](../../upstreams/libc/upstream.toml).

| Feature | What it adds |
|---|---|
| `libc` | the modules below |

Modules:

- [`import mcpplibs.mwrap.libc;`](src/libc.cppm)
- [`import mcpplibs.mwrap.libc.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/libc/macros.hpp>`](../../include/mwrap/libc/macros.hpp) (include before the imports).

Templates: [`libc`](../../templates/libc) (`mcpp new app --template mcpplibs.mwrap@<version>:libc`).

Tests: [tests/](tests) (`python3 tools/test_module.py libc`).

Migrated from [mcpplibs/libc-m](https://github.com/mcpplibs/libc-m) at `mwrap-17.0.0.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
