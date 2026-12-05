# pocketpy

[PocketPy](https://github.com/pocketpy/pocketpy) 2.2.0, built in: a lightweight embeddable Python interpreter.
The implementation is `compat.pocketpy@2.2.0`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/pocketpy](../../upstreams/pocketpy/upstream.toml).

| Feature | What it adds |
|---|---|
| `pocketpy` | the modules below |

Modules:

- [`import mcpplibs.mwrap.pocketpy;`](src/pocketpy.cppm)
- [`import mcpplibs.mwrap.pocketpy.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/pocketpy/macros.hpp>`](../../include/mwrap/pocketpy/macros.hpp) (include before the imports).

Templates: [`pocketpy`](../../templates/pocketpy) (`mcpp new app --template mcpplibs.mwrap@<version>:pocketpy`).

Tests: [tests/](tests) (`python3 tools/test_module.py pocketpy`).

Migrated from [mcpplibs/pocketpy-m](https://github.com/mcpplibs/pocketpy-m) at `mwrap-2.2.0.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
