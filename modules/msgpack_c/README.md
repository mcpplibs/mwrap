# msgpack_c

[msgpack-c](https://github.com/msgpack/msgpack-c) 7.0.2, built in: `compat.msgpack-c` builds the
library (BSL-1.0) and these units make it a module. Upstream record:
[upstreams/msgpack_c](../../upstreams/msgpack_c/upstream.toml).

| Feature | Modules |
|---|---|
| `msgpack_c` | `import mcpplibs.mwrap.msgpack_c;`: `<msgpack.h>` and `<msgpack/fbuffer.h>`, re-exporting `mcpplibs.mwrap.msgpack_c.macros` |

`msgpack-c` encodes and decodes MessagePack binary streams (`msgpack_packer`, `msgpack_sbuffer`,
`msgpack_vrefbuffer`, `msgpack_fbuffer_write`, `msgpack_unpacker`, `msgpack_zone`). `<msgpack/zbuffer.h>`
(which requires zlib) is not part of `<msgpack.h>` and is not included here. The headers' `static inline`
functions (internal linkage in C++, such as `msgpack_pack_*` and `msgpack_sbuffer_*`) live in
`mcpplibs::mwrap::msgpack_c`; constant macros (`MSGPACK_VERSION`, `MSGPACK_SBUFFER_INIT_SIZE`,
`MSGPACK_ZONE_CHUNK_SIZE`, etc.) live in `mcpplibs::mwrap::msgpack_c::macros`.

```cpp
import mcpplibs.mwrap.msgpack_c;

using namespace mcpplibs::mwrap::msgpack_c;

msgpack_sbuffer sbuf;
msgpack_sbuffer_init(&sbuf);
msgpack_packer pk;
msgpack_packer_init(&pk, &sbuf, msgpack_sbuffer_write);
msgpack_pack_str_with_body(&pk, "hello", 5);
msgpack_sbuffer_destroy(&sbuf);
```

Tests: [tests/](tests) (`python3 tools/test_module.py msgpack_c`). Export audit: [surface.toml](surface.toml).
