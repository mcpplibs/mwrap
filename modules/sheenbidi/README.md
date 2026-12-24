# sheenbidi

[SheenBidi](https://github.com/Tehreer/SheenBidi) 3.0.0, built in: a fast Unicode bidirectional algorithm.
The implementation is `compat.sheenbidi@3.0.0`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/sheenbidi](../../upstreams/sheenbidi/upstream.toml).

| Feature | What it adds |
|---|---|
| `sheenbidi` | the modules below |

Modules:

- [`import mcpplibs.mwrap.sheenbidi;`](src/sheenbidi.cppm)
- [`import mcpplibs.mwrap.sheenbidi.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/sheenbidi/macros.hpp>`](../../include/mwrap/sheenbidi/macros.hpp) (include before the imports).

Templates: [`sheenbidi`](../../templates/sheenbidi) (`mcpp new app --template mcpplibs.mwrap@<version>:sheenbidi`).

In SheenBidi 3.0.0, releasing a mirror locator that never loaded a line crashes: load a line before the release
([register](https://github.com/mcpplibs/mwrap/issues/150)).

Tests: [tests/](tests) (`python3 tools/test_module.py sheenbidi`).

Migrated from [mcpplibs/sheenbidi-m](https://github.com/mcpplibs/sheenbidi-m) at `mwrap-3.0.0.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
