# libwebp

[libwebp](https://github.com/webmproject/libwebp) 1.5.0, built in: encoding and decoding WebP images.
The implementation is `compat.libwebp@1.5.0`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/libwebp](../../upstreams/libwebp/upstream.toml).

| Feature | What it adds |
|---|---|
| `libwebp` | the modules below |
| `libwebp-demux` | `modules/libwebp/src/demux/*.cppm`, `modules/libwebp/src/demux/*.cpp` |
| `libwebp-mux` | `modules/libwebp/src/mux/*.cppm`, `modules/libwebp/src/mux/*.cpp` |

Modules:

- [`import mcpplibs.mwrap.libwebp;`](src/libwebp.cppm)
- [`import mcpplibs.mwrap.libwebp.demux;`](src/demux/demux.cppm)
- [`import mcpplibs.mwrap.libwebp.macros;`](src/macros.cppm)
- [`import mcpplibs.mwrap.libwebp.mux;`](src/mux/mux.cppm)
- [`import mcpplibs.mwrap.libwebp.sharpyuv;`](src/sharpyuv.cppm)

Templates: [`libwebp`](../../templates/libwebp), [`libwebp-image`](../../templates/libwebp-image) (`mcpp new app --template mcpplibs.mwrap@<version>:libwebp`).

Tests: [tests/](tests) (`python3 tools/test_module.py libwebp`).

Migrated from [mcpplibs/libwebp-m](https://github.com/mcpplibs/libwebp-m) at `mwrap-1.5.0.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
