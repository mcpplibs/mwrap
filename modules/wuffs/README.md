# wuffs

[Wuffs](https://github.com/google/wuffs) 0.3.6, built in: memory-safe decoders for images and compressed data.
The implementation is `compat.wuffs@0.3.6`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/wuffs](../../upstreams/wuffs/upstream.toml).

| Feature | What it adds |
|---|---|
| `wuffs` | the modules below |

Modules:

- [`import mcpplibs.mwrap.wuffs;`](src/wuffs.cppm)
- [`import mcpplibs.mwrap.wuffs.adler32;`](src/adler32.cppm)
- [`import mcpplibs.mwrap.wuffs.aux;`](src/wuffs_aux.cppm)
- [`import mcpplibs.mwrap.wuffs.base;`](src/base.cppm)
- [`import mcpplibs.mwrap.wuffs.bmp;`](src/bmp.cppm)
- [`import mcpplibs.mwrap.wuffs.bzip2;`](src/bzip2.cppm)
- [`import mcpplibs.mwrap.wuffs.cbor;`](src/cbor.cppm)
- [`import mcpplibs.mwrap.wuffs.crc32;`](src/crc32.cppm)
- [`import mcpplibs.mwrap.wuffs.deflate;`](src/deflate.cppm)
- [`import mcpplibs.mwrap.wuffs.gif;`](src/gif.cppm)
- [`import mcpplibs.mwrap.wuffs.gzip;`](src/gzip.cppm)
- [`import mcpplibs.mwrap.wuffs.json;`](src/json.cppm)
- [`import mcpplibs.mwrap.wuffs.lzw;`](src/lzw.cppm)
- [`import mcpplibs.mwrap.wuffs.macros;`](src/macros.cppm)
- [`import mcpplibs.mwrap.wuffs.nie;`](src/nie.cppm)
- [`import mcpplibs.mwrap.wuffs.png;`](src/png.cppm)
- [`import mcpplibs.mwrap.wuffs.tga;`](src/tga.cppm)
- [`import mcpplibs.mwrap.wuffs.wbmp;`](src/wbmp.cppm)
- [`import mcpplibs.mwrap.wuffs.zlib;`](src/zlib.cppm)

The macros that have to stay macros: [`<mwrap/wuffs/macros.hpp>`](../../include/mwrap/wuffs/macros.hpp) (include before the imports).

Templates: [`wuffs`](../../templates/wuffs) (`mcpp new app --template mcpplibs.mwrap@<version>:wuffs`).

Tests: [tests/](tests) (`python3 tools/test_module.py wuffs`).

Migrated from [mcpplibs/wuffs-m](https://github.com/mcpplibs/wuffs-m) at `mwrap-0.3.6`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
