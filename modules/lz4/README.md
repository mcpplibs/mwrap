# lz4

[LZ4](https://github.com/lz4/lz4) 1.10.0, built in: `compat.lz4` builds the library (`lib/`,
BSD-2-Clause) and these units make it a module. Upstream record: [upstreams/lz4](../../upstreams/lz4/upstream.toml).

| Feature | Modules |
|---|---|
| `lz4` | `import mcpplibs.mwrap.lz4;`: the block format (`lz4.h`), high compression (`lz4hc.h`) and the frame format (`lz4frame.h`), re-exporting `mcpplibs.mwrap.lz4.macros` |

The macros are in `mcpplibs::mwrap::lz4::macros`: the version, sizes and levels as constants,
`LZ4F_INIT_FRAMEINFO` and `LZ4F_INIT_PREFERENCES` as constants of their struct types, and
`LZ4_COMPRESSBOUND` and `LZ4_DECODER_RING_BUFFER_SIZE` as `constexpr` functions. No macro
has to stay one. The experimental and static-linking-only declarations (`LZ4_STATIC_LINKING_ONLY`,
`lz4file.h`) are not part of the module.

```cpp
import mcpplibs.mwrap.lz4;
namespace macros = mcpplibs::mwrap::lz4::macros;

char packed[macros::LZ4_COMPRESSBOUND(4096)];
int size = LZ4_compress_HC(input, packed, 4096, sizeof packed, macros::LZ4HC_CLEVEL_MAX);
```

Tests: [tests/](tests) (`python3 tools/test_module.py lz4`). Export audit: [surface.toml](surface.toml).
