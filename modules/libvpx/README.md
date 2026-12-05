# libvpx

[libvpx](https://github.com/webmproject/libvpx) 1.17.0, built in: vP8 and VP9 video coding.
The implementation is `compat.libvpx@1.17.0`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/libvpx](../../upstreams/libvpx/upstream.toml).

| Feature | What it adds |
|---|---|
| `libvpx` | the modules below |

Modules:

- [`import mcpplibs.mwrap.libvpx;`](src/libvpx.cppm)
- [`import mcpplibs.mwrap.libvpx.macros;`](src/macros.cppm)
- [`import mcpplibs.mwrap.libvpx.webm;`](src/webm.cppm)

The macros that have to stay macros: [`<mwrap/libvpx/macros.hpp>`](../../include/mwrap/libvpx/macros.hpp) (include before the imports).

Templates: [`libvpx`](../../templates/libvpx) (`mcpp new app --template mcpplibs.mwrap@<version>:libvpx`).

Tests: [tests/](tests) (`python3 tools/test_module.py libvpx`).

Migrated from [mcpplibs/libvpx-m](https://github.com/mcpplibs/libvpx-m) at `mwrap-1.17.0.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
