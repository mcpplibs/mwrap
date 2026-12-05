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

每个库都有可以直接起步的模板（`templates/<lib>*`）：

```sh
mcpp new app --template mcpplibs.mwrap@0.1.0:zlib
```

大多数库内置在本仓库。复杂的库（opencv、ffmpeg、boost 等）有自己的仓库 `mcpplibs/<lib>-m`；它同样是一个 feature，
也可以单独使用、自己选择版本，此时依赖它的包：

```toml
[dependencies]
mcpplibs.mwrap.opencv = "5.0.0.1"
```

两种方式的模块名都是 `mcpplibs.mwrap.<lib>`。封装保持上游原有的名字，只是把 `#include` 换成 `import`。同一份清单里
同时写集合和这样的包时，给其中一个键加引号，因为 TOML 不能让同一个名字既是值又是表（其它情况下键都不加引号）：

```toml
[dependencies]
"mcpplibs.mwrap"      = { version = "0.1.0", features = ["zlib"] }
mcpplibs.mwrap.opencv = "5.0.0.1"
```

> 集合尚未发布。在此之前，按仓库依赖它：
> `mcpplibs.mwrap = { git = "https://github.com/mcpplibs/mwrap.git", features = [...] }`。
> 原先有独立仓库的内置库（zlib-m、lua-m 等）已迁到这里；它们已发布的包仍可安装，但同一个库，一个程序要么用这样的旧包，
> 要么用集合的 feature，不能两者都用。

## 库

<!-- libraries:begin (tools/gen_readme.py writes this block from catalog.toml) -->

