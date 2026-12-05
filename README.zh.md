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

共 52 个库，12 个分类，其中 10 个已是集合的 feature（内置 3 个、官方 6 个、第三方 1 个）；没有标出 `feature` 的库已列入名单，尚未成为 feature。常用的几个：

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| zlib / `zlib` | Deflate 压缩与 gzip/zlib 流 | [`mcpplibs.mwrap.zlib` 1.3.2.1](https://github.com/mcpplibs/zlib-m) | [1.3.2](https://github.com/madler/zlib) |
| Zstandard / `zstd` | 高压缩比的快速压缩 | [`mcpplibs.mwrap.zstd` 1.5.7.1](https://github.com/mcpplibs/zstd-m) | [1.5.7](https://github.com/facebook/zstd) |
| LZ4 / `lz4` | 极快的压缩，块格式与帧格式 | [内置](modules/lz4) | [1.10.0](https://github.com/lz4/lz4) |
| Lua / `lua` | 可嵌入的 Lua 语言 | [`mcpplibs.mwrap.lua` 5.4.7.1](https://github.com/mcpplibs/lua-m) | [5.4.7](https://www.lua.org/) |
| cJSON / `cjson` | 超轻量的 JSON 解析与输出 | [内置](modules/cjson) | [1.7.19](https://github.com/DaveGamble/cJSON) |
| SQLite / `sqlite3` | 嵌入式 SQL 数据库引擎 | [`sunrisepeak.mwrap.sqlite3` 3.45.3](https://github.com/Sunrisepeak/sqlite3-m) · 第三方 | [3.45.3](https://sqlite.org/) |

<details>
<summary>压缩 · 5</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| zlib / `zlib` | Deflate 压缩与 gzip/zlib 流 | [`mcpplibs.mwrap.zlib` 1.3.2.1](https://github.com/mcpplibs/zlib-m) | [1.3.2](https://github.com/madler/zlib) |
| Zstandard / `zstd` | 高压缩比的快速压缩 | [`mcpplibs.mwrap.zstd` 1.5.7.1](https://github.com/mcpplibs/zstd-m) | [1.5.7](https://github.com/facebook/zstd) |
| XZ Utils (liblzma) | LZMA2 压缩（.xz、.lzma） | [`mcpplibs.mwrap.xz` 5.8.3.2](https://github.com/mcpplibs/xz-m) | [5.8.3](https://github.com/tukaani-project/xz) |
| libarchive | 读写 tar、zip、7z 等归档格式 | [`mcpplibs.mwrap.libarchive` 3.8.7.1](https://github.com/mcpplibs/libarchive-m) | [3.8.7](https://github.com/libarchive/libarchive) |
| LZ4 / `lz4` | 极快的压缩，块格式与帧格式 | [内置](modules/lz4) | [1.10.0](https://github.com/lz4/lz4) |

</details>

<details>
<summary>加密与哈希 · 3</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| OpenSSL | TLS 与通用密码学 | [`mcpplibs.mwrap.openssl` 3.5.9](https://github.com/mcpplibs/openssl-m) | [3.5.9](https://github.com/openssl/openssl) |
| Mbed TLS | 面向嵌入式的轻量 TLS 与密码学 | [`mcpplibs.mwrap.mbedtls` 3.6.8.1](https://github.com/mcpplibs/mbedtls-m) | [3.6.8](https://github.com/Mbed-TLS/mbedtls) |
| xxHash | 极快的非加密哈希 | [`mcpplibs.mwrap.xxhash` 0.8.3.1](https://github.com/mcpplibs/xxhash-m) | [0.8.3](https://github.com/Cyan4973/xxHash) |

</details>

<details>
<summary>文本与字体 · 6</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| FreeType | 字体加载与字形光栅化 | [`mcpplibs.mwrap.freetype` 2.13.3.1](https://github.com/mcpplibs/freetype-m) | [2.13.3](https://gitlab.freedesktop.org/freetype/freetype) |
| HarfBuzz | 适用于各种文字的文本整形 | [`mcpplibs.mwrap.harfbuzz` 14.3.0.1](https://github.com/mcpplibs/harfbuzz-m) | [14.3.0](https://github.com/harfbuzz/harfbuzz) |
| GNU FriBidi | Unicode 双向文本算法 | [`mcpplibs.mwrap.fribidi` 1.0.16.1](https://github.com/mcpplibs/fribidi-m) | [1.0.16](https://github.com/fribidi/fribidi) |
| SheenBidi | 快速的 Unicode 双向文本算法 | [`mcpplibs.mwrap.sheenbidi` 3.0.0.1](https://github.com/mcpplibs/sheenbidi-m) | [3.0.0](https://github.com/Tehreer/SheenBidi) |
| MD4C | CommonMark 与 GFM Markdown 解析 | [`mcpplibs.mwrap.md4c` 0.5.3.1](https://github.com/mcpplibs/md4c-m) | [0.5.3](https://github.com/mity/md4c) |
| utf8proc / `utf8proc` | UTF-8 的 Unicode 规范化、大小写折叠与字素 | [内置](modules/utf8proc) | [2.10.0](https://github.com/JuliaStrings/utf8proc) |

</details>

<details>
<summary>图像 · 6</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| libpng | 读写 PNG 图像 | [`mcpplibs.mwrap.libpng` 1.6.43.1](https://github.com/mcpplibs/libpng-m) | [1.6.43](https://github.com/pnggroup/libpng) |
| libjpeg-turbo | SIMD 加速的 JPEG 编解码 | [`mcpplibs.mwrap.libjpeg_turbo` 3.2.1](https://github.com/mcpplibs/libjpeg-turbo-m) | [3.2.1](https://github.com/libjpeg-turbo/libjpeg-turbo) |
| libwebp | WebP 图像编解码 | [`mcpplibs.mwrap.libwebp` 1.5.0.1](https://github.com/mcpplibs/libwebp-m) | [1.5.0](https://github.com/webmproject/libwebp) |
| Wuffs | 内存安全的图像与压缩数据解码器 | [`mcpplibs.mwrap.wuffs` 0.3.6](https://github.com/mcpplibs/wuffs-m) | [0.3.6](https://github.com/google/wuffs) |
| Basis Universal | 超压缩 GPU 纹理（KTX2、.basis） | [`mcpplibs.mwrap.basis_universal` 2.50.1](https://github.com/mcpplibs/basis-universal-m) | [2.50](https://github.com/BinomialLLC/basis_universal) |
| OpenCV | 计算机视觉与图像处理 | [`mcpplibs.mwrap.opencv` 5.0.0.1](https://github.com/mcpplibs/opencv-m) | [5.0.0](https://github.com/opencv/opencv) |

</details>

<details>
<summary>音频与视频 · 5</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| FFmpeg | 音视频编解码与封装 | [`mcpplibs.mwrap.ffmpeg` 8.1.2.1](https://github.com/mcpplibs/ffmpeg-m) | [8.1.2](https://ffmpeg.org/) |
| libvpx | VP8 与 VP9 视频编解码 | [`mcpplibs.mwrap.libvpx` 1.17.0.1](https://github.com/mcpplibs/libvpx-m) | [1.17.0](https://github.com/webmproject/libvpx) |
| Opus | Opus 语音与音频编解码 | [`mcpplibs.mwrap.opus` 1.6.1.1](https://github.com/mcpplibs/opus-m) | [1.6.1](https://github.com/xiph/opus) |
| miniaudio | 单库实现音频播放、录制与解码 | [`mcpplibs.mwrap.miniaudio` 0.11.25.1](https://github.com/mcpplibs/miniaudio-m) | [0.11.25](https://github.com/mackron/miniaudio) |
| dr_libs | WAV、FLAC、MP3 单文件解码器 | [`mcpplibs.mwrap.dr_libs` 2026.03.03.1](https://github.com/mcpplibs/dr_libs-m) | [2026.03.03](https://github.com/mackron/dr_libs) |

</details>

<details>
<summary>脚本与语言绑定 · 4</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| Lua / `lua` | 可嵌入的 Lua 语言 | [`mcpplibs.mwrap.lua` 5.4.7.1](https://github.com/mcpplibs/lua-m) | [5.4.7](https://www.lua.org/) |
| QuickJS-ng | 小巧的可嵌入 JavaScript 引擎 | [`mcpplibs.mwrap.quickjs_ng` 0.17.0.1](https://github.com/mcpplibs/quickjs-ng-m) | [0.17.0](https://github.com/quickjs-ng/quickjs) |
| PocketPy | 轻量的可嵌入 Python 解释器 | [`mcpplibs.mwrap.pocketpy` 2.2.0.1](https://github.com/mcpplibs/pocketpy-m) | [2.2.0](https://github.com/pocketpy/pocketpy) |
| nanobind | 小巧高效的 C++ Python 绑定 | [`mcpplibs.mwrap.nanobind` 3.1.0](https://github.com/mcpplibs/nanobind-m) | [3.1.0](https://github.com/wjakob/nanobind) |

</details>

<details>
<summary>序列化与 RPC · 3</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| Protocol Buffers | Protocol Buffers 序列化 | [`mcpplibs.mwrap.protobuf` 35.1](https://github.com/mcpplibs/protobuf-m) | [35.1](https://github.com/protocolbuffers/protobuf) |
| gRPC | 基于 HTTP/2 与 Protocol Buffers 的 RPC | [`mcpplibs.mwrap.grpc` 1.83.0.1](https://github.com/mcpplibs/grpc-m) | [1.83.0](https://github.com/grpc/grpc) |
| cJSON / `cjson` | 超轻量的 JSON 解析与输出 | [内置](modules/cjson) | [1.7.19](https://github.com/DaveGamble/cJSON) |

</details>

<details>
<summary>数据库 · 1</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| SQLite / `sqlite3` | 嵌入式 SQL 数据库引擎 | [`sunrisepeak.mwrap.sqlite3` 3.45.3](https://github.com/Sunrisepeak/sqlite3-m) · 第三方 | [3.45.3](https://sqlite.org/) |

</details>

<details>
<summary>基础库与运行时 · 5</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| C standard library | 目标平台提供的 ISO C17 标准库 | [`mcpplibs.mwrap.libc` 17.0.0.1](https://github.com/mcpplibs/libc-m) | [ISO C17](https://www.iso.org/standard/74528.html) |
| Abseil | Google 的 C++ 基础库 | [`mcpplibs.mwrap.abseil` 20250512.1](https://github.com/mcpplibs/abseil-m) | [20250512.1](https://github.com/abseil/abseil-cpp) |
| Boost | 经同行评审的可移植 C++ 库 | [`mcpplibs.mwrap.boost` 1.92.0](https://github.com/mcpplibs/boost-m) | [1.92.0](https://www.boost.org/) |
| mimalloc | 紧凑高效的通用内存分配器 | [`mcpplibs.mwrap.mimalloc` 3.6.1.1](https://github.com/mcpplibs/mimalloc-m) | [3.6.1](https://github.com/microsoft/mimalloc) |
| moodycamel::ConcurrentQueue | 快速的无锁多生产者多消费者队列 | [`mcpplibs.mwrap.concurrentqueue` 1.0.5.1](https://github.com/mcpplibs/concurrentqueue-m) | [1.0.5](https://github.com/cameron314/concurrentqueue) |

</details>

<details>
<summary>几何、物理与动画 · 7</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| Box2D | 二维刚体物理 | [`mcpplibs.mwrap.box2d` 3.2.0.1](https://github.com/mcpplibs/box2d-m) | [3.2.0](https://github.com/erincatto/box2d) |
| Jolt Physics | 多线程三维刚体物理 | [`mcpplibs.mwrap.jolt` 5.6.0](https://github.com/mcpplibs/jolt-m) | [5.6.0](https://github.com/jrouwe/JoltPhysics) |
| Manifold | 稳健的网格布尔运算 | [`mcpplibs.mwrap.manifold` 3.5.5.1](https://github.com/mcpplibs/manifold-m) | [3.5.5](https://github.com/elalish/manifold) |
| meshoptimizer | 面向 GPU 渲染的网格优化 | [`mcpplibs.mwrap.meshoptimizer` 1.3.1](https://github.com/mcpplibs/meshoptimizer-m) | [1.3](https://github.com/zeux/meshoptimizer) |
| cgltf | 单文件 glTF 2.0 读写 | [`mcpplibs.mwrap.cgltf` 1.15](https://github.com/mcpplibs/cgltf-m) | [1.15](https://github.com/jkuhlmann/cgltf) |
| Recast & Detour | 导航网格与寻路 | [`mcpplibs.mwrap.recastnavigation` 1.6.0.2](https://github.com/mcpplibs/recastnavigation-m) | [1.6.0](https://github.com/recastnavigation/recastnavigation) |
| Animation Compression Library | 动画片段压缩 | [`mcpplibs.mwrap.acl` 2.1.0](https://github.com/mcpplibs/acl-m) | [2.1.0](https://github.com/nfrechette/acl) |

</details>

<details>
<summary>图形界面与平台 · 5</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| SDL 3 | 跨平台的窗口、输入、音频与图形 | [`mcpplibs.mwrap.sdl3` 3.4.18.1](https://github.com/mcpplibs/sdl3-m) | [3.4.18](https://github.com/libsdl-org/SDL) |
| Dear ImGui | 即时模式 GUI | [`mcpplibs.mwrap.imgui` 1.92.8.1](https://github.com/mcpplibs/imgui-m) | [1.92.8](https://github.com/ocornut/imgui) |
| Slint / `slint` | 声明式原生 GUI 工具包 | [`mcpplibs.mwrap.slint` 1.19.0.3](https://github.com/mcpplibs/slint-m) | [1.19.0](https://github.com/slint-ui/slint) |
| AccessKit | 跨平台 UI 无障碍 | [`mcpplibs.mwrap.accesskit` 0.23.1.1](https://github.com/mcpplibs/accesskit-m) | [0.23.1](https://github.com/AccessKit/accesskit-c) |
| godot-cpp / `godot_cpp` | Godot GDExtension 的 C++ 绑定 | [`mcpplibs.mwrap.godot_cpp` 10.0.0.1](https://github.com/mcpplibs/godot-cpp-m) | [10.0.0](https://github.com/godotengine/godot-cpp) |

</details>

<details>
<summary>AI 推理 · 2</summary>

| 库 / `feature` | 简介 | mwrap | 上游 |
|---|---|---|---|
| ONNX Runtime | ONNX 模型推理 | [`mcpplibs.mwrap.onnxruntime` 1.25.1.1](https://github.com/mcpplibs/onnxruntime-m) | [1.25.1](https://github.com/microsoft/onnxruntime) |
| llama.cpp / `llamacpp` | C/C++ 大语言模型推理 | [`mcpplibs.mwrap.llamacpp` b10069.2](https://github.com/mcpplibs/llama.cpp-m) | [b10069](https://github.com/ggml-org/llama.cpp) |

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
