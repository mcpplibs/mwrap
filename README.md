# mwrap

> C++ module wrappers for established C and C++ infrastructure libraries, one feature per library.

[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)
[![mcpp-community](https://img.shields.io/badge/mcpp--community-mwrap-blue)](https://github.com/mcpp-community)
[![CI](https://github.com/mcpplibs/mwrap/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/mcpplibs/mwrap/actions/workflows/ci.yml)

**English** · [简体中文](README.zh.md) · [Specification](spec/mwrap.md) · [Design](.agents/docs/2026-12-06-mwrap-design.md) · [mcpp](https://github.com/mcpp-community/mcpp) · [Index](https://github.com/mcpplibs/mcpp-index)

## Usage

Depend on the collection and turn on the libraries you use, one feature each:

```toml
[dependencies]
mcpplibs.mwrap = { version = "0.1.0", features = ["zlib", "lz4", "cjson"] }
```

```cpp
import mcpplibs.mwrap.zlib;
import mcpplibs.mwrap.lz4;
import mcpplibs.mwrap.cjson;
```

Each library has templates to start from (`templates/<lib>*`):

```sh
mcpp new app --template mcpplibs.mwrap@0.1.0:zlib
```

Most libraries are built into this repository. A complex one (opencv, ffmpeg, boost, …) is a
repository of its own, `mcpplibs/<lib>-m`; it is a feature all the same, and can also be used on
its own, at a version you choose, by depending on its package:

```toml
[dependencies]
mcpplibs.mwrap.opencv = "5.0.0.1"
```

The module is `mcpplibs.mwrap.<lib>` either way, and a wrapper keeps the upstream names: only the
`#include` becomes an `import`. A manifest that names both the collection and such a package writes
one of the two keys quoted, as TOML cannot hold a value and a table under the same name (otherwise
the keys stay unquoted):

```toml
[dependencies]
"mcpplibs.mwrap"      = { version = "0.1.0", features = ["zlib"] }
mcpplibs.mwrap.opencv = "5.0.0.1"
```

> The collection is not published yet. Until it is, depend on it by its repository,
> `mcpplibs.mwrap = { git = "https://github.com/mcpplibs/mwrap.git", features = [...] }`.
> The built-in libraries that had repositories of their own (zlib-m, lua-m, …) moved here; their
> published packages stay installable, but a program uses either such a package or the
> collection's feature for a library, not both.

## Libraries

<!-- libraries:begin (tools/gen_readme.py writes this block from catalog.toml) -->

52 libraries in 12 categories: 32 built in, 20 in repositories of their own (the complex ones); 34 are features of the collection so far. A module links to its code.

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| zlib | `zlib` | Deflate compression and gzip/zlib streams | [`import mcpplibs.mwrap.zlib;`](modules/zlib/src/zlib.cppm) | [1.3.2](https://github.com/madler/zlib) |
| Zstandard | `zstd` | Fast compression with high ratios | [`import mcpplibs.mwrap.zstd;`](modules/zstd/src/zstd.cppm) | [1.5.7](https://github.com/facebook/zstd) |
| LZ4 | `lz4` | Extremely fast compression, block and frame formats | [`import mcpplibs.mwrap.lz4;`](modules/lz4/src/lz4.cppm) | [1.10.0](https://github.com/lz4/lz4) |
| Lua | `lua` | The embeddable Lua language | [`import mcpplibs.mwrap.lua;`](modules/lua/src/lua.cppm) | [5.4.7](https://www.lua.org/) |
| cJSON | `cjson` | An ultralightweight JSON parser and printer | [`import mcpplibs.mwrap.cjson;`](modules/cjson/src/cjson.cppm) | [1.7.19](https://github.com/DaveGamble/cJSON) |
| SQLite | `sqlite3` | The embedded SQL database engine | [`import mcpplibs.mwrap.sqlite3;`](modules/sqlite3/src/sqlite3.cppm) | [3.45.3](https://sqlite.org/) |

<details>
<summary>Compression · 5</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| zlib | `zlib` | Deflate compression and gzip/zlib streams | [`import mcpplibs.mwrap.zlib;`](modules/zlib/src/zlib.cppm) | [1.3.2](https://github.com/madler/zlib) |
| Zstandard | `zstd` | Fast compression with high ratios | [`import mcpplibs.mwrap.zstd;`](modules/zstd/src/zstd.cppm) | [1.5.7](https://github.com/facebook/zstd) |
| XZ Utils (liblzma) | `xz` | LZMA2 compression (.xz, .lzma) | [`import mcpplibs.mwrap.xz;`](modules/xz/src/xz.cppm) | [5.8.3](https://github.com/tukaani-project/xz) |
| libarchive | `libarchive` | Reading and writing tar, zip, 7z and other archives | [`import mcpplibs.mwrap.libarchive;`](modules/libarchive/src/libarchive.cppm) | [3.8.7](https://github.com/libarchive/libarchive) |
| LZ4 | `lz4` | Extremely fast compression, block and frame formats | [`import mcpplibs.mwrap.lz4;`](modules/lz4/src/lz4.cppm) | [1.10.0](https://github.com/lz4/lz4) |

</details>

<details>
<summary>Cryptography and hashing · 3</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| OpenSSL |  | TLS and general-purpose cryptography | [`import mcpplibs.mwrap.openssl;`](https://github.com/mcpplibs/openssl-m/blob/mwrap-3.5.9/src/openssl.cppm) | [3.5.9](https://github.com/openssl/openssl) |
| Mbed TLS | `mbedtls` | Compact TLS and cryptography for embedded use | [`import mcpplibs.mwrap.mbedtls;`](modules/mbedtls/src/mbedtls.cppm) | [3.6.8](https://github.com/Mbed-TLS/mbedtls) |
| xxHash | `xxhash` | Extremely fast non-cryptographic hashing | [`import mcpplibs.mwrap.xxhash;`](modules/xxhash/src/xxhash.cppm) | [0.8.3](https://github.com/Cyan4973/xxHash) |

</details>

<details>
<summary>Text and fonts · 6</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| FreeType | `freetype` | Font loading and glyph rasterization | [`import mcpplibs.mwrap.freetype;`](modules/freetype/src/freetype.cppm) | [2.13.3](https://gitlab.freedesktop.org/freetype/freetype) |
| HarfBuzz | `harfbuzz` | Text shaping for every script | [`import mcpplibs.mwrap.harfbuzz;`](modules/harfbuzz/src/harfbuzz.cppm) | [14.3.0](https://github.com/harfbuzz/harfbuzz) |
| GNU FriBidi | `fribidi` | The Unicode bidirectional algorithm | [`import mcpplibs.mwrap.fribidi;`](modules/fribidi/src/fribidi.cppm) | [1.0.16](https://github.com/fribidi/fribidi) |
| SheenBidi | `sheenbidi` | A fast Unicode bidirectional algorithm | [`import mcpplibs.mwrap.sheenbidi;`](modules/sheenbidi/src/sheenbidi.cppm) | [3.0.0](https://github.com/Tehreer/SheenBidi) |
| MD4C |  | CommonMark and GFM Markdown parsing | [`import mcpplibs.mwrap.md4c;`](https://github.com/mcpplibs/md4c-m/blob/mwrap-0.5.3.1/src/md4c.cppm) | [0.5.3](https://github.com/mity/md4c) |
| utf8proc | `utf8proc` | Unicode normalization, case folding and graphemes for UTF-8 | [`import mcpplibs.mwrap.utf8proc;`](modules/utf8proc/src/utf8proc.cppm) | [2.10.0](https://github.com/JuliaStrings/utf8proc) |

</details>

<details>
<summary>Images · 6</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| libpng | `libpng` | Reading and writing PNG images | [`import mcpplibs.mwrap.libpng;`](modules/libpng/src/libpng.cppm) | [1.6.43](https://github.com/pnggroup/libpng) |
| libjpeg-turbo |  | SIMD-accelerated JPEG coding | [`import mcpplibs.mwrap.libjpeg_turbo;`](https://github.com/mcpplibs/libjpeg-turbo-m/blob/mwrap-3.2.1/src/libjpeg_turbo.cppm) | [3.2.1](https://github.com/libjpeg-turbo/libjpeg-turbo) |
| libwebp | `libwebp` | Encoding and decoding WebP images | [`import mcpplibs.mwrap.libwebp;`](modules/libwebp/src/libwebp.cppm) | [1.5.0](https://github.com/webmproject/libwebp) |
| Wuffs | `wuffs` | Memory-safe decoders for images and compressed data | [`import mcpplibs.mwrap.wuffs;`](modules/wuffs/src/wuffs.cppm) | [0.3.6](https://github.com/google/wuffs) |
| Basis Universal |  | Supercompressed GPU textures (KTX2, .basis) | [`import mcpplibs.mwrap.basis_universal;`](https://github.com/mcpplibs/basis-universal-m/blob/mwrap-2.50.1/src/basis_universal.cppm) | [2.50](https://github.com/BinomialLLC/basis_universal) |
| OpenCV |  | Computer vision and image processing | [`import mcpplibs.mwrap.opencv;`](https://github.com/mcpplibs/opencv-m/blob/mwrap-5.0.0.1/src/opencv.cppm) | [5.0.0](https://github.com/opencv/opencv) |

</details>

<details>
<summary>Audio and video · 5</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| FFmpeg |  | Decoding, encoding and muxing audio and video | [`import mcpplibs.mwrap.ffmpeg;`](https://github.com/mcpplibs/ffmpeg-m/blob/mwrap-8.1.2.1/src/ffmpeg.cppm) | [8.1.2](https://ffmpeg.org/) |
| libvpx | `libvpx` | VP8 and VP9 video coding | [`import mcpplibs.mwrap.libvpx;`](modules/libvpx/src/libvpx.cppm) | [1.17.0](https://github.com/webmproject/libvpx) |
| Opus | `opus` | The Opus speech and audio codec | [`import mcpplibs.mwrap.opus;`](modules/opus/src/opus.cppm) | [1.6.1](https://github.com/xiph/opus) |
| miniaudio | `miniaudio` | Audio playback, capture and decoding in one library | [`import mcpplibs.mwrap.miniaudio;`](modules/miniaudio/src/miniaudio.cppm) | [0.11.25](https://github.com/mackron/miniaudio) |
| dr_libs | `dr_libs` | Single-file decoders for WAV, FLAC and MP3 | [`import mcpplibs.mwrap.dr_libs;`](modules/dr_libs/src/dr_libs.cppm) | [2026.03.03](https://github.com/mackron/dr_libs) |

</details>

<details>
<summary>Scripting and language bindings · 4</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| Lua | `lua` | The embeddable Lua language | [`import mcpplibs.mwrap.lua;`](modules/lua/src/lua.cppm) | [5.4.7](https://www.lua.org/) |
| QuickJS-ng | `quickjs_ng` | A small embeddable JavaScript engine | [`import mcpplibs.mwrap.quickjs_ng;`](modules/quickjs_ng/src/quickjs_ng.cppm) | [0.17.0](https://github.com/quickjs-ng/quickjs) |
| PocketPy | `pocketpy` | A lightweight embeddable Python interpreter | [`import mcpplibs.mwrap.pocketpy;`](modules/pocketpy/src/pocketpy.cppm) | [2.2.0](https://github.com/pocketpy/pocketpy) |
| nanobind |  | Small, fast Python bindings for C++ | [`import mcpplibs.mwrap.nanobind;`](https://github.com/mcpplibs/nanobind-m/blob/mwrap-3.1.0/src/nanobind.cppm) | [3.1.0](https://github.com/wjakob/nanobind) |

</details>

<details>
<summary>Serialization and RPC · 3</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| Protocol Buffers |  | Protocol Buffers serialization | [`import mcpplibs.mwrap.protobuf;`](https://github.com/mcpplibs/protobuf-m/blob/mwrap-35.1/src/protobuf.cppm) | [35.1](https://github.com/protocolbuffers/protobuf) |
| gRPC |  | RPC over HTTP/2 with Protocol Buffers | [`import mcpplibs.mwrap.grpc;`](https://github.com/mcpplibs/grpc-m/blob/mwrap-1.83.0.1/src/grpc.cppm) | [1.83.0](https://github.com/grpc/grpc) |
| cJSON | `cjson` | An ultralightweight JSON parser and printer | [`import mcpplibs.mwrap.cjson;`](modules/cjson/src/cjson.cppm) | [1.7.19](https://github.com/DaveGamble/cJSON) |

</details>

<details>
<summary>Databases · 1</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| SQLite | `sqlite3` | The embedded SQL database engine | [`import mcpplibs.mwrap.sqlite3;`](modules/sqlite3/src/sqlite3.cppm) | [3.45.3](https://sqlite.org/) |

</details>

<details>
<summary>Base libraries and runtime · 5</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| C standard library | `libc` | The C standard library of ISO C17, from the target | [`import mcpplibs.mwrap.libc;`](modules/libc/src/libc.cppm) | [ISO C17](https://www.iso.org/standard/74528.html) |
| Abseil | `abseil` | Google's C++ common libraries | [`import mcpplibs.mwrap.abseil;`](modules/abseil/src/abseil.cppm) | [20250512.1](https://github.com/abseil/abseil-cpp) |
| Boost |  | Peer-reviewed portable C++ libraries | [`import mcpplibs.mwrap.boost;`](https://github.com/mcpplibs/boost-m/blob/mwrap-1.92.0/src/boost.cppm) | [1.92.0](https://www.boost.org/) |
| mimalloc | `mimalloc` | A compact, fast general-purpose allocator | [`import mcpplibs.mwrap.mimalloc;`](modules/mimalloc/src/mimalloc.cppm) | [3.6.1](https://github.com/microsoft/mimalloc) |
| moodycamel::ConcurrentQueue | `concurrentqueue` | A fast lock-free multi-producer multi-consumer queue | [`import mcpplibs.mwrap.concurrentqueue;`](modules/concurrentqueue/src/concurrentqueue.cppm) | [1.0.5](https://github.com/cameron314/concurrentqueue) |

</details>

<details>
<summary>Geometry, physics and animation · 7</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| Box2D | `box2d` | 2D rigid-body physics | [`import mcpplibs.mwrap.box2d;`](modules/box2d/src/box2d.cppm) | [3.2.0](https://github.com/erincatto/box2d) |
| Jolt Physics |  | Multithreaded 3D rigid-body physics | [`import mcpplibs.mwrap.jolt;`](https://github.com/mcpplibs/jolt-m/blob/mwrap-5.6.0/src/jolt.cppm) | [5.6.0](https://github.com/jrouwe/JoltPhysics) |
| Manifold |  | Robust mesh Boolean operations | [`import mcpplibs.mwrap.manifold;`](https://github.com/mcpplibs/manifold-m/blob/mwrap-3.5.5.1/src/manifold.cppm) | [3.5.5](https://github.com/elalish/manifold) |
| meshoptimizer |  | Mesh optimization for GPU rendering | [`import mcpplibs.mwrap.meshoptimizer;`](https://github.com/mcpplibs/meshoptimizer-m/blob/mwrap-1.3.1/src/meshoptimizer.cppm) | [1.3](https://github.com/zeux/meshoptimizer) |
| cgltf |  | Single-file glTF 2.0 loading and writing | [`import mcpplibs.mwrap.cgltf;`](https://github.com/mcpplibs/cgltf-m/blob/mwrap-1.15/src/cgltf.cppm) | [1.15](https://github.com/jkuhlmann/cgltf) |
| Recast & Detour |  | Navigation meshes and pathfinding | [`import mcpplibs.mwrap.recastnavigation;`](https://github.com/mcpplibs/recastnavigation-m/blob/mwrap-1.6.0.2/src/recastnavigation.cppm) | [1.6.0](https://github.com/recastnavigation/recastnavigation) |
| Animation Compression Library |  | Animation clip compression | [`import mcpplibs.mwrap.acl;`](https://github.com/mcpplibs/acl-m/blob/mwrap-2.1.0/src/acl.cppm) | [2.1.0](https://github.com/nfrechette/acl) |

</details>

<details>
<summary>GUI and platform · 5</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| SDL 3 |  | Windows, input, audio and graphics across platforms | [`import mcpplibs.mwrap.sdl3;`](https://github.com/mcpplibs/sdl3-m/blob/mwrap-3.4.18.1/src/sdl3.cppm) | [3.4.18](https://github.com/libsdl-org/SDL) |
| Dear ImGui | `imgui` | Immediate-mode GUI | [`import mcpplibs.mwrap.imgui;`](modules/imgui/src/imgui.cppm) | [1.92.8](https://github.com/ocornut/imgui) |
| Slint | `slint` | Declarative native GUI toolkit | [`import mcpplibs.mwrap.slint;`](https://github.com/mcpplibs/slint-m/blob/mwrap-1.19.0.3/src/slint.cppm) | [1.19.0](https://github.com/slint-ui/slint) |
| AccessKit | `accesskit` | Cross-platform UI accessibility | [`import mcpplibs.mwrap.accesskit;`](modules/accesskit/src/accesskit.cppm) | [0.23.1](https://github.com/AccessKit/accesskit-c) |
| godot-cpp | `godot_cpp` | C++ bindings for Godot GDExtension | [`import mcpplibs.mwrap.godot_cpp;`](modules/godot_cpp/src/godot_cpp.cppm) | [10.0.0](https://github.com/godotengine/godot-cpp) |

</details>

<details>
<summary>AI inference · 2</summary>

| Library | Feature | Description | mwrap | Upstream |
|---|---|---|---|---|
| ONNX Runtime |  | ONNX model inference | [`import mcpplibs.mwrap.onnxruntime;`](https://github.com/mcpplibs/onnxruntime-m/blob/mwrap-1.25.1.1/src/onnxruntime.cppm) | [1.25.1](https://github.com/microsoft/onnxruntime) |
| llama.cpp | `llamacpp` | LLM inference in C/C++ | [`import mcpplibs.mwrap.llamacpp;`](https://github.com/mcpplibs/llama.cpp-m/blob/mwrap-b10069.2/src/llamacpp.cppm) | [b10069](https://github.com/ggml-org/llama.cpp) |

</details>

<!-- libraries:end -->

## Contributing

A library is added in one pull request: [docs/contributing.md](docs/contributing.md) is the procedure
for a new built-in wrapper (`tools/new_lib.py`), an existing wrapper brought in from its repository
(`tools/migrate_repo.py`, also how a personal `<owner>.mwrap.<lib>` joins) and a complex standalone
one. Which libraries
are admitted, and how the collection is versioned: [docs/collection.md](docs/collection.md).
CI tests only the libraries a change touches; a manual run tests all of them.

- [mwrap specification](spec/mwrap.md) · [README layout](spec/mwrap-readme.md) · [Licensing](spec/mwrap-licensing.md)
- [Maintainers](docs/maintainers.md) · [the add-a-library skill](.agents/skills/mwrap-add-library/SKILL.md)

## License

Wrappers are Apache-2.0 ([LICENSE](LICENSE), [NOTICE](NOTICE)). Upstream libraries retain their own
licenses: those of the built-in libraries are kept in [upstreams/](upstreams/README.md) and deployed
beside programs.
