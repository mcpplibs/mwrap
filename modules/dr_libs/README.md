# dr_libs

[dr_libs](https://github.com/mackron/dr_libs) 2026.03.03, built in: single-file decoders for WAV, FLAC and MP3.
The implementation is `compat.dr_libs@2026.03.03`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/dr_libs](../../upstreams/dr_libs/upstream.toml).

| Feature | What it adds |
|---|---|
| `dr_libs` | the modules below |

Modules:

- [`import mcpplibs.mwrap.dr_libs;`](src/dr_libs.cppm)
- [`import mcpplibs.mwrap.dr_libs.flac;`](src/flac.cppm)
- [`import mcpplibs.mwrap.dr_libs.macros;`](src/macros.cppm)
- [`import mcpplibs.mwrap.dr_libs.mp3;`](src/mp3.cppm)
- [`import mcpplibs.mwrap.dr_libs.wav;`](src/wav.cppm)

The macros that have to stay macros: [`<mwrap/dr_libs/macros.hpp>`](../../include/mwrap/dr_libs/macros.hpp) (include before the imports).

Templates: [`dr_libs`](../../templates/dr_libs) (`mcpp new app --template mcpplibs.mwrap@<version>:dr_libs`).

Tests: [tests/](tests) (`python3 tools/test_module.py dr_libs`).

Migrated from [mcpplibs/dr_libs-m](https://github.com/mcpplibs/dr_libs-m) at `mwrap-2026.03.03.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
