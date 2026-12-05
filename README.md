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

52 libraries in 12 categories, 7 of them features of the collection so far (3 built in, 3 official, 1 third party); a feature of — is a library listed but not yet a feature. Commonly used:

| Library | Feature | Upstream | Source |
|---|---|---|---|
| zlib | `zlib` | 1.3.2 | [`mcpplibs.mwrap.zlib`](https://github.com/mcpplibs/zlib-m) 1.3.2.1 |
| Zstandard | `zstd` | 1.5.7 | [`mcpplibs.mwrap.zstd`](https://github.com/mcpplibs/zstd-m) 1.5.7.1 |
| LZ4 | `lz4` | 1.10.0 | [built in](modules/lz4) |
| Lua | `lua` | 5.4.7 | [`mcpplibs.mwrap.lua`](https://github.com/mcpplibs/lua-m) 5.4.7.1 |
| cJSON | `cjson` | 1.7.19 | [built in](modules/cjson) |
| SQLite | `sqlite3` | 3.45.3 | [`sunrisepeak.mwrap.sqlite3`](https://github.com/Sunrisepeak/sqlite3-m) 3.45.3 · third party · candidate |

<details>
<summary>Compression · 5</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| zlib | `zlib` | 1.3.2 | [`mcpplibs.mwrap.zlib`](https://github.com/mcpplibs/zlib-m) 1.3.2.1 |
| Zstandard | `zstd` | 1.5.7 | [`mcpplibs.mwrap.zstd`](https://github.com/mcpplibs/zstd-m) 1.5.7.1 |
| XZ Utils (liblzma) | — | 5.8.3 | [`mcpplibs.mwrap.xz`](https://github.com/mcpplibs/xz-m) 5.8.3.2 |
| libarchive | — | 3.8.7 | [`mcpplibs.mwrap.libarchive`](https://github.com/mcpplibs/libarchive-m) 3.8.7.1 |
| LZ4 | `lz4` | 1.10.0 | [built in](modules/lz4) |

</details>

<details>
<summary>Cryptography and hashing · 3</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| OpenSSL | — | 3.5.9 | [`mcpplibs.mwrap.openssl`](https://github.com/mcpplibs/openssl-m) 3.5.9 |
| Mbed TLS | — | 3.6.8 | [`mcpplibs.mwrap.mbedtls`](https://github.com/mcpplibs/mbedtls-m) 3.6.8.1 |
| xxHash | — | 0.8.3 | [`mcpplibs.mwrap.xxhash`](https://github.com/mcpplibs/xxhash-m) 0.8.3.1 |

</details>

<details>
<summary>Text and fonts · 6</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| FreeType | — | 2.13.3 | [`mcpplibs.mwrap.freetype`](https://github.com/mcpplibs/freetype-m) 2.13.3.1 |
| HarfBuzz | — | 14.3.0 | [`mcpplibs.mwrap.harfbuzz`](https://github.com/mcpplibs/harfbuzz-m) 14.3.0.1 |
| GNU FriBidi | — | 1.0.16 | [`mcpplibs.mwrap.fribidi`](https://github.com/mcpplibs/fribidi-m) 1.0.16.1 |
| SheenBidi | — | 3.0.0 | [`mcpplibs.mwrap.sheenbidi`](https://github.com/mcpplibs/sheenbidi-m) 3.0.0.1 |
| MD4C | — | 0.5.3 | [`mcpplibs.mwrap.md4c`](https://github.com/mcpplibs/md4c-m) 0.5.3.1 |
| utf8proc | `utf8proc` | 2.10.0 | [built in](modules/utf8proc) |

</details>

<details>
<summary>Images · 6</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| libpng | — | 1.6.43 | [`mcpplibs.mwrap.libpng`](https://github.com/mcpplibs/libpng-m) 1.6.43.1 |
| libjpeg-turbo | — | 3.2.1 | [`mcpplibs.mwrap.libjpeg_turbo`](https://github.com/mcpplibs/libjpeg-turbo-m) 3.2.1 |
| libwebp | — | 1.5.0 | [`mcpplibs.mwrap.libwebp`](https://github.com/mcpplibs/libwebp-m) 1.5.0.1 |
| Wuffs | — | 0.3.6 | [`mcpplibs.mwrap.wuffs`](https://github.com/mcpplibs/wuffs-m) 0.3.6 |
| Basis Universal | — | 2.50 | [`mcpplibs.mwrap.basis_universal`](https://github.com/mcpplibs/basis-universal-m) 2.50.1 |
| OpenCV | — | 5.0.0 | [`mcpplibs.mwrap.opencv`](https://github.com/mcpplibs/opencv-m) 5.0.0.1 |

</details>

<details>
<summary>Audio and video · 5</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| FFmpeg | — | 8.1.2 | [`mcpplibs.mwrap.ffmpeg`](https://github.com/mcpplibs/ffmpeg-m) 8.1.2.1 |
| libvpx | — | 1.17.0 | [`mcpplibs.mwrap.libvpx`](https://github.com/mcpplibs/libvpx-m) 1.17.0.1 |
| Opus | — | 1.6.1 | [`mcpplibs.mwrap.opus`](https://github.com/mcpplibs/opus-m) 1.6.1.1 |
| miniaudio | — | 0.11.25 | [`mcpplibs.mwrap.miniaudio`](https://github.com/mcpplibs/miniaudio-m) 0.11.25.1 |
| dr_libs | — | 2026.03.03 | [`mcpplibs.mwrap.dr_libs`](https://github.com/mcpplibs/dr_libs-m) 2026.03.03.1 |

</details>

<details>
<summary>Scripting and language bindings · 4</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| Lua | `lua` | 5.4.7 | [`mcpplibs.mwrap.lua`](https://github.com/mcpplibs/lua-m) 5.4.7.1 |
| QuickJS-ng | — | 0.17.0 | [`mcpplibs.mwrap.quickjs_ng`](https://github.com/mcpplibs/quickjs-ng-m) 0.17.0.1 |
| PocketPy | — | 2.2.0 | [`mcpplibs.mwrap.pocketpy`](https://github.com/mcpplibs/pocketpy-m) 2.2.0.1 |
| nanobind | — | 3.1.0 | [`mcpplibs.mwrap.nanobind`](https://github.com/mcpplibs/nanobind-m) 3.1.0 |

</details>

<details>
<summary>Serialization and RPC · 3</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| Protocol Buffers | — | 35.1 | [`mcpplibs.mwrap.protobuf`](https://github.com/mcpplibs/protobuf-m) 35.1 |
| gRPC | — | 1.83.0 | [`mcpplibs.mwrap.grpc`](https://github.com/mcpplibs/grpc-m) 1.83.0.1 |
| cJSON | `cjson` | 1.7.19 | [built in](modules/cjson) |

</details>

<details>
<summary>Databases · 1</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| SQLite | `sqlite3` | 3.45.3 | [`sunrisepeak.mwrap.sqlite3`](https://github.com/Sunrisepeak/sqlite3-m) 3.45.3 · third party · candidate |

</details>

<details>
<summary>Base libraries and runtime · 5</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| C standard library | — | ISO C17 | [`mcpplibs.mwrap.libc`](https://github.com/mcpplibs/libc-m) 17.0.0.1 |
| Abseil | — | 20250512.1 | [`mcpplibs.mwrap.abseil`](https://github.com/mcpplibs/abseil-m) 20250512.1 |
| Boost | — | 1.92.0 | [`mcpplibs.mwrap.boost`](https://github.com/mcpplibs/boost-m) 1.92.0 |
| mimalloc | — | 3.6.1 | [`mcpplibs.mwrap.mimalloc`](https://github.com/mcpplibs/mimalloc-m) 3.6.1.1 |
| moodycamel::ConcurrentQueue | — | 1.0.5 | [`mcpplibs.mwrap.concurrentqueue`](https://github.com/mcpplibs/concurrentqueue-m) 1.0.5.1 |

</details>

<details>
<summary>Geometry, physics and animation · 7</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| Box2D | — | 3.2.0 | [`mcpplibs.mwrap.box2d`](https://github.com/mcpplibs/box2d-m) 3.2.0.1 |
| Jolt Physics | — | 5.6.0 | [`mcpplibs.mwrap.jolt`](https://github.com/mcpplibs/jolt-m) 5.6.0 |
| Manifold | — | 3.5.5 | [`mcpplibs.mwrap.manifold`](https://github.com/mcpplibs/manifold-m) 3.5.5.1 |
| meshoptimizer | — | 1.3 | [`mcpplibs.mwrap.meshoptimizer`](https://github.com/mcpplibs/meshoptimizer-m) 1.3.1 |
| cgltf | — | 1.15 | [`mcpplibs.mwrap.cgltf`](https://github.com/mcpplibs/cgltf-m) 1.15 |
| Recast & Detour | — | 1.6.0 | [`mcpplibs.mwrap.recastnavigation`](https://github.com/mcpplibs/recastnavigation-m) 1.6.0.2 |
| Animation Compression Library | — | 2.1.0 | [`mcpplibs.mwrap.acl`](https://github.com/mcpplibs/acl-m) 2.1.0 |

</details>

<details>
<summary>GUI and platform · 5</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| SDL 3 | — | 3.4.18 | [`mcpplibs.mwrap.sdl3`](https://github.com/mcpplibs/sdl3-m) 3.4.18.1 |
| Dear ImGui | — | 1.92.8 | [`mcpplibs.mwrap.imgui`](https://github.com/mcpplibs/imgui-m) 1.92.8.1 |
| Slint | — | 1.19.0 | [`mcpplibs.mwrap.slint`](https://github.com/mcpplibs/slint-m) 1.19.0.3 |
| AccessKit | — | 0.23.1 | [`mcpplibs.mwrap.accesskit`](https://github.com/mcpplibs/accesskit-m) 0.23.1.1 |
| godot-cpp | — | 10.0.0 | [`mcpplibs.mwrap.godot_cpp`](https://github.com/mcpplibs/godot-cpp-m) 10.0.0.1 |

</details>

<details>
<summary>AI inference · 2</summary>

| Library | Feature | Upstream | Source |
|---|---|---|---|
| ONNX Runtime | — | 1.25.1 | [`mcpplibs.mwrap.onnxruntime`](https://github.com/mcpplibs/onnxruntime-m) 1.25.1.1 |
| llama.cpp | — | b10069 | [`mcpplibs.mwrap.llamacpp`](https://github.com/mcpplibs/llama.cpp-m) b10069.2 |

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
