# mwrap

> 为成熟的 C 和 C++ 基础设施库提供 C++ 模块封装，每个库一个 feature。

[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)
[![mcpp-community](https://img.shields.io/badge/mcpp--community-mwrap-blue)](https://github.com/mcpp-community)
[![CI](https://github.com/mcpplibs/mwrap/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/mcpplibs/mwrap/actions/workflows/ci.yml)

[English](README.md) · **简体中文** · [规范](spec/zh/mwrap.md) · [设计方案](.agents/docs/2026-12-06-mwrap-design.md) · [mcpp](https://github.com/mcpp-community/mcpp) · [Index](https://github.com/mcpplibs/mcpp-index)

## 使用

依赖集合，用 feature 打开要用的库，每个库一个 feature：

```toml
[dependencies]
mcpplibs.mwrap = { version = "0.1.0", features = ["zlib", "lz4", "cjson"] }
```

```cpp
import mcpplibs.mwrap.zlib;
import mcpplibs.mwrap.lz4;
import mcpplibs.mwrap.cjson;
```

无论库是内置在本仓库、是独立的官方包，还是经认证的第三方封装，都是一个 feature 加一个模块名。

有独立包的库（官方独立或第三方）也可以单独使用、自己选择版本，此时依赖它的独立包：

```toml
[dependencies]
mcpplibs.mwrap.zlib = "1.3.2.1"
```

两种方式的模块名都是 `mcpplibs.mwrap.<lib>`。封装保持上游原有的名字，只是把 `#include` 换成 `import`。

同一份清单里两种都写时，给其中一个键加引号，因为 TOML 不能让同一个名字既是值又是表（其它情况下键都不加引号）：

```toml
[dependencies]
"mcpplibs.mwrap"    = { version = "0.1.0", features = ["lua"] }
mcpplibs.mwrap.zlib = "1.3.2.1"
```

> 集合尚未发布。在此之前，按仓库依赖它：
> `mcpplibs.mwrap = { git = "https://github.com/mcpplibs/mwrap.git", features = [...] }`，
> 或依赖各库的独立包。集合的默认模板（`templates/quickstart`）使用 `cjson` 和 `lz4`。

## 库

<!-- libraries:begin (tools/gen_readme.py writes this block from catalog.toml) -->

共 52 个库，12 个分类，其中 7 个已是集合的 feature（内置 3 个、官方 3 个、第三方 1 个）；feature 为 — 的库已列入名单，尚未成为 feature。常用的几个：

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| zlib | `zlib` | 1.3.2 | [`mcpplibs.mwrap.zlib`](https://github.com/mcpplibs/zlib-m) 1.3.2.1 |
| Zstandard | `zstd` | 1.5.7 | [`mcpplibs.mwrap.zstd`](https://github.com/mcpplibs/zstd-m) 1.5.7.1 |
| LZ4 | `lz4` | 1.10.0 | [内置](modules/lz4) |
| Lua | `lua` | 5.4.7 | [`mcpplibs.mwrap.lua`](https://github.com/mcpplibs/lua-m) 5.4.7.1 |
| cJSON | `cjson` | 1.7.19 | [内置](modules/cjson) |
| SQLite | `sqlite3` | 3.45.3 | [`sunrisepeak.mwrap.sqlite3`](https://github.com/Sunrisepeak/sqlite3-m) 3.45.3 · 第三方 · 候选 |

<details>
<summary>压缩 · 5</summary>

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| zlib | `zlib` | 1.3.2 | [`mcpplibs.mwrap.zlib`](https://github.com/mcpplibs/zlib-m) 1.3.2.1 |
| Zstandard | `zstd` | 1.5.7 | [`mcpplibs.mwrap.zstd`](https://github.com/mcpplibs/zstd-m) 1.5.7.1 |
| XZ Utils (liblzma) | — | 5.8.3 | [`mcpplibs.mwrap.xz`](https://github.com/mcpplibs/xz-m) 5.8.3.2 |
| libarchive | — | 3.8.7 | [`mcpplibs.mwrap.libarchive`](https://github.com/mcpplibs/libarchive-m) 3.8.7.1 |
| LZ4 | `lz4` | 1.10.0 | [内置](modules/lz4) |

</details>

<details>
<summary>加密与哈希 · 3</summary>

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| OpenSSL | — | 3.5.9 | [`mcpplibs.mwrap.openssl`](https://github.com/mcpplibs/openssl-m) 3.5.9 |
| Mbed TLS | — | 3.6.8 | [`mcpplibs.mwrap.mbedtls`](https://github.com/mcpplibs/mbedtls-m) 3.6.8.1 |
| xxHash | — | 0.8.3 | [`mcpplibs.mwrap.xxhash`](https://github.com/mcpplibs/xxhash-m) 0.8.3.1 |

</details>

<details>
<summary>文本与字体 · 6</summary>

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| FreeType | — | 2.13.3 | [`mcpplibs.mwrap.freetype`](https://github.com/mcpplibs/freetype-m) 2.13.3.1 |
| HarfBuzz | — | 14.3.0 | [`mcpplibs.mwrap.harfbuzz`](https://github.com/mcpplibs/harfbuzz-m) 14.3.0.1 |
| GNU FriBidi | — | 1.0.16 | [`mcpplibs.mwrap.fribidi`](https://github.com/mcpplibs/fribidi-m) 1.0.16.1 |
| SheenBidi | — | 3.0.0 | [`mcpplibs.mwrap.sheenbidi`](https://github.com/mcpplibs/sheenbidi-m) 3.0.0.1 |
| MD4C | — | 0.5.3 | [`mcpplibs.mwrap.md4c`](https://github.com/mcpplibs/md4c-m) 0.5.3.1 |
| utf8proc | `utf8proc` | 2.10.0 | [内置](modules/utf8proc) |

</details>

<details>
<summary>图像 · 6</summary>

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| libpng | — | 1.6.43 | [`mcpplibs.mwrap.libpng`](https://github.com/mcpplibs/libpng-m) 1.6.43.1 |
| libjpeg-turbo | — | 3.2.1 | [`mcpplibs.mwrap.libjpeg_turbo`](https://github.com/mcpplibs/libjpeg-turbo-m) 3.2.1 |
| libwebp | — | 1.5.0 | [`mcpplibs.mwrap.libwebp`](https://github.com/mcpplibs/libwebp-m) 1.5.0.1 |
| Wuffs | — | 0.3.6 | [`mcpplibs.mwrap.wuffs`](https://github.com/mcpplibs/wuffs-m) 0.3.6 |
| Basis Universal | — | 2.50 | [`mcpplibs.mwrap.basis_universal`](https://github.com/mcpplibs/basis-universal-m) 2.50.1 |
| OpenCV | — | 5.0.0 | [`mcpplibs.mwrap.opencv`](https://github.com/mcpplibs/opencv-m) 5.0.0.1 |

</details>

<details>
<summary>音频与视频 · 5</summary>

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| FFmpeg | — | 8.1.2 | [`mcpplibs.mwrap.ffmpeg`](https://github.com/mcpplibs/ffmpeg-m) 8.1.2.1 |
| libvpx | — | 1.17.0 | [`mcpplibs.mwrap.libvpx`](https://github.com/mcpplibs/libvpx-m) 1.17.0.1 |
| Opus | — | 1.6.1 | [`mcpplibs.mwrap.opus`](https://github.com/mcpplibs/opus-m) 1.6.1.1 |
| miniaudio | — | 0.11.25 | [`mcpplibs.mwrap.miniaudio`](https://github.com/mcpplibs/miniaudio-m) 0.11.25.1 |
| dr_libs | — | 2026.03.03 | [`mcpplibs.mwrap.dr_libs`](https://github.com/mcpplibs/dr_libs-m) 2026.03.03.1 |

</details>

<details>
<summary>脚本与语言绑定 · 4</summary>

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| Lua | `lua` | 5.4.7 | [`mcpplibs.mwrap.lua`](https://github.com/mcpplibs/lua-m) 5.4.7.1 |
| QuickJS-ng | — | 0.17.0 | [`mcpplibs.mwrap.quickjs_ng`](https://github.com/mcpplibs/quickjs-ng-m) 0.17.0.1 |
| PocketPy | — | 2.2.0 | [`mcpplibs.mwrap.pocketpy`](https://github.com/mcpplibs/pocketpy-m) 2.2.0.1 |
| nanobind | — | 3.1.0 | [`mcpplibs.mwrap.nanobind`](https://github.com/mcpplibs/nanobind-m) 3.1.0 |

</details>

<details>
<summary>序列化与 RPC · 3</summary>

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| Protocol Buffers | — | 35.1 | [`mcpplibs.mwrap.protobuf`](https://github.com/mcpplibs/protobuf-m) 35.1 |
| gRPC | — | 1.83.0 | [`mcpplibs.mwrap.grpc`](https://github.com/mcpplibs/grpc-m) 1.83.0.1 |
| cJSON | `cjson` | 1.7.19 | [内置](modules/cjson) |

</details>

<details>
<summary>数据库 · 1</summary>

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| SQLite | `sqlite3` | 3.45.3 | [`sunrisepeak.mwrap.sqlite3`](https://github.com/Sunrisepeak/sqlite3-m) 3.45.3 · 第三方 · 候选 |

</details>

<details>
<summary>基础库与运行时 · 5</summary>

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| C standard library | — | ISO C17 | [`mcpplibs.mwrap.libc`](https://github.com/mcpplibs/libc-m) 17.0.0.1 |
| Abseil | — | 20250512.1 | [`mcpplibs.mwrap.abseil`](https://github.com/mcpplibs/abseil-m) 20250512.1 |
| Boost | — | 1.92.0 | [`mcpplibs.mwrap.boost`](https://github.com/mcpplibs/boost-m) 1.92.0 |
| mimalloc | — | 3.6.1 | [`mcpplibs.mwrap.mimalloc`](https://github.com/mcpplibs/mimalloc-m) 3.6.1.1 |
| moodycamel::ConcurrentQueue | — | 1.0.5 | [`mcpplibs.mwrap.concurrentqueue`](https://github.com/mcpplibs/concurrentqueue-m) 1.0.5.1 |

</details>

<details>
<summary>几何、物理与动画 · 7</summary>

| 库 | feature | 上游版本 | 来源 |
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
<summary>图形界面与平台 · 5</summary>

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| SDL 3 | — | 3.4.18 | [`mcpplibs.mwrap.sdl3`](https://github.com/mcpplibs/sdl3-m) 3.4.18.1 |
| Dear ImGui | — | 1.92.8 | [`mcpplibs.mwrap.imgui`](https://github.com/mcpplibs/imgui-m) 1.92.8.1 |
| Slint | — | 1.19.0 | [`mcpplibs.mwrap.slint`](https://github.com/mcpplibs/slint-m) 1.19.0.3 |
| AccessKit | — | 0.23.1 | [`mcpplibs.mwrap.accesskit`](https://github.com/mcpplibs/accesskit-m) 0.23.1.1 |
| godot-cpp | — | 10.0.0 | [`mcpplibs.mwrap.godot_cpp`](https://github.com/mcpplibs/godot-cpp-m) 10.0.0.1 |

</details>

<details>
<summary>AI 推理 · 2</summary>

| 库 | feature | 上游版本 | 来源 |
|---|---|---|---|
| ONNX Runtime | — | 1.25.1 | [`mcpplibs.mwrap.onnxruntime`](https://github.com/mcpplibs/onnxruntime-m) 1.25.1.1 |
| llama.cpp | — | b10069 | [`mcpplibs.mwrap.llamacpp`](https://github.com/mcpplibs/llama.cpp-m) b10069.2 |

</details>

<!-- libraries:end -->

## 贡献

一个 PR 加一个库：[docs/zh/contributing.md](docs/zh/contributing.md) 是三类库（内置、官方独立、第三方）各自的流程，
`tools/new_lib.py` 生成骨架。收录哪些库、集合如何定版本：[docs/zh/collection.md](docs/zh/collection.md)。
CI 只测试改动涉及的库，手动触发时测试全部。

- [mwrap 规范](spec/zh/mwrap.md) · [README 规范](spec/zh/mwrap-readme.md) · [许可规范](spec/zh/mwrap-licensing.md)
- [维护者](docs/maintainers.md) · [加库 skill](.agents/skills/mwrap-add-library/SKILL.md)

## License

封装采用 Apache-2.0（[LICENSE](LICENSE)、[NOTICE](NOTICE)）。上游库保留各自的许可证：内置库的许可证保存在
[upstreams/](upstreams/README.md)，并随程序部署。
