# opus

[Opus](https://github.com/xiph/opus) 1.6.1, built in: the Opus speech and audio codec.
The implementation is `compat.opus@1.6.1`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/opus](../../upstreams/opus/upstream.toml).

| Feature | What it adds |
|---|---|
| `opus` | the modules below |

Modules:

- [`import mcpplibs.mwrap.opus;`](src/opus.cppm)
- [`import mcpplibs.mwrap.opus.file;`](src/file.cppm)
- [`import mcpplibs.mwrap.opus.macros;`](src/macros.cppm)
- [`import mcpplibs.mwrap.opus.ogg;`](src/ogg.cppm)

The macros that have to stay macros: [`<mwrap/opus/macros.hpp>`](../../include/mwrap/opus/macros.hpp) (include before the imports).

Templates: [`opus`](../../templates/opus) (`mcpp new app --template mcpplibs.mwrap@<version>:opus`).

Tests: [tests/](tests) (`python3 tools/test_module.py opus`).

Migrated from [mcpplibs/opus-m](https://github.com/mcpplibs/opus-m) at `mwrap-1.6.1.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