共 52 个库，12 个分类：内置 32 个，独立仓库 20 个（复杂的封装）；其中 34 个已是集合的 feature。模块名链接到其代码。

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| zlib | `zlib` | Deflate 压缩与 gzip/zlib 流 | [`import mcpplibs.mwrap.zlib;`](modules/zlib/src/zlib.cppm) | [1.3.2](https://github.com/madler/zlib) |
| libpng | `libpng` | 读写 PNG 图像 | [`import mcpplibs.mwrap.libpng;`](modules/libpng/src/libpng.cppm) | [1.6.43](https://github.com/pnggroup/libpng) |
| Lua | `lua` | 可嵌入的 Lua 语言 | [`import mcpplibs.mwrap.lua;`](modules/lua/src/lua.cppm) | [5.4.7](https://www.lua.org/) |
| cJSON | `cjson` | 超轻量的 JSON 解析与输出 | [`import mcpplibs.mwrap.cjson;`](modules/cjson/src/cjson.cppm) | [1.7.19](https://github.com/DaveGamble/cJSON) |
| SQLite | `sqlite3` | 嵌入式 SQL 数据库引擎 | [`import mcpplibs.mwrap.sqlite3;`](modules/sqlite3/src/sqlite3.cppm) | [3.45.3](https://sqlite.org/) |
| Dear ImGui | `imgui` | 即时模式 GUI | [`import mcpplibs.mwrap.imgui;`](modules/imgui/src/imgui.cppm) | [1.92.8](https://github.com/ocornut/imgui) |

<details>
<summary>压缩 · 5</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| zlib | `zlib` | Deflate 压缩与 gzip/zlib 流 | [`import mcpplibs.mwrap.zlib;`](modules/zlib/src/zlib.cppm) | [1.3.2](https://github.com/madler/zlib) |
| Zstandard | `zstd` | 高压缩比的快速压缩 | [`import mcpplibs.mwrap.zstd;`](modules/zstd/src/zstd.cppm) | [1.5.7](https://github.com/facebook/zstd) |
| XZ Utils (liblzma) | `xz` | LZMA2 压缩（.xz、.lzma） | [`import mcpplibs.mwrap.xz;`](modules/xz/src/xz.cppm) | [5.8.3](https://github.com/tukaani-project/xz) |
| libarchive | `libarchive` | 读写 tar、zip、7z 等归档格式 | [`import mcpplibs.mwrap.libarchive;`](modules/libarchive/src/libarchive.cppm) | [3.8.7](https://github.com/libarchive/libarchive) |
| LZ4 | `lz4` | 极快的压缩，块格式与帧格式 | [`import mcpplibs.mwrap.lz4;`](modules/lz4/src/lz4.cppm) | [1.10.0](https://github.com/lz4/lz4) |

</details>

<details>
<summary>加密与哈希 · 3</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| OpenSSL |  | TLS 与通用密码学 | [`import mcpplibs.mwrap.openssl;`](https://github.com/mcpplibs/openssl-m/blob/mwrap-3.5.9/src/openssl.cppm) | [3.5.9](https://github.com/openssl/openssl) |
| Mbed TLS | `mbedtls` | 面向嵌入式的轻量 TLS 与密码学 | [`import mcpplibs.mwrap.mbedtls;`](modules/mbedtls/src/mbedtls.cppm) | [3.6.8](https://github.com/Mbed-TLS/mbedtls) |
| xxHash | `xxhash` | 极快的非加密哈希 | [`import mcpplibs.mwrap.xxhash;`](modules/xxhash/src/xxhash.cppm) | [0.8.3](https://github.com/Cyan4973/xxHash) |

</details>

<details>
<summary>文本与字体 · 6</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| FreeType | `freetype` | 字体加载与字形光栅化 | [`import mcpplibs.mwrap.freetype;`](modules/freetype/src/freetype.cppm) | [2.13.3](https://gitlab.freedesktop.org/freetype/freetype) |
| HarfBuzz | `harfbuzz` | 适用于各种文字的文本整形 | [`import mcpplibs.mwrap.harfbuzz;`](modules/harfbuzz/src/harfbuzz.cppm) | [14.3.0](https://github.com/harfbuzz/harfbuzz) |
| GNU FriBidi | `fribidi` | Unicode 双向文本算法 | [`import mcpplibs.mwrap.fribidi;`](modules/fribidi/src/fribidi.cppm) | [1.0.16](https://github.com/fribidi/fribidi) |
| SheenBidi | `sheenbidi` | 快速的 Unicode 双向文本算法 | [`import mcpplibs.mwrap.sheenbidi;`](modules/sheenbidi/src/sheenbidi.cppm) | [3.0.0](https://github.com/Tehreer/SheenBidi) |
| MD4C |  | CommonMark 与 GFM Markdown 解析 | [`import mcpplibs.mwrap.md4c;`](https://github.com/mcpplibs/md4c-m/blob/mwrap-0.5.3.1/src/md4c.cppm) | [0.5.3](https://github.com/mity/md4c) |
| utf8proc | `utf8proc` | UTF-8 的 Unicode 规范化、大小写折叠与字素 | [`import mcpplibs.mwrap.utf8proc;`](modules/utf8proc/src/utf8proc.cppm) | [2.10.0](https://github.com/JuliaStrings/utf8proc) |

</details>

<details>
<summary>图像 · 6</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| libpng | `libpng` | 读写 PNG 图像 | [`import mcpplibs.mwrap.libpng;`](modules/libpng/src/libpng.cppm) | [1.6.43](https://github.com/pnggroup/libpng) |
| libjpeg-turbo |  | SIMD 加速的 JPEG 编解码 | [`import mcpplibs.mwrap.libjpeg_turbo;`](https://github.com/mcpplibs/libjpeg-turbo-m/blob/mwrap-3.2.1/src/libjpeg_turbo.cppm) | [3.2.1](https://github.com/libjpeg-turbo/libjpeg-turbo) |
| libwebp | `libwebp` | WebP 图像编解码 | [`import mcpplibs.mwrap.libwebp;`](modules/libwebp/src/libwebp.cppm) | [1.5.0](https://github.com/webmproject/libwebp) |
| Wuffs | `wuffs` | 内存安全的图像与压缩数据解码器 | [`import mcpplibs.mwrap.wuffs;`](modules/wuffs/src/wuffs.cppm) | [0.3.6](https://github.com/google/wuffs) |
| Basis Universal |  | 超压缩 GPU 纹理（KTX2、.basis） | [`import mcpplibs.mwrap.basis_universal;`](https://github.com/mcpplibs/basis-universal-m/blob/mwrap-2.50.1/src/basis_universal.cppm) | [2.50](https://github.com/BinomialLLC/basis_universal) |
| OpenCV |  | 计算机视觉与图像处理 | [`import mcpplibs.mwrap.opencv;`](https://github.com/mcpplibs/opencv-m/blob/mwrap-5.0.0.1/src/opencv.cppm) | [5.0.0](https://github.com/opencv/opencv) |

</details>

<details>
<summary>音频与视频 · 5</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| FFmpeg |  | 音视频编解码与封装 | [`import mcpplibs.mwrap.ffmpeg;`](https://github.com/mcpplibs/ffmpeg-m/blob/mwrap-8.1.2.1/src/ffmpeg.cppm) | [8.1.2](https://ffmpeg.org/) |
| libvpx | `libvpx` | VP8 与 VP9 视频编解码 | [`import mcpplibs.mwrap.libvpx;`](modules/libvpx/src/libvpx.cppm) | [1.17.0](https://github.com/webmproject/libvpx) |
| Opus | `opus` | Opus 语音与音频编解码 | [`import mcpplibs.mwrap.opus;`](modules/opus/src/opus.cppm) | [1.6.1](https://github.com/xiph/opus) |
| miniaudio | `miniaudio` | 单库实现音频播放、录制与解码 | [`import mcpplibs.mwrap.miniaudio;`](modules/miniaudio/src/miniaudio.cppm) | [0.11.25](https://github.com/mackron/miniaudio) |
| dr_libs | `dr_libs` | WAV、FLAC、MP3 单文件解码器 | [`import mcpplibs.mwrap.dr_libs;`](modules/dr_libs/src/dr_libs.cppm) | [2026.03.03](https://github.com/mackron/dr_libs) |

</details>

<details>
<summary>脚本与语言绑定 · 4</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| Lua | `lua` | 可嵌入的 Lua 语言 | [`import mcpplibs.mwrap.lua;`](modules/lua/src/lua.cppm) | [5.4.7](https://www.lua.org/) |
| QuickJS-ng | `quickjs_ng` | 小巧的可嵌入 JavaScript 引擎 | [`import mcpplibs.mwrap.quickjs_ng;`](modules/quickjs_ng/src/quickjs_ng.cppm) | [0.17.0](https://github.com/quickjs-ng/quickjs) |
| PocketPy | `pocketpy` | 轻量的可嵌入 Python 解释器 | [`import mcpplibs.mwrap.pocketpy;`](modules/pocketpy/src/pocketpy.cppm) | [2.2.0](https://github.com/pocketpy/pocketpy) |
| nanobind |  | 小巧高效的 C++ Python 绑定 | [`import mcpplibs.mwrap.nanobind;`](https://github.com/mcpplibs/nanobind-m/blob/mwrap-3.1.0/src/nanobind.cppm) | [3.1.0](https://github.com/wjakob/nanobind) |

</details>

<details>
<summary>序列化与 RPC · 3</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| Protocol Buffers |  | Protocol Buffers 序列化 | [`import mcpplibs.mwrap.protobuf;`](https://github.com/mcpplibs/protobuf-m/blob/mwrap-35.1/src/protobuf.cppm) | [35.1](https://github.com/protocolbuffers/protobuf) |
| gRPC |  | 基于 HTTP/2 与 Protocol Buffers 的 RPC | [`import mcpplibs.mwrap.grpc;`](https://github.com/mcpplibs/grpc-m/blob/mwrap-1.83.0.1/src/grpc.cppm) | [1.83.0](https://github.com/grpc/grpc) |
| cJSON | `cjson` | 超轻量的 JSON 解析与输出 | [`import mcpplibs.mwrap.cjson;`](modules/cjson/src/cjson.cppm) | [1.7.19](https://github.com/DaveGamble/cJSON) |

</details>

<details>
<summary>数据库 · 1</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| SQLite | `sqlite3` | 嵌入式 SQL 数据库引擎 | [`import mcpplibs.mwrap.sqlite3;`](modules/sqlite3/src/sqlite3.cppm) | [3.45.3](https://sqlite.org/) |

</details>

<details>
<summary>基础库与运行时 · 5</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| C standard library | `libc` | 目标平台提供的 ISO C17 标准库 | [`import mcpplibs.mwrap.libc;`](modules/libc/src/libc.cppm) | [ISO C17](https://www.iso.org/standard/74528.html) |
| Abseil | `abseil` | Google 的 C++ 基础库 | [`import mcpplibs.mwrap.abseil;`](modules/abseil/src/abseil.cppm) | [20250512.1](https://github.com/abseil/abseil-cpp) |
| Boost |  | 经同行评审的可移植 C++ 库 | [`import mcpplibs.mwrap.boost;`](https://github.com/mcpplibs/boost-m/blob/mwrap-1.92.0/src/boost.cppm) | [1.92.0](https://www.boost.org/) |
| mimalloc | `mimalloc` | 紧凑高效的通用内存分配器 | [`import mcpplibs.mwrap.mimalloc;`](modules/mimalloc/src/mimalloc.cppm) | [3.6.1](https://github.com/microsoft/mimalloc) |
| moodycamel::ConcurrentQueue | `concurrentqueue` | 快速的无锁多生产者多消费者队列 | [`import mcpplibs.mwrap.concurrentqueue;`](modules/concurrentqueue/src/concurrentqueue.cppm) | [1.0.5](https://github.com/cameron314/concurrentqueue) |

</details>

<details>
<summary>几何、物理与动画 · 7</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| Box2D | `box2d` | 二维刚体物理 | [`import mcpplibs.mwrap.box2d;`](modules/box2d/src/box2d.cppm) | [3.2.0](https://github.com/erincatto/box2d) |
| Jolt Physics |  | 多线程三维刚体物理 | [`import mcpplibs.mwrap.jolt;`](https://github.com/mcpplibs/jolt-m/blob/mwrap-5.6.0/src/jolt.cppm) | [5.6.0](https://github.com/jrouwe/JoltPhysics) |
| Manifold |  | 稳健的网格布尔运算 | [`import mcpplibs.mwrap.manifold;`](https://github.com/mcpplibs/manifold-m/blob/mwrap-3.5.5.1/src/manifold.cppm) | [3.5.5](https://github.com/elalish/manifold) |
| meshoptimizer |  | 面向 GPU 渲染的网格优化 | [`import mcpplibs.mwrap.meshoptimizer;`](https://github.com/mcpplibs/meshoptimizer-m/blob/mwrap-1.3.1/src/meshoptimizer.cppm) | [1.3](https://github.com/zeux/meshoptimizer) |
| cgltf |  | 单文件 glTF 2.0 读写 | [`import mcpplibs.mwrap.cgltf;`](https://github.com/mcpplibs/cgltf-m/blob/mwrap-1.15/src/cgltf.cppm) | [1.15](https://github.com/jkuhlmann/cgltf) |
| Recast & Detour |  | 导航网格与寻路 | [`import mcpplibs.mwrap.recastnavigation;`](https://github.com/mcpplibs/recastnavigation-m/blob/mwrap-1.6.0.2/src/recastnavigation.cppm) | [1.6.0](https://github.com/recastnavigation/recastnavigation) |
| Animation Compression Library |  | 动画片段压缩 | [`import mcpplibs.mwrap.acl;`](https://github.com/mcpplibs/acl-m/blob/mwrap-2.1.0/src/acl.cppm) | [2.1.0](https://github.com/nfrechette/acl) |

</details>

<details>
<summary>图形界面与平台 · 5</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| SDL 3 |  | 跨平台的窗口、输入、音频与图形 | [`import mcpplibs.mwrap.sdl3;`](https://github.com/mcpplibs/sdl3-m/blob/mwrap-3.4.18.1/src/sdl3.cppm) | [3.4.18](https://github.com/libsdl-org/SDL) |
| Dear ImGui | `imgui` | 即时模式 GUI | [`import mcpplibs.mwrap.imgui;`](modules/imgui/src/imgui.cppm) | [1.92.8](https://github.com/ocornut/imgui) |
| Slint | `slint` | 声明式原生 GUI 工具包 | [`import mcpplibs.mwrap.slint;`](https://github.com/mcpplibs/slint-m/blob/mwrap-1.19.0.3/src/slint.cppm) | [1.19.0](https://github.com/slint-ui/slint) |
| AccessKit | `accesskit` | 跨平台 UI 无障碍 | [`import mcpplibs.mwrap.accesskit;`](modules/accesskit/src/accesskit.cppm) | [0.23.1](https://github.com/AccessKit/accesskit-c) |
| godot-cpp | `godot_cpp` | Godot GDExtension 的 C++ 绑定 | [`import mcpplibs.mwrap.godot_cpp;`](modules/godot_cpp/src/godot_cpp.cppm) | [10.0.0](https://github.com/godotengine/godot-cpp) |

</details>

<details>
<summary>AI 推理 · 2</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| ONNX Runtime |  | ONNX 模型推理 | [`import mcpplibs.mwrap.onnxruntime;`](https://github.com/mcpplibs/onnxruntime-m/blob/mwrap-1.25.1.1/src/onnxruntime.cppm) | [1.25.1](https://github.com/microsoft/onnxruntime) |
| llama.cpp | `llamacpp` | C/C++ 大语言模型推理 | [`import mcpplibs.mwrap.llamacpp;`](https://github.com/mcpplibs/llama.cpp-m/blob/mwrap-b10069.2/src/llamacpp.cppm) | [b10069](https://github.com/ggml-org/llama.cpp) |

</details>

<!-- libraries:end -->

## 贡献

一个 PR 加一个库：[docs/zh/contributing.md](docs/zh/contributing.md) 是新写内置封装（`tools/new_lib.py`）、从原仓库迁入已有
封装（`tools/migrate_repo.py`，个人的 `<owner>.mwrap.<lib>` 也这样加入）和接入复杂的独立仓库库的流程。收录哪些库、集合如何定版本：[docs/zh/collection.md](docs/zh/collection.md)。
CI 只测试改动涉及的库，手动触发时测试全部。

- [mwrap 规范](spec/zh/mwrap.md) · [README 规范](spec/zh/mwrap-readme.md) · [许可规范](spec/zh/mwrap-licensing.md)
- [维护者](docs/maintainers.md) · [加库 skill](.agents/skills/mwrap-add-library/SKILL.md)

## License

封装采用 Apache-2.0（[LICENSE](LICENSE)、[NOTICE](NOTICE)）。上游库保留各自的许可证：内置库的许可证保存在
[upstreams/](upstreams/README.md)，并随程序部署。
