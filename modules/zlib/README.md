# zlib

[zlib](https://github.com/madler/zlib) 1.4, built in: deflate compression and gzip/zlib streams.
The implementation is `compat.zlib@1.4`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/zlib](../../upstreams/zlib/upstream.toml).

| Feature | What it adds |
|---|---|
| `zlib` | the modules below |

Modules:

- [`import mcpplibs.mwrap.zlib;`](src/zlib.cppm)
- [`import mcpplibs.mwrap.zlib.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/zlib/macros.hpp>`](../../include/mwrap/zlib/macros.hpp) (include before the imports).

Templates: [`zlib`](../../templates/zlib) (`mcpp new app --template mcpplibs.mwrap@<version>:zlib`).

Tests: [tests/](tests) (`python3 tools/test_module.py zlib`).

## From 1.3.2 to 1.4

1.4 fixes memory-safety defects (CVE-2026-85091 in `gzwrite()` among them) and has no new API. One change of upstream's
shows in the module: on native Windows `z_off_t`, the offset type of `gzseek()`, `gztell()` and `gzoffset()`, is now
`long` (32 bits) where it was `long long`. For gzip files past 2 GB there, define `_FILE_OFFSET_BITS=64` as on Linux, or
use the `64` forms with `_LARGEFILE64_SOURCE`. Linux, macOS and `wasm32-emscripten` keep a 64-bit `z_off_t`.

Migrated from [mcpplibs/zlib-m](https://github.com/mcpplibs/zlib-m) at `mwrap-1.3.2.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
