# miniaudio

[miniaudio](https://github.com/mackron/miniaudio) 0.11.25, built in: audio playback, capture and decoding in one library.
The implementation is `compat.miniaudio@0.11.25`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/miniaudio](../../upstreams/miniaudio/upstream.toml).

| Feature | What it adds |
|---|---|
| `miniaudio` | the modules below |

Modules:

- [`import mcpplibs.mwrap.miniaudio;`](src/miniaudio.cppm)
- [`import mcpplibs.mwrap.miniaudio.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/miniaudio/macros.hpp>`](../../include/mwrap/miniaudio/macros.hpp) (include before the imports).

Templates: [`miniaudio`](../../templates/miniaudio) (`mcpp new app --template mcpplibs.mwrap@<version>:miniaudio`).

Tests: [tests/](tests) (`python3 tools/test_module.py miniaudio`).

Migrated from [mcpplibs/miniaudio-m](https://github.com/mcpplibs/miniaudio-m) at `mwrap-0.11.25.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
