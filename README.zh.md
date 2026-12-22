> [!TIP]
> **千库计划 · The Thousand Libraries Plan：1000+ 个知名 C 和 C++ 库的 C++23 模块封装。** 欢迎开发者用 agent 的闲置额度参与：
> 周额度快要重置、用不完的时候，让 agent 按[加库 skill](.agents/skills/mwrap-add-library/SKILL.md)，
> 把一个知名库按[仓库规范](docs/zh/contributing.md#千库计划)准备成 PR；mcpp-index 里没有它的 `compat.<lib>` 时，描述符写在同一个 PR 里。
> 一个库一个 PR，提交之前你要把全部内容读一遍，无论谁写的。

# mwrap

> `import mcpplibs.mwrap` — 从 `#include` 到 `import`：知名 C 和 C++ 库的 C++23 模块（zlib、SQLite、Lua、libpng、Dear ImGui 等）。

[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)
[![mcpp-community](https://img.shields.io/badge/mcpp--community-mwrap-blue)](https://github.com/mcpp-community)
[![CI](https://github.com/mcpplibs/mwrap/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/mcpplibs/mwrap/actions/workflows/ci.yml)

[English](README.md) · **简体中文** · [规范](spec/zh/mwrap.md) · [设计方案](.agents/docs/2026-12-06-mwrap-design.md) · [mcpp](https://github.com/mcpp-community/mcpp) · [Index](https://github.com/mcpplibs/mcpp-index)

每个库是同一个包的一个 feature。开启后，`import mcpplibs.mwrap.zlib;` 替代 `#include <zlib.h>`：封装把库自己的头文件放进 C++23 模块，
上游的名字全部不变，所以库自己的文档仍然适用。默认一个库都不开，`import mcpplibs.mwrap;` 会引入所有已开启 feature 的库。
大多数封装内置在本仓库，在 Linux、macOS、Windows 上用 GCC 和 Clang 测试；复杂的库（opencv、ffmpeg 等）保持独立仓库、在那里维护，这里的 feature 只转发依赖。

## 快速开始

```toml
[dependencies]
mcpplibs.mwrap = { version = "2026.12.22.1", features = ["zlib", "lz4", "cjson"] }
```

```cpp
import mcpplibs.mwrap;               // every library whose feature is on
// or one by one: with several libraries on, this keeps their names apart
// import mcpplibs.mwrap.zlib;
// import mcpplibs.mwrap.lz4;
```

<details open>
<summary>用 Agent 了解或使用</summary>

mcpp 会打印集合写给 agent 的 sheet（`[package] agent_skill_doc`，需要 mcpp 2026.12.6.1 或更新）。

```text
Run `mcpp info mcpplibs.mwrap --agent-skill-doc` to learn mwrap, then look at the project in the
current directory. Tell me what mwrap can do for it (libraries, features, templates), and ask what
I want to know or do before you change anything.
```

</details>

<details>
<summary>Template</summary>

每个库都有可运行的 template（`templates/<lib>*`），`quickstart`（cJSON 与 LZ4）是默认的。

```sh
mcpp new app --template mcpplibs.mwrap@2026.12.22.1            # the default template
mcpp new app --template mcpplibs.mwrap@2026.12.22.1:zlib       # a library's template
mcpp new --list-templates mcpplibs.mwrap@2026.12.22.1
```

</details>

<details>
<summary>独立仓库的库 · 旧包</summary>

- 复杂的库（opencv、ffmpeg、boost 等）保持独立仓库（`mcpplibs/<lib>-m`），在那里维护，不内置：feature 只转发这个包，
  由每个版本的集合锁定一个发布（`features = ["opencv"]`，再 `import mcpplibs.mwrap.opencv;`；[modules/opencv](modules/opencv/README.md)）。
  `mcpp info <包> --agent-skill-doc` 会打印它自己的 sheet；要用另一个发布，或这个包自己的 feature，就直接依赖这个包。
- 原来有独立仓库的内置库（zlib-m、lua-m 等）已迁入这里，已发布的包仍可安装；同一个库，程序用旧包或用 feature，二选一。

</details>

## 工作原理

<details open>
<summary>架构与原理</summary>

**使用：用 feature 打开库。** 程序依赖一个包，按名字打开要用的库；没打开的 feature 没有任何开销：它的模块不会被构建，对应的 `compat.*` 包也不会被下载。

```mermaid
flowchart LR
  subgraph USE["① 你的项目"]
    direction TB
    M["mcpp.toml<br/>features = [zlib, lz4]"]:::user
    C["import mcpplibs.mwrap;<br/>或 import mcpplibs.mwrap.zlib;"]:::user
  end
  subgraph MW["② mwrap：一个包，每个库一个 feature"]
    direction TB
    F["打开 feature → MCPP_FEATURE_ZLIB"]:::feat
    U["总模块 mcpplibs.mwrap<br/>重新导出每个已打开的 feature"]:::feat
    L["modules/‹lib›/src/*.cppm<br/>mcpplibs.mwrap.zlib · .lz4 · …"]:::mod
    H["include/mwrap/‹lib›/macros.hpp"]:::macro
  end
  subgraph PR["③ 提供者"]
    direction TB
    P["compat.‹lib› package<br/>上游归档 + SHA-256"]:::prov
    UP["上游头文件和源码<br/>原样不动"]:::prov
  end
  M --> F
  F --> U --> L
  F -->|"feature 依赖"| P --> UP
  L -->|"全局模块片段"| UP
  C --> U
  C -.->|"函数式宏"| H
  classDef user fill:#2563eb,stroke:#1e40af,color:#fff
  classDef feat fill:#7c3aed,stroke:#5b21b6,color:#fff
  classDef mod fill:#0d9488,stroke:#115e59,color:#fff
  classDef macro fill:#ea580c,stroke:#9a3412,color:#fff
  classDef prov fill:#475569,stroke:#1e293b,color:#fff
```

**封装：模块罩在上游头文件上，宏放在旁边。** 上游头文件留在全局模块片段里，用 `export using` 原样重新导出它的名字，所以库自己的文档仍然适用。具名模块不能导出宏：常量和类型映射到 `macros::`，函数式宏留在头文件里（库里有才需要）。

```mermaid
flowchart TB
  UH["zlib.h"]:::prov
  G["名字<br/>export using"]:::mod
  K["常量、类型<br/>macros::"]:::macro
  X["函数式宏<br/>macros.hpp<br/>可选"]:::macroOpt
  YOU["import mcpplibs.mwrap.zlib"]:::user
  UH --> G --> YOU
  UH --> K --> YOU
  UH -.-> X -.-> YOU
  classDef user fill:#2563eb,stroke:#1e40af,color:#fff
  classDef feat fill:#7c3aed,stroke:#5b21b6,color:#fff
  classDef mod fill:#0d9488,stroke:#115e59,color:#fff
  classDef macro fill:#ea580c,stroke:#9a3412,color:#fff
  classDef macroOpt fill:#ea580c,stroke:#9a3412,color:#fff,stroke-dasharray:5 3
  classDef prov fill:#475569,stroke:#1e293b,color:#fff
  classDef human fill:#16a34a,stroke:#166534,color:#fff
```

**制作：Clang 读，agent 写，Clang 查，人验收。** 草稿从头文件生成；AI agent（或人）补全并写测试和模板；导出审计再用 Clang 读一遍头文件，有公开名字没有归宿就失败。PR 由人确认后，才轮到 code owner 合入。

```mermaid
flowchart LR
  A["上游库<br/>头文件 + 发布归档"]:::prov
  S["surface.py skeleton<br/>Clang：预处理器（C）、AST（C++）"]:::tool
  D["草稿<br/>‹lib›.cppm · macros.cppm"]:::mod
  AI["AI agent<br/>审草稿 · 补缺口 · 测试 · 模板"]:::ai
  K["导出审计：surface.py check<br/>每个公开名字：已导出、已映射、<br/>已保留，或写明原因跳过"]:::tool
  CI["四个 leg 的 CI<br/>GCC · Clang · macOS · Windows<br/>只测改动涉及的库"]:::ci
  P["人读完<br/>ai → ai-and-human，code owner，合入"]:::human
  A --> S --> D --> AI --> K --> CI --> P
  K -.->|"缺名字"| AI
  classDef prov fill:#475569,stroke:#1e293b,color:#fff
  classDef tool fill:#2563eb,stroke:#1e40af,color:#fff
  classDef mod fill:#0d9488,stroke:#115e59,color:#fff
  classDef ai fill:#7c3aed,stroke:#5b21b6,color:#fff
  classDef ci fill:#ea580c,stroke:#9a3412,color:#fff
  classDef human fill:#16a34a,stroke:#166534,color:#fff
```

</details>

## 库

<!-- libraries:begin (tools/gen_readme.py writes this block from catalog.toml) -->

共 74 个库，22 个分类：内置 61 个，独立仓库 13 个（复杂的封装，各自在独立仓库维护：feature 只转发依赖，版本随本版本的集合锁定）。模块名链接到其代码。

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| cJSON | `cjson` | 超轻量的 JSON 解析与输出 | [`import mcpplibs.mwrap.cjson;`](modules/cjson/src/cjson.cppm) | [1.7.19](https://github.com/DaveGamble/cJSON) |
| Dear ImGui | `imgui` | 即时模式 GUI | [`import mcpplibs.mwrap.imgui;`](modules/imgui/src/imgui.cppm) | [1.92.8](https://github.com/ocornut/imgui) |
| libpng | `libpng` | 读写 PNG 图像 | [`import mcpplibs.mwrap.libpng;`](modules/libpng/src/libpng.cppm) | [1.6.43](https://github.com/pnggroup/libpng) |
| Lua | `lua` | 可嵌入的 Lua 语言 | [`import mcpplibs.mwrap.lua;`](modules/lua/src/lua.cppm) | [5.4.7](https://www.lua.org/) |
| SQLite | `sqlite3` | 嵌入式 SQL 数据库引擎 | [`import mcpplibs.mwrap.sqlite3;`](modules/sqlite3/src/sqlite3.cppm) | [3.45.3](https://sqlite.org/) |
| zlib | `zlib` | Deflate 压缩与 gzip/zlib 流 | [`import mcpplibs.mwrap.zlib;`](modules/zlib/src/zlib.cppm) | [1.3.2](https://github.com/madler/zlib) |

<details>
<summary>3D 图形与 GPU · 1</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| SPIRV-Reflect | `spirv_reflect` | Khronos 官方 SPIR-V 着色器反射库，解析描述符集、绑定与推送常量 | [`import mcpplibs.mwrap.spirv_reflect;`](modules/spirv_reflect/src/spirv_reflect.cppm) | [1.4.357.0](https://github.com/KhronosGroup/SPIRV-Reflect) |

</details>

<details>
<summary>音频与视频 · 5</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| dr_libs | `dr_libs` | WAV、FLAC、MP3 单文件解码器 | [`import mcpplibs.mwrap.dr_libs;`](modules/dr_libs/src/dr_libs.cppm) | [2026.03.03](https://github.com/mackron/dr_libs) |
| FFmpeg | [`ffmpeg`](modules/ffmpeg/README.md) | 音视频编解码与封装 | [`import mcpplibs.mwrap.ffmpeg;`](https://github.com/mcpplibs/ffmpeg-m) | [8.1.2](https://ffmpeg.org/) |
| libvpx | `libvpx` | VP8 与 VP9 视频编解码 | [`import mcpplibs.mwrap.libvpx;`](modules/libvpx/src/libvpx.cppm) | [1.17.0](https://github.com/webmproject/libvpx) |
| miniaudio | `miniaudio` | 单库实现音频播放、录制与解码 | [`import mcpplibs.mwrap.miniaudio;`](modules/miniaudio/src/miniaudio.cppm) | [0.11.25](https://github.com/mackron/miniaudio) |
| Opus | `opus` | Opus 语音与音频编解码 | [`import mcpplibs.mwrap.opus;`](modules/opus/src/opus.cppm) | [1.6.1](https://github.com/xiph/opus) |

</details>

<details>
<summary>基础库与运行时 · 3</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| Abseil | `abseil` | Google 的 C++ 基础库 | [`import mcpplibs.mwrap.abseil;`](modules/abseil/src/abseil.cppm) | [20250512.1](https://github.com/abseil/abseil-cpp) |
| Boost | [`boost`](modules/boost/README.md) | 经同行评审的可移植 C++ 库 | [`import mcpplibs.mwrap.boost;`](https://github.com/mcpplibs/boost-m) | [1.92.0](https://www.boost.org/) |
| C standard library | `libc` | 目标平台提供的 ISO C17 标准库 | [`import mcpplibs.mwrap.libc;`](modules/libc/src/libc.cppm) | [ISO C17](https://www.iso.org/standard/74528.html) |

</details>

<details>
<summary>压缩 · 5</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| libarchive | `libarchive` | 读写 tar、zip、7z 等归档格式 | [`import mcpplibs.mwrap.libarchive;`](modules/libarchive/src/libarchive.cppm) | [3.8.7](https://github.com/libarchive/libarchive) |
| LZ4 | `lz4` | 极快的压缩，块格式与帧格式 | [`import mcpplibs.mwrap.lz4;`](modules/lz4/src/lz4.cppm) | [1.10.0](https://github.com/lz4/lz4) |
| XZ Utils (liblzma) | `xz` | LZMA2 压缩（.xz、.lzma） | [`import mcpplibs.mwrap.xz;`](modules/xz/src/xz.cppm) | [5.8.3](https://github.com/tukaani-project/xz) |
| zlib | `zlib` | Deflate 压缩与 gzip/zlib 流 | [`import mcpplibs.mwrap.zlib;`](modules/zlib/src/zlib.cppm) | [1.3.2](https://github.com/madler/zlib) |
| Zstandard | `zstd` | 高压缩比的快速压缩 | [`import mcpplibs.mwrap.zstd;`](modules/zstd/src/zstd.cppm) | [1.5.7](https://github.com/facebook/zstd) |

</details>

<details>
<summary>计算机视觉 · 1</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| OpenCV | [`opencv`](modules/opencv/README.md) | 计算机视觉与图像处理 | [`import mcpplibs.mwrap.opencv;`](https://github.com/mcpplibs/opencv-m) | [5.0.0](https://github.com/opencv/opencv) |

</details>

<details>
<summary>加密与哈希 · 5</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| libsodium | `libsodium` | 现代、易用的密码学库：Ed25519、X25519、ChaCha20-Poly1305 与 AEGIS、BLAKE2b、Argon2、ML-KEM-768 | [`import mcpplibs.mwrap.libsodium;`](modules/libsodium/src/libsodium.cppm) | [1.0.22](https://libsodium.org) |
| Mbed TLS | `mbedtls` | 面向嵌入式的轻量 TLS 与密码学 | [`import mcpplibs.mwrap.mbedtls;`](modules/mbedtls/src/mbedtls.cppm) | [3.6.8](https://github.com/Mbed-TLS/mbedtls) |
| Noise-C | `noise_c` | Noise 协议框架的 C 实现：握手（XX、IK 等）与加密通道，基于 libsodium | [`import mcpplibs.mwrap.noise_c;`](modules/noise_c/src/noise_c.cppm) | [2023.12.06](https://github.com/rweather/noise-c) |
| OpenSSL | [`openssl`](modules/openssl/README.md) | TLS 与通用密码学 | [`import mcpplibs.mwrap.openssl;`](https://github.com/mcpplibs/openssl-m) | [3.5.9](https://github.com/openssl/openssl) |
| xxHash | `xxhash` | 极快的非加密哈希 | [`import mcpplibs.mwrap.xxhash;`](modules/xxhash/src/xxhash.cppm) | [0.8.3](https://github.com/Cyan4973/xxHash) |

</details>

<details>
<summary>数据处理与分析 · 1</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| rapidcsv | `rapidcsv` | 轻量级单头文件 C++ CSV 解析库，支持按列、行与单元格读写 | [`import mcpplibs.mwrap.rapidcsv;`](modules/rapidcsv/src/rapidcsv.cppm) | [9.07](https://github.com/d99kris/rapidcsv) |

</details>

<details>
<summary>数据库 · 2</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| hiredis | `hiredis` | 极简的 Redis C 客户端，含 RESP2/RESP3 协议解析器与异步核心 | [`import mcpplibs.mwrap.hiredis;`](modules/hiredis/src/hiredis.cppm) | [1.5.1](https://github.com/redis/hiredis) |
| SQLite | `sqlite3` | 嵌入式 SQL 数据库引擎 | [`import mcpplibs.mwrap.sqlite3;`](modules/sqlite3/src/sqlite3.cppm) | [3.45.3](https://sqlite.org/) |

</details>

<details>
<summary>几何、物理与动画 · 10</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| Animation Compression Library | `acl` | 动画片段压缩 | [`import mcpplibs.mwrap.acl;`](modules/acl/src/acl.cppm) | [2.1.0](https://github.com/nfrechette/acl) |
| Box2D | `box2d` | 二维刚体物理 | [`import mcpplibs.mwrap.box2d;`](modules/box2d/src/box2d.cppm) | [3.2.0](https://github.com/erincatto/box2d) |
| cgltf | `cgltf` | 单文件 glTF 2.0 读写 | [`import mcpplibs.mwrap.cgltf;`](modules/cgltf/src/cgltf.cppm) | [1.15](https://github.com/jkuhlmann/cgltf) |
| Clipper2 | `clipper2` | 多边形的布尔运算、偏移、矩形裁剪、闵可夫斯基和与三角化（上游已归档，取其最后一版） | [`import mcpplibs.mwrap.clipper2;`](modules/clipper2/src/clipper2.cppm) | [2.0.1](https://github.com/AngusJohnson/Clipper2) |
| Jolt Physics | [`jolt`](modules/jolt/README.md) | 多线程三维刚体物理 | [`import mcpplibs.mwrap.jolt;`](https://github.com/mcpplibs/jolt-m) | [5.6.0](https://github.com/jrouwe/JoltPhysics) |
| Manifold | `manifold` | 稳健的网格布尔运算 | [`import mcpplibs.mwrap.manifold;`](modules/manifold/src/manifold.cppm) | [3.5.5](https://github.com/elalish/manifold) |
| meshoptimizer | `meshoptimizer` | 面向 GPU 渲染的网格优化 | [`import mcpplibs.mwrap.meshoptimizer;`](modules/meshoptimizer/src/meshoptimizer.cppm) | [1.3](https://github.com/zeux/meshoptimizer) |
| nanoflann | `nanoflann` | k-d 树：任意维度的最近邻与半径搜索，只有头文件 | [`import mcpplibs.mwrap.nanoflann;`](modules/nanoflann/src/nanoflann.cppm) | [2.1.1](https://github.com/jlblancoc/nanoflann) |
| Recast & Detour | `recastnavigation` | 导航网格与寻路 | [`import mcpplibs.mwrap.recastnavigation;`](modules/recastnavigation/src/recastnavigation.cppm) | [1.6.0](https://github.com/recastnavigation/recastnavigation) |
| TinyGLTF | `tinygltf` | 纯 C11 实现的 glTF 2.0 读写库，支持内存池分配与严格校验 | [`import mcpplibs.mwrap.tinygltf;`](modules/tinygltf/src/tinygltf.cppm) | [3.1.0](https://github.com/syoyo/tinygltf) |

</details>

<details>
<summary>图形界面与平台 · 5</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| AccessKit | `accesskit` | 跨平台 UI 无障碍 | [`import mcpplibs.mwrap.accesskit;`](modules/accesskit/src/accesskit.cppm) | [0.23.1](https://github.com/AccessKit/accesskit-c) |
| Dear ImGui | `imgui` | 即时模式 GUI | [`import mcpplibs.mwrap.imgui;`](modules/imgui/src/imgui.cppm) | [1.92.8](https://github.com/ocornut/imgui) |
| godot-cpp | `godot_cpp` | Godot GDExtension 的 C++ 绑定 | [`import mcpplibs.mwrap.godot_cpp;`](modules/godot_cpp/src/godot_cpp.cppm) | [10.0.0](https://github.com/godotengine/godot-cpp) |
| SDL 3 | [`sdl3`](modules/sdl3/README.md) | 跨平台的窗口、输入、音频与图形 | [`import mcpplibs.mwrap.sdl3;`](https://github.com/mcpplibs/sdl3-m) | [3.4.18](https://github.com/libsdl-org/SDL) |
| Slint | [`slint`](modules/slint/README.md) | 声明式原生 GUI 工具包 | [`import mcpplibs.mwrap.slint;`](https://github.com/mcpplibs/slint-m) | [1.19.0](https://github.com/slint-ui/slint) |

</details>

<details>
<summary>图像 · 7</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| Basis Universal | `basis_universal` | 超压缩 GPU 纹理（KTX2、.basis） | [`import mcpplibs.mwrap.basis_universal;`](modules/basis_universal/src/basis_universal.cppm) | [2.50](https://github.com/BinomialLLC/basis_universal) |
| GIFLIB | `giflib` | GIF 图像：解码与编码、动画与图形控制块 | [`import mcpplibs.mwrap.giflib;`](modules/giflib/src/giflib.cppm) | [5.2.2](https://giflib.sourceforge.net/) |
| libjpeg-turbo | [`libjpeg_turbo`](modules/libjpeg_turbo/README.md) | SIMD 加速的 JPEG 编解码 | [`import mcpplibs.mwrap.libjpeg_turbo;`](https://github.com/mcpplibs/libjpeg-turbo-m) | [3.2.1](https://github.com/libjpeg-turbo/libjpeg-turbo) |
| libpng | `libpng` | 读写 PNG 图像 | [`import mcpplibs.mwrap.libpng;`](modules/libpng/src/libpng.cppm) | [1.6.43](https://github.com/pnggroup/libpng) |
| libwebp | `libwebp` | WebP 图像编解码 | [`import mcpplibs.mwrap.libwebp;`](modules/libwebp/src/libwebp.cppm) | [1.5.0](https://github.com/webmproject/libwebp) |
| stb | `stb` | 单头文件库:图像读写、字体、Vorbis、DXT、矩形打包、柏林噪声 | [`import mcpplibs.mwrap.stb;`](modules/stb/src/stb.cppm) | [2026.12.11](https://github.com/nothings/stb) |
| Wuffs | `wuffs` | 内存安全的图像与压缩数据解码器 | [`import mcpplibs.mwrap.wuffs;`](modules/wuffs/src/wuffs.cppm) | [0.3.6](https://github.com/google/wuffs) |

</details>

<details>
<summary>大模型基础设施 · 1</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| llama.cpp | [`llamacpp`](modules/llamacpp/README.md) | C/C++ 大语言模型推理 | [`import mcpplibs.mwrap.llamacpp;`](https://github.com/mcpplibs/llama.cpp-m) | [b10069](https://github.com/ggml-org/llama.cpp) |

</details>

<details>
<summary>日志、测试与开发工具 · 1</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| spdlog | `spdlog` | 快速、支持异步与可移植 sink 的 C++ 日志库 | [`import mcpplibs.mwrap.spdlog;`](modules/spdlog/src/spdlog.cppm) | [1.17.0](https://github.com/gabime/spdlog) |

</details>

<details>
<summary>机器学习运行时 · 1</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| ONNX Runtime | [`onnxruntime`](modules/onnxruntime/README.md) | ONNX 模型推理 | [`import mcpplibs.mwrap.onnxruntime;`](https://github.com/mcpplibs/onnxruntime-m) | [1.25.1](https://github.com/microsoft/onnxruntime) |

</details>

<details>
<summary>数学与数值 · 1</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| pocketfft | `pocketfft` | 任意长度、任意维度的 FFT、DCT、DST 与 Hartley 变换，只有头文件；各平台结果逐位相同 | [`import mcpplibs.mwrap.pocketfft;`](modules/pocketfft/src/pocketfft.cppm) | [2026.12.01](https://github.com/mreineck/pocketfft) |

</details>

<details>
<summary>内存与并发 · 2</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| mimalloc | `mimalloc` | 紧凑高效的通用内存分配器 | [`import mcpplibs.mwrap.mimalloc;`](modules/mimalloc/src/mimalloc.cppm) | [3.6.1](https://github.com/microsoft/mimalloc) |
| moodycamel::ConcurrentQueue | `concurrentqueue` | 快速的无锁多生产者多消费者队列 | [`import mcpplibs.mwrap.concurrentqueue;`](modules/concurrentqueue/src/concurrentqueue.cppm) | [1.0.5](https://github.com/cameron314/concurrentqueue) |

</details>

<details>
<summary>网络 · 3</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| c-ares | `c_ares` | 异步 DNS 解析库:查询、DNS 报文的解析与构造、getaddrinfo | [`import mcpplibs.mwrap.c_ares;`](modules/c_ares/src/c_ares.cppm) | [1.34.9](https://github.com/c-ares/c-ares) |
| llhttp | `llhttp` | Node.js 的 HTTP/1.1 解析器：请求、响应、分块正文与协议升级，经回调给出 | [`import mcpplibs.mwrap.llhttp;`](modules/llhttp/src/llhttp.cppm) | [9.5.0](https://github.com/nodejs/llhttp) |
| wslay | `wslay` | WebSocket（RFC 6455）的帧与事件，收发交给回调 | [`import mcpplibs.mwrap.wslay;`](modules/wslay/src/wslay.cppm) | [1.1.1](https://github.com/tatsuhiro-t/wslay) |

</details>

<details>
<summary>解析与数据格式 · 6</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| cJSON | `cjson` | 超轻量的 JSON 解析与输出 | [`import mcpplibs.mwrap.cjson;`](modules/cjson/src/cjson.cppm) | [1.7.19](https://github.com/DaveGamble/cJSON) |
| JsonCpp | `jsoncpp` | 经典的 C++ JSON 解析、DOM 值模型与写出库 | [`import mcpplibs.mwrap.jsoncpp;`](modules/jsoncpp/src/jsoncpp.cppm) | [1.9.8](https://github.com/open-source-parsers/jsoncpp) |
| MD4C | `md4c` | CommonMark 与 GFM Markdown 解析 | [`import mcpplibs.mwrap.md4c;`](modules/md4c/src/md4c.cppm) | [0.5.3](https://github.com/mity/md4c) |
| pugixml | `pugixml` | XML：DOM 的解析与写出，带 XPath 1.0 | [`import mcpplibs.mwrap.pugixml;`](modules/pugixml/src/pugixml.cppm) | [1.16](https://github.com/zeux/pugixml) |
| simdjson | `simdjson` | SIMD 加速的高性能 C++ JSON 解析库，提供 DOM 与 On-Demand API | [`import mcpplibs.mwrap.simdjson;`](modules/simdjson/src/simdjson.cppm) | [5.3.0](https://github.com/simdjson/simdjson) |
| yyjson | `yyjson` | 高性能 ANSI C JSON 解析与写出库，支持 JSON Pointer 与 Merge Patch | [`import mcpplibs.mwrap.yyjson;`](modules/yyjson/src/yyjson.cppm) | [0.13.0](https://github.com/ibireme/yyjson) |

</details>

<details>
<summary>脚本与语言绑定 · 4</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| Lua | `lua` | 可嵌入的 Lua 语言 | [`import mcpplibs.mwrap.lua;`](modules/lua/src/lua.cppm) | [5.4.7](https://www.lua.org/) |
| nanobind | [`nanobind`](modules/nanobind/README.md) | 小巧高效的 C++ Python 绑定 | [`import mcpplibs.mwrap.nanobind;`](https://github.com/mcpplibs/nanobind-m) | [3.1.0](https://github.com/wjakob/nanobind) |
| PocketPy | `pocketpy` | 轻量的可嵌入 Python 解释器 | [`import mcpplibs.mwrap.pocketpy;`](modules/pocketpy/src/pocketpy.cppm) | [2.2.0](https://github.com/pocketpy/pocketpy) |
| QuickJS-ng | `quickjs_ng` | 小巧的可嵌入 JavaScript 引擎 | [`import mcpplibs.mwrap.quickjs_ng;`](modules/quickjs_ng/src/quickjs_ng.cppm) | [0.17.0](https://github.com/quickjs-ng/quickjs) |

</details>

<details>
<summary>序列化与 RPC · 3</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| Glaze | `glaze` | 高性能 C++23 序列化、反射与 RPC 库（JSON、BEVE、CBOR、MessagePack、TOML、YAML） | [`import mcpplibs.mwrap.glaze;`](modules/glaze/src/glaze.cppm) | [9.1.0](https://github.com/stephenberry/glaze) |
| gRPC | [`grpc`](modules/grpc/README.md) | 基于 HTTP/2 与 Protocol Buffers 的 RPC | [`import mcpplibs.mwrap.grpc;`](https://github.com/mcpplibs/grpc-m) | [1.83.0](https://github.com/grpc/grpc) |
| Protocol Buffers | [`protobuf`](modules/protobuf/README.md) | Protocol Buffers 序列化 | [`import mcpplibs.mwrap.protobuf;`](https://github.com/mcpplibs/protobuf-m) | [35.1](https://github.com/protocolbuffers/protobuf) |

</details>

<details>
<summary>文本、字体与编码 · 6</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| FreeType | `freetype` | 字体加载与字形光栅化 | [`import mcpplibs.mwrap.freetype;`](modules/freetype/src/freetype.cppm) | [2.13.3](https://gitlab.freedesktop.org/freetype/freetype) |
| GNU FriBidi | `fribidi` | Unicode 双向文本算法 | [`import mcpplibs.mwrap.fribidi;`](modules/fribidi/src/fribidi.cppm) | [1.0.16](https://github.com/fribidi/fribidi) |
| HarfBuzz | `harfbuzz` | 适用于各种文字的文本整形 | [`import mcpplibs.mwrap.harfbuzz;`](modules/harfbuzz/src/harfbuzz.cppm) | [14.3.0](https://github.com/harfbuzz/harfbuzz) |
| SheenBidi | `sheenbidi` | 快速的 Unicode 双向文本算法 | [`import mcpplibs.mwrap.sheenbidi;`](modules/sheenbidi/src/sheenbidi.cppm) | [3.0.0](https://github.com/Tehreer/SheenBidi) |
| UTF8-CPP | `utfcpp` | 纯头文件 C++ 库，提供跨平台 UTF-8/UTF-16/UTF-32 校验、遍历与转换 | [`import mcpplibs.mwrap.utfcpp;`](modules/utfcpp/src/utfcpp.cppm) | [5.0.0](https://github.com/nemtrif/utfcpp) |
| utf8proc | `utf8proc` | UTF-8 的 Unicode 规范化、大小写折叠与字素 | [`import mcpplibs.mwrap.utf8proc;`](modules/utf8proc/src/utf8proc.cppm) | [2.10.0](https://github.com/JuliaStrings/utf8proc) |

</details>

<details>
<summary>向量检索与嵌入 · 1</summary>

| 库 | feature | 简介 | mwrap | 上游 |
|---|---|---|---|---|
| hnswlib | `hnswlib` | 纯头文件 C++ HNSW 近似最近邻向量检索库（支持 L2 与内积距离、索引持久化与过滤） | [`import mcpplibs.mwrap.hnswlib;`](modules/hnswlib/src/hnswlib.cppm) | [0.9.0](https://github.com/nmslib/hnswlib) |

</details>

<!-- libraries:end -->

## 贡献

先从自己的仓库开始：`<owner>/<lib>-m`。skill [`mwrap-new-wrapper`](.agents/skills/mwrap-new-wrapper/SKILL.md) 让 AI 来建，可以直接提交到 mcpp-index。
库通过一个 issue 和一个关闭它的 PR 加入集合，由作者人工审核（[规则](docs/zh/collection.md#库怎样加入)）。三种加入方式：

- 新写内置封装（它的 `compat.<lib>` 包在 [mcpp/index](mcpp/index/README.md) 里，或随库写在那里）：`python3 tools/new_lib.py builtin <lib> ...`
- 已有封装，组织的或个人的 `<owner>.mwrap.<lib>`：`python3 tools/migrate_repo.py <lib> ...`
- 复杂的封装保持独立仓库（`mcpplibs/<lib>-m`），以 feature 转发：`python3 tools/new_lib.py standalone <lib> ...`（开发者个人的仓库只列出：在 `catalog.toml` 里加条目）

步骤和检查见 [docs/zh/contributing.md](docs/zh/contributing.md)。也可以直接给 agent 这段提示词：

```text
Read .agents/skills/mwrap-add-library/SKILL.md in https://github.com/mcpplibs/mwrap, then check
whether <library> is admitted to the collection. If it is, add it as a built-in library, test it with
GCC and Clang, and prepare the pull request; if not, say why and stop.
```

Agent 准备 draft PR；你读完、看过 CI，把它点成 ready（或评论 `/reviewed`），就是确认
（见[谁做的，谁验收](docs/zh/contributing.md#谁做的谁验收)）。

[规范](spec/zh/mwrap.md) · [README 规范](spec/zh/mwrap-readme.md) · [许可规范](spec/zh/mwrap-licensing.md) ·
[集合规则](docs/zh/collection.md) · [维护者](docs/zh/maintainers.md) · [评审与 CI](docs/zh/branch-protection.md) ·
[加库 skill](.agents/skills/mwrap-add-library/SKILL.md) · [写给 agent 的 sheet](docs/skill.md)

## License

封装采用 Apache-2.0（[LICENSE](LICENSE)、[NOTICE](NOTICE)）。上游库保留各自的许可证：内置库的许可证保存在
[upstreams/](upstreams/README.md)，并随程序部署。
