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

Whether a library is built into this repository, an official package of its own or a certified
third-party wrapper, it is one feature and one module name.

A library that has a package of its own (an official or a third-party one) can also be used
on its own, at a version you choose, by depending on that package:

```toml
[dependencies]
mcpplibs.mwrap.zlib = "1.3.2.1"
```

The module is `mcpplibs.mwrap.<lib>` either way, and a wrapper keeps the upstream names:
only the `#include` becomes an `import`.

A manifest that names both writes one of the two keys quoted, as TOML cannot hold a value and
a table under the same name (otherwise the keys stay unquoted):

```toml
[dependencies]
"mcpplibs.mwrap"    = { version = "0.1.0", features = ["lua"] }
mcpplibs.mwrap.zlib = "1.3.2.1"
```

> The collection is not published yet. Until it is, depend on it by its repository,
> `mcpplibs.mwrap = { git = "https://github.com/mcpplibs/mwrap.git", features = [...] }`,
> or on a library's own package. Its default template (`templates/quickstart`) uses `cjson` and `lz4`.

## Libraries

<!-- libraries:begin (tools/gen_readme.py writes this block from catalog.toml) -->

52 libraries in 12 categories, 10 of them features of the collection so far (3 built in, 6 official, 1 third party); a library shown without a `feature` is listed but not yet one. Commonly used:

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| zlib / `zlib` | Deflate compression and gzip/zlib streams | [`mcpplibs.mwrap.zlib` 1.3.2.1](https://github.com/mcpplibs/zlib-m) | [1.3.2](https://github.com/madler/zlib) |
| Zstandard / `zstd` | Fast compression with high ratios | [`mcpplibs.mwrap.zstd` 1.5.7.1](https://github.com/mcpplibs/zstd-m) | [1.5.7](https://github.com/facebook/zstd) |
| LZ4 / `lz4` | Extremely fast compression, block and frame formats | [built in](modules/lz4) | [1.10.0](https://github.com/lz4/lz4) |
| Lua / `lua` | The embeddable Lua language | [`mcpplibs.mwrap.lua` 5.4.7.1](https://github.com/mcpplibs/lua-m) | [5.4.7](https://www.lua.org/) |
| cJSON / `cjson` | An ultralightweight JSON parser and printer | [built in](modules/cjson) | [1.7.19](https://github.com/DaveGamble/cJSON) |
| SQLite / `sqlite3` | The embedded SQL database engine | [`sunrisepeak.mwrap.sqlite3` 3.45.3](https://github.com/Sunrisepeak/sqlite3-m) · third party | [3.45.3](https://sqlite.org/) |

<details>
<summary>Compression · 5</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| zlib / `zlib` | Deflate compression and gzip/zlib streams | [`mcpplibs.mwrap.zlib` 1.3.2.1](https://github.com/mcpplibs/zlib-m) | [1.3.2](https://github.com/madler/zlib) |
| Zstandard / `zstd` | Fast compression with high ratios | [`mcpplibs.mwrap.zstd` 1.5.7.1](https://github.com/mcpplibs/zstd-m) | [1.5.7](https://github.com/facebook/zstd) |
| XZ Utils (liblzma) | LZMA2 compression (.xz, .lzma) | [`mcpplibs.mwrap.xz` 5.8.3.2](https://github.com/mcpplibs/xz-m) | [5.8.3](https://github.com/tukaani-project/xz) |
| libarchive | Reading and writing tar, zip, 7z and other archives | [`mcpplibs.mwrap.libarchive` 3.8.7.1](https://github.com/mcpplibs/libarchive-m) | [3.8.7](https://github.com/libarchive/libarchive) |
| LZ4 / `lz4` | Extremely fast compression, block and frame formats | [built in](modules/lz4) | [1.10.0](https://github.com/lz4/lz4) |

</details>

<details>
<summary>Cryptography and hashing · 3</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| OpenSSL | TLS and general-purpose cryptography | [`mcpplibs.mwrap.openssl` 3.5.9](https://github.com/mcpplibs/openssl-m) | [3.5.9](https://github.com/openssl/openssl) |
| Mbed TLS | Compact TLS and cryptography for embedded use | [`mcpplibs.mwrap.mbedtls` 3.6.8.1](https://github.com/mcpplibs/mbedtls-m) | [3.6.8](https://github.com/Mbed-TLS/mbedtls) |
| xxHash | Extremely fast non-cryptographic hashing | [`mcpplibs.mwrap.xxhash` 0.8.3.1](https://github.com/mcpplibs/xxhash-m) | [0.8.3](https://github.com/Cyan4973/xxHash) |

</details>

<details>
<summary>Text and fonts · 6</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| FreeType | Font loading and glyph rasterization | [`mcpplibs.mwrap.freetype` 2.13.3.1](https://github.com/mcpplibs/freetype-m) | [2.13.3](https://gitlab.freedesktop.org/freetype/freetype) |
| HarfBuzz | Text shaping for every script | [`mcpplibs.mwrap.harfbuzz` 14.3.0.1](https://github.com/mcpplibs/harfbuzz-m) | [14.3.0](https://github.com/harfbuzz/harfbuzz) |
| GNU FriBidi | The Unicode bidirectional algorithm | [`mcpplibs.mwrap.fribidi` 1.0.16.1](https://github.com/mcpplibs/fribidi-m) | [1.0.16](https://github.com/fribidi/fribidi) |
| SheenBidi | A fast Unicode bidirectional algorithm | [`mcpplibs.mwrap.sheenbidi` 3.0.0.1](https://github.com/mcpplibs/sheenbidi-m) | [3.0.0](https://github.com/Tehreer/SheenBidi) |
| MD4C | CommonMark and GFM Markdown parsing | [`mcpplibs.mwrap.md4c` 0.5.3.1](https://github.com/mcpplibs/md4c-m) | [0.5.3](https://github.com/mity/md4c) |
| utf8proc / `utf8proc` | Unicode normalization, case folding and graphemes for UTF-8 | [built in](modules/utf8proc) | [2.10.0](https://github.com/JuliaStrings/utf8proc) |

</details>

<details>
<summary>Images · 6</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| libpng | Reading and writing PNG images | [`mcpplibs.mwrap.libpng` 1.6.43.1](https://github.com/mcpplibs/libpng-m) | [1.6.43](https://github.com/pnggroup/libpng) |
| libjpeg-turbo | SIMD-accelerated JPEG coding | [`mcpplibs.mwrap.libjpeg_turbo` 3.2.1](https://github.com/mcpplibs/libjpeg-turbo-m) | [3.2.1](https://github.com/libjpeg-turbo/libjpeg-turbo) |
| libwebp | Encoding and decoding WebP images | [`mcpplibs.mwrap.libwebp` 1.5.0.1](https://github.com/mcpplibs/libwebp-m) | [1.5.0](https://github.com/webmproject/libwebp) |
| Wuffs | Memory-safe decoders for images and compressed data | [`mcpplibs.mwrap.wuffs` 0.3.6](https://github.com/mcpplibs/wuffs-m) | [0.3.6](https://github.com/google/wuffs) |
| Basis Universal | Supercompressed GPU textures (KTX2, .basis) | [`mcpplibs.mwrap.basis_universal` 2.50.1](https://github.com/mcpplibs/basis-universal-m) | [2.50](https://github.com/BinomialLLC/basis_universal) |
| OpenCV | Computer vision and image processing | [`mcpplibs.mwrap.opencv` 5.0.0.1](https://github.com/mcpplibs/opencv-m) | [5.0.0](https://github.com/opencv/opencv) |

</details>

<details>
<summary>Audio and video · 5</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| FFmpeg | Decoding, encoding and muxing audio and video | [`mcpplibs.mwrap.ffmpeg` 8.1.2.1](https://github.com/mcpplibs/ffmpeg-m) | [8.1.2](https://ffmpeg.org/) |
| libvpx | VP8 and VP9 video coding | [`mcpplibs.mwrap.libvpx` 1.17.0.1](https://github.com/mcpplibs/libvpx-m) | [1.17.0](https://github.com/webmproject/libvpx) |
| Opus | The Opus speech and audio codec | [`mcpplibs.mwrap.opus` 1.6.1.1](https://github.com/mcpplibs/opus-m) | [1.6.1](https://github.com/xiph/opus) |
| miniaudio | Audio playback, capture and decoding in one library | [`mcpplibs.mwrap.miniaudio` 0.11.25.1](https://github.com/mcpplibs/miniaudio-m) | [0.11.25](https://github.com/mackron/miniaudio) |
| dr_libs | Single-file decoders for WAV, FLAC and MP3 | [`mcpplibs.mwrap.dr_libs` 2026.03.03.1](https://github.com/mcpplibs/dr_libs-m) | [2026.03.03](https://github.com/mackron/dr_libs) |

</details>

<details>
<summary>Scripting and language bindings · 4</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| Lua / `lua` | The embeddable Lua language | [`mcpplibs.mwrap.lua` 5.4.7.1](https://github.com/mcpplibs/lua-m) | [5.4.7](https://www.lua.org/) |
| QuickJS-ng | A small embeddable JavaScript engine | [`mcpplibs.mwrap.quickjs_ng` 0.17.0.1](https://github.com/mcpplibs/quickjs-ng-m) | [0.17.0](https://github.com/quickjs-ng/quickjs) |
| PocketPy | A lightweight embeddable Python interpreter | [`mcpplibs.mwrap.pocketpy` 2.2.0.1](https://github.com/mcpplibs/pocketpy-m) | [2.2.0](https://github.com/pocketpy/pocketpy) |
| nanobind | Small, fast Python bindings for C++ | [`mcpplibs.mwrap.nanobind` 3.1.0](https://github.com/mcpplibs/nanobind-m) | [3.1.0](https://github.com/wjakob/nanobind) |

</details>

<details>
<summary>Serialization and RPC · 3</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| Protocol Buffers | Protocol Buffers serialization | [`mcpplibs.mwrap.protobuf` 35.1](https://github.com/mcpplibs/protobuf-m) | [35.1](https://github.com/protocolbuffers/protobuf) |
| gRPC | RPC over HTTP/2 with Protocol Buffers | [`mcpplibs.mwrap.grpc` 1.83.0.1](https://github.com/mcpplibs/grpc-m) | [1.83.0](https://github.com/grpc/grpc) |
| cJSON / `cjson` | An ultralightweight JSON parser and printer | [built in](modules/cjson) | [1.7.19](https://github.com/DaveGamble/cJSON) |

</details>

<details>
<summary>Databases · 1</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| SQLite / `sqlite3` | The embedded SQL database engine | [`sunrisepeak.mwrap.sqlite3` 3.45.3](https://github.com/Sunrisepeak/sqlite3-m) · third party | [3.45.3](https://sqlite.org/) |

</details>

<details>
<summary>Base libraries and runtime · 5</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| C standard library | The C standard library of ISO C17, from the target | [`mcpplibs.mwrap.libc` 17.0.0.1](https://github.com/mcpplibs/libc-m) | [ISO C17](https://www.iso.org/standard/74528.html) |
| Abseil | Google's C++ common libraries | [`mcpplibs.mwrap.abseil` 20250512.1](https://github.com/mcpplibs/abseil-m) | [20250512.1](https://github.com/abseil/abseil-cpp) |
| Boost | Peer-reviewed portable C++ libraries | [`mcpplibs.mwrap.boost` 1.92.0](https://github.com/mcpplibs/boost-m) | [1.92.0](https://www.boost.org/) |
| mimalloc | A compact, fast general-purpose allocator | [`mcpplibs.mwrap.mimalloc` 3.6.1.1](https://github.com/mcpplibs/mimalloc-m) | [3.6.1](https://github.com/microsoft/mimalloc) |
| moodycamel::ConcurrentQueue | A fast lock-free multi-producer multi-consumer queue | [`mcpplibs.mwrap.concurrentqueue` 1.0.5.1](https://github.com/mcpplibs/concurrentqueue-m) | [1.0.5](https://github.com/cameron314/concurrentqueue) |

</details>

<details>
<summary>Geometry, physics and animation · 7</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| Box2D | 2D rigid-body physics | [`mcpplibs.mwrap.box2d` 3.2.0.1](https://github.com/mcpplibs/box2d-m) | [3.2.0](https://github.com/erincatto/box2d) |
| Jolt Physics | Multithreaded 3D rigid-body physics | [`mcpplibs.mwrap.jolt` 5.6.0](https://github.com/mcpplibs/jolt-m) | [5.6.0](https://github.com/jrouwe/JoltPhysics) |
| Manifold | Robust mesh Boolean operations | [`mcpplibs.mwrap.manifold` 3.5.5.1](https://github.com/mcpplibs/manifold-m) | [3.5.5](https://github.com/elalish/manifold) |
| meshoptimizer | Mesh optimization for GPU rendering | [`mcpplibs.mwrap.meshoptimizer` 1.3.1](https://github.com/mcpplibs/meshoptimizer-m) | [1.3](https://github.com/zeux/meshoptimizer) |
| cgltf | Single-file glTF 2.0 loading and writing | [`mcpplibs.mwrap.cgltf` 1.15](https://github.com/mcpplibs/cgltf-m) | [1.15](https://github.com/jkuhlmann/cgltf) |
| Recast & Detour | Navigation meshes and pathfinding | [`mcpplibs.mwrap.recastnavigation` 1.6.0.2](https://github.com/mcpplibs/recastnavigation-m) | [1.6.0](https://github.com/recastnavigation/recastnavigation) |
| Animation Compression Library | Animation clip compression | [`mcpplibs.mwrap.acl` 2.1.0](https://github.com/mcpplibs/acl-m) | [2.1.0](https://github.com/nfrechette/acl) |

</details>

<details>
<summary>GUI and platform · 5</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| SDL 3 | Windows, input, audio and graphics across platforms | [`mcpplibs.mwrap.sdl3` 3.4.18.1](https://github.com/mcpplibs/sdl3-m) | [3.4.18](https://github.com/libsdl-org/SDL) |
| Dear ImGui | Immediate-mode GUI | [`mcpplibs.mwrap.imgui` 1.92.8.1](https://github.com/mcpplibs/imgui-m) | [1.92.8](https://github.com/ocornut/imgui) |
| Slint / `slint` | Declarative native GUI toolkit | [`mcpplibs.mwrap.slint` 1.19.0.3](https://github.com/mcpplibs/slint-m) | [1.19.0](https://github.com/slint-ui/slint) |
| AccessKit | Cross-platform UI accessibility | [`mcpplibs.mwrap.accesskit` 0.23.1.1](https://github.com/mcpplibs/accesskit-m) | [0.23.1](https://github.com/AccessKit/accesskit-c) |
| godot-cpp / `godot_cpp` | C++ bindings for Godot GDExtension | [`mcpplibs.mwrap.godot_cpp` 10.0.0.1](https://github.com/mcpplibs/godot-cpp-m) | [10.0.0](https://github.com/godotengine/godot-cpp) |

</details>

<details>
<summary>AI inference · 2</summary>

| Library / `feature` | Description | mwrap | Upstream |
|---|---|---|---|
| ONNX Runtime | ONNX model inference | [`mcpplibs.mwrap.onnxruntime` 1.25.1.1](https://github.com/mcpplibs/onnxruntime-m) | [1.25.1](https://github.com/microsoft/onnxruntime) |
| llama.cpp / `llamacpp` | LLM inference in C/C++ | [`mcpplibs.mwrap.llamacpp` b10069.2](https://github.com/mcpplibs/llama.cpp-m) | [b10069](https://github.com/ggml-org/llama.cpp) |

</details>

<!-- libraries:end -->

## Contributing

A library is added in one pull request: [docs/contributing.md](docs/contributing.md) is the procedure
for each kind (built in, official, third party), and `tools/new_lib.py` starts it. Which libraries
are admitted, and how the collection is versioned: [docs/collection.md](docs/collection.md).
CI tests only the libraries a change touches; a manual run tests all of them.

- [mwrap specification](spec/mwrap.md) · [README layout](spec/mwrap-readme.md) · [Licensing](spec/mwrap-licensing.md)
- [Maintainers](docs/maintainers.md) · [the add-a-library skill](.agents/skills/mwrap-add-library/SKILL.md)

## License

Wrappers are Apache-2.0 ([LICENSE](LICENSE), [NOTICE](NOTICE)). Upstream libraries retain their own
licenses: those of the built-in libraries are kept in [upstreams/](upstreams/README.md) and deployed
beside programs.
