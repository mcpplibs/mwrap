# mwrap 再下一批 C/C++ 基础库清单（调研）

> 日期：2026-12-24
> 状态：第一梯队开始实现（2026-12-24，只在 fork [openmci/mwrap](https://github.com/openmci/mwrap)）。§1 到 §8 是调研结论，
> 那部分没有构建任何一个库；实现进度见 §11 和 fork 上的草稿 PR。
> 基线：mcpplibs/mwrap 2026.12.24.2（203 个库），mcpp-index `main` 0d126eb。
> 数据来源：星数、版本标签、上游是否带模块文件由脚本对 GitHub 逐个实查；许可证、构建形态取自上游文件树和许可证原文；
> **平台列、构建难度是评估，没有编译验证。** 非 GitHub 上游的版本和许可证以调研时读到的发布页为准。
> 完整候选表（含备选的每一行）：[2026-12-24-next-libraries-candidates.tsv](2026-12-24-next-libraries-candidates.tsv)。

## 1. 结论

- 符合口径、功能不重复的一共 **157 个**：第一梯队 **100 个**，第二梯队 **57 个**。
- 第一梯队：C++ 实现 62 个、C 实现 38 个；现成 compat（A）16 个、纯头文件（H）17 个、
  新写源码清单 compat（S）67 个。第二梯队：A 0、H 7、S 50。
- 另有 **16 个偏重**（能用描述符构建，但会拖 CI），**8 个要先定口径**，195 个同领域备选。
- 两个现成但上一批漏掉的来源：本仓库自己的 `compat.x11`、`compat.xcb`（还没开成 feature），以及索引里的 compat 包。

## 2. 选库口径

沿用[上一批](2026-12-23-100-c-libraries-plan.md) §2 和[收录规则](../../docs/collection.md)，变化只有一条：

| # | 规则 |
|---|---|
| 1 | C 和 C++ 实现都收（上一批只收 C） |
| 2 | 不重复现有 203 个；一个细分领域一个库，被大量使用或有独特能力的才例外（理由里标 †） |
| 3 | 知名：约 1000 星，或发行版 / Homebrew / vcpkg / Conan 长期打包的老牌项目 |
| 4 | 许可证与 Apache-2.0 封装兼容；纯 GPL / AGPL 不收，LGPL 收 |
| 5 | 上游不带 C++ 模块（带的直接进 mcpp-index） |
| 6 | 一个 compat 描述符能构建：不需要 build.mcpp、构建期生成器、专用汇编器或改行为的补丁；需要独立 `-m` 仓库的不收 |

星数带 ◇ 的（不足约 900）是按第 3 条后半句过线的：第一梯队 9 个、第二梯队 20 个。按“GitHub 项目必须过 1000 星”
从严执行的话，这些要去掉。上一批也收过这类库。

做法一列：**A** 现成 compat，只写模块层；**H** 纯头文件，compat 很薄；**S** 新写源码清单加固定生成头。

## 3. 第一梯队（100）

### 通用工具与容器（7）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 1 | **range_v3** | C++ | 0.12.0 | BSL-1.0 | 4.4k | H | LMW | †与 std::ranges 部分重叠,但视图/动作远多于标准库 | 部分定制点对象定义在匿名命名空间(meta.hpp、action.hpp),逐个核对能否 using;CPP_PP 宏多;0.12.0 是 2022 年,可考虑钉新提交 |
| 2 | **parallel_hashmap** | C++ | 2.1.0 | Apache-2.0 | 3.2k | H | LMW | †与 abseil/boost 哈希表同领域:可单独用、支持分片并发和序列化 | 少量 static 函数只在内部采样桩 |
| 3 | **immer** | C++ | 0.9.1 | BSL-1.0 | 2.9k | H | LMW | 持久化(不可变)数据结构,函数式与撤销/重做场景在用 | 两个内部链接常量(default_bits 等) |
| 4 | **frozen** | C++ | 1.2.0 | Apache-2.0 | 1.6k | H | LMW | constexpr 不可变 map/set/字符串匹配 | - |
| 5 | **gsl** | C++ | 5.0.1 | MIT | 6.8k | H | LMW | C++ Core Guidelines 支持库(span、not_null、narrow) | Expects/Ensures 进 macros.hpp;模块名注意与 GNU GSL 区分 |
| 6 | **etl** | C++ | 20.49.0 | MIT | 3.2k | A | LMW | †与 std/abseil 容器重叠,但定容无堆,嵌入式常用 | 大量 static 常量与配置宏(ETL_*),需核对导出面与体量 |
| 7 | **date** | C++ | 3.0.6 | MIT | 3.4k | S | LMW | †std::chrono 时区库原型,libc++ 上仍缺的部分靠它 | 时区数据来源是主要决定点;部分功能已进 std::chrono |

### 命令行、调试与性能（4）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 8 | **cxxopts** | C++ | 3.3.1 | MIT | 4.8k | H | LMW | 最常用的轻量 C++ 命令行解析器 | 匿名命名空间里只有内部实现;CLI11/argparse 上游自带模块,本库没有 |
| 9 | **benchmark** | C++ | 1.10.0 | Apache-2.0 | 10.6k | S | LMW | C++ 微基准的事实标准 | BENCHMARK() 宏进 macros.hpp,也可用 RegisterBenchmark 函数;注意 gtest 无关 |
| 10 | **backward** | C++ | 1.6 | MIT | 4.3k | S | LMW | 崩溃栈打印;cpptrace/libassert 上游自带模块,不走 mwrap | 后端靠 BACKWARD_HAS_* 宏固定一套;发布停在 1.6(2021),建议钉 master |
| 11 | **tracy** | C++ | 0.15.1 | BSD-3-Clause | 17.3k | S | LMW | 游戏/实时程序最常用的帧剖析器客户端 | 主要 API 是宏(ZoneScoped 等),宏展开引用 tracy 内部类型,需一并导出;TRACY_ENABLE 是改 ABI 的开关 |

### 解析、序列化与数据格式（9）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 12 | **jq** | C | 1.8.2 | MIT | 36.6k | S | LMW | 命令行 jq 的内核 libjq，在进程内做 JSON 查询与变换，和已有 JSON 解析库用途不同 | builtin.inc 由 builtin.jq 经 sed 生成，升版要重做 |
| 13 | **cereal** | C++ | 1.3.2 | BSD-3-Clause | 4.7k | H | LMW | †与 flatbuffers/protobuf 不同:无需 schema,直接序列化 C++ 对象,C++ 侧事实标准之一(二进制/JSON/XML) | CEREAL_NVP/CEREAL_REGISTER_TYPE 进 macros.hpp;靠用户写 serialize 成员/ADL 函数;1.3.2 自带 rapidjson 在新版 clang 下需实测,必要时钉 master 提交 |
| 14 | **lexbor** | C | 3.0.1 | Apache-2.0 | 2.2k | S | LMW | 现代 HTML5 与 CSS 解析器（PHP 8.4 采用）；gumbo 已停更 † | 部分辅助函数是 inline 宏（lxb_inline），要确认链接性 |
| 15 | **libxslt** | C | 1.1.45 | MIT | — | S | LMW | XSLT 1.0 的事实标准实现 | 生成头随版本改 |
| 16 | **libconfig** | C | 1.8.3 | LGPL-2.1 | 1.2k | S | LMW | 老牌结构化配置文件库 | C++ 包装不收 |
| 17 | **pegtl** | C++ | 4.0.2 | BSL-1.0 | 2.2k | H | LMW | PEG 解析组合子库 | 用户特化 action/control 模板,需经模块可见 |
| 18 | **inja** | C++ | 3.5.0 | MIT | 2.0k | H | LMW | C++ 里最常用的 Jinja 风格模板引擎 | API 暴露 nlohmann::json,头版本要与索引模块版本一致 |
| 19 | **tinyxml2** | C++ | 11.0.0 | Zlib | 5.8k | S | LMW | †与 pugixml/libxml2 同领域,但使用面很广(ROS、游戏) | 版本常量是 static const,需适配 |
| 20 | **antlr4_runtime** | C++ | 4.13.2 | BSD-3-Clause | 19.1k | S | LMW | ANTLR4 C++ 运行时,大量 SQL/DSL 解析器依赖 | 语法解析器由使用者预先用 Java 工具生成,集合只收运行时(请维护者确认是否符合"无代码生成");版本须与生成器一致 |

### 文本与国际化（4）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 21 | **simdutf** | C++ | 9.6.0 | Apache-2.0 OR MIT | 2.1k | S | LMW | †Node.js/浏览器在用的 SIMD UTF 校验与转码,比 utf8proc/utfcpp 快一个量级 | 匿名命名空间只在内部表;另有 C 接口 simdutf_c.h |
| 22 | **ada** | C++ | 4.1.1 | Apache-2.0 OR MIT | 1.9k | S | LMW | WHATWG URL 解析器,Node.js 在用;†与 uriparser(RFC 3986)规范不同 | 少量内部链接常量表 |
| 23 | **hunspell** | C++ | 1.7.6 | MPL-1.1 OR LGPL-2.1 OR GPL-2.0 | 2.6k | S | LMW | LibreOffice/Firefox/Chrome 的拼写检查器 | 按 MPL/LGPL 使用;词典是运行时数据 |
| 24 | **base64** | C | 0.6.0 | BSD-2-Clause | 1.0k | S | LMW | SIMD base64 编解码，被多个语言运行时内置 | 各 SIMD 目录要单独的 ISA 编译选项 |

### 压缩与归档（3）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 25 | **libdeflate** | C | v1.27 | MIT | 1.3k | S | LMW | FFmpeg 周边、htslib 等常用的整块 DEFLATE/zlib/gzip，比 zlib 快数倍，接口与流式的 zlib 不同 † | x86 与 arm 源文件按平台选取 |
| 26 | **snappy** | C++ | 1.3.1 | BSD-3-Clause | 6.6k | S | LMW | †LevelDB/Parquet/Kafka 的默认快速压缩(与 lz4 定位相近) | - |
| 27 | **libzip** | C | 1.12.1 | BSD-3-Clause | 1.1k | S | LMW | 最常用的 ZIP 读写库，可改已有压缩包，libarchive 做不到 † | zip_err_str.c 原由 CMake 生成 |

### 密码与认证（1）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 28 | **jwt_cpp** | C++ | 0.7.3 | MIT | 1.2k | A | LMW | JWT 签发与校验 | 默认 traits 头由模板生成(上游已带);picojson 内部头 |

### 数据库与存储（4）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 29 | **sqlitecpp** | C++ | 3.4.0 | MIT | 2.8k | A | LMW | †sqlite3 之上最流行的 C++ 封装(RAII) | 描述符把 compat.sqlite3 写成精确版本,接管时改范围 |
| 30 | **libpqxx** | C++ | 8.0.2 | BSD-3-Clause | 1.4k | S | LMW | †libpq 之上的 PostgreSQL 官方 C++ 客户端 | config.h 按平台写;用户特化 string_traits 需可见 |
| 31 | **soci** | C++ | 4.1.4 | BSL-1.0 | 1.6k | A | LMW | †多后端 SQL 抽象层 | 描述符对 sqlite3/fmt 写精确版本,接管时改范围;compat.fmt 与 fmtlib.fmt 模块并用要核对 |
| 32 | **sqlite-vec** | C | 0.1.9 | Apache-2.0 OR MIT | 8.3k | S | LMW | SQLite 上最常用的向量检索扩展 | 编译要加 SQLITE_CORE；仍在 1.0 之前 |

### 网络与通信（11）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 33 | **libzmq** | C++ | 4.3.5 | MPL-2.0 | 11.1k | S | LMW | ZeroMQ 消息库,大量分布式系统依赖(C++ 实现 C 接口);†与 nng 同领域但生态大得多 | 平台配置头三份;Windows 用自带 wepoll;CI 中等;cppzmq 作为它的子特性 |
| 34 | **uwebsockets** | C++ | 20.81.0 | Apache-2.0 | 19.0k | A | LMW | 高性能 HTTP/WebSocket 服务端,Bun 等在用;†与 libwebsockets/civetweb 区别是 C++ 模板接口 | 模板实现里有 static 常量,属内部细节 |
| 35 | **crow** | C++ | 1.3.5 | BSD-3-Clause | 5.1k | A | LMW | †Flask 风格微框架,比 drogon 轻 | CROW_ROUTE 是主要写法,需 macros.hpp 且宏展开用到的内部名要能见到 |
| 36 | **libssh** | C | 0.12.2 | LGPL-2.1-or-later | — | S | LMW | SSH 客户端与服务端库；libssh2 只做客户端 † | config.h 较大，按平台写 |
| 37 | **enet** | C | 1.3.18 | MIT | 3.3k | S | LMW | 游戏常用的可靠 UDP 库 | - |
| 38 | **usrsctp** | C | 0.9.5.0 | BSD-3-Clause | 789 ◇ | S | LMW | 用户态 SCTP（WebRTC 数据通道） | 宏配置多；星数未到约 1000，靠 Debian、vcpkg 打包 |
| 39 | **libdatachannel** | C++ | 0.25.0 | MPL-2.0 | 2.8k | S | LMW | WebRTC DataChannel/媒体传输(C++ 与 C 接口) | 要先补两个 C 依赖 |
| 40 | **srt** | C++ | 1.5.7 | MPL-2.0 | 3.6k | S | LMW | SRT 低延迟视频传输协议,FFmpeg/OBS 在用(C++ 实现 C 接口) | 版本头按固定内容写;Windows 用 ENABLE_STDCXX_SYNC 走 C++ 同步原语,需实测 |
| 41 | **nats.c** | C | 3.15.0 | Apache-2.0 | 517 ◇ | S | LMW | NATS 消息系统官方 C 客户端 | 517 星，不足约 1000，靠长期打包或官方/上游地位过线 |
| 42 | **prometheus_cpp** | C++ | 1.3.0 | MIT | 1.1k | S | LMW | Prometheus 指标的 C++ 客户端 | - |
| 43 | **workflow** | C++ | 1.1.1 | Apache-2.0 | 14.4k | S | LM | 搜狗 C++ 异步网络框架(HTTP/Redis/MySQL/Kafka) | Windows 在独立分支;头靠安装时平铺,需多个 include 目录;Kafka 部分按子特性 |

### 并发与系统运行时（8）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 44 | **asmjit** | C++ | 2026.11.25(提交 c5e044a02494) | Zlib | 4.7k | S | LMW | 运行时机器码生成库,blend2d/多个模拟器在用 | 无发布标签,按提交钉 |
| 45 | **mio** | C++ | 2023.3.3(提交 8b6b7d878c89) | MIT | 2.0k | A | LMW | 跨平台 mmap 的轻量实现 | 上游无发布,按提交钉;一个内部链接常量 invalid_handle 需适配 |
| 46 | **libcoro** | C++ | 0.17.0 | Apache-2.0 | 976 | A | LM | †C++20 协程原语与协程网络 | 星数约 980,贴线;网络部分主要支持 Linux/mac |
| 47 | **enkits** | C++ | 1.12 | Zlib | 2.1k | S | LMW | 游戏引擎常用的轻量任务调度器 | - |
| 48 | **minicoro** | C | 0.1.3 | Unlicense OR MIT-0 | 1.0k | H | LMW | 单头跨平台协程 | - |
| 49 | **reproc** | C | 14.2.8 | MIT | 669 ◇ | S | LMW | 跨平台子进程库 | C++ 封装不收；星数未到约 1000，靠 Debian、vcpkg 打包 |
| 50 | **libbsd** | C | 0.12.2 | BSD-3-Clause 等 | — | S | L | Linux 上 BSD 扩展函数的标准提供者 | 和 glibc 新增的 strlcpy 一类同名；许可证条款多，要核对全文 |
| 51 | **libacl** | C | 2.4.0 | LGPL-2.1-or-later | — | S | L | POSIX ACL，coreutils、tar、rsync、systemd 依赖 | 和现有的 acl（动画压缩库）只差前缀，名字要说明清楚 |

### 系统、硬件与设备（2）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 52 | **minhook** | C | 1.3.4 | BSD-2-Clause | 6.2k | S | W | Windows 上最常用的函数挂钩库 | 仅 x86、x64 的 Windows |
| 53 | **wil** | C++ | 1.0.260126.7 | MIT | 3.0k | A | W | 微软官方 Windows C++ 辅助库 | 宏非常多(RETURN_IF_FAILED 等进 macros.hpp);模块只能导出 RAII 类型与函数 |

### 图像、条码与文档（9）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 54 | **openjpeg** | C | 2.5.4 | BSD-2-Clause | 1.1k | S | LMW | JPEG 2000 参考级实现，PDF、医学与遥感影像依赖 | - |
| 55 | **libraw** | C++ | 0.22.3 | LGPL-2.1 OR CDDL-1.0 | 1.7k | S | LMW | 相机 RAW 解码事实标准 | 自带源文件里有占位实现,glob 要照 Makefile 挑 |
| 56 | **libheif** | C++ | 1.23.7 | LGPL-3.0 | 2.4k | S | LMW | †与 libavif 相邻:另支持苹果照片的 HEIC 容器读写(C++ 实现 C 接口) | 插件静态注册;LGPL;CI 中偏重 |
| 57 | **zxing_cpp** | C++ | 3.2.2 | Apache-2.0 | 2.2k | A | LMW | 一维/二维条码识别与生成;†与 libqrencode(只生成 QR)不同 | 带写码时自带 libzint(子特性) |
| 58 | **thorvg** | C++ | 1.1.4 | MIT | 2.0k | A | LMW | †与 nanosvg 不同:完整矢量/Lottie 渲染,Godot、LVGL 在用 | Lottie 部分自带 jerryscript,按子特性控制 |
| 59 | **msdfgen** | C++ | 1.13.1 | MIT | 5.0k | A | LMW | 多通道距离场字体生成,游戏引擎常用 | - |
| 60 | **leptonica** | C | 1.87.0 | BSD-2-Clause | 2.1k | S | LMW | Tesseract 依赖的图像处理库 | JPEG 支持缺 compat.libjpeg-turbo |
| 61 | **qpdf** | C++ | 12.4.4 | Apache-2.0 | 5.7k | S | LMW | †PDF 结构处理/加解密(libharu 只生成) | 要先解决 libjpeg 描述符;CI 中偏重 |
| 62 | **libyuv** | C++ | 2026.12.22(提交 cb0dd29dd220) | BSD-3-Clause | 940 | S | LMW | YUV/RGB 转换与缩放,Chrome/WebRTC 基础件 | GitHub 是 chromium googlesource 镜像,上游源须改用 googlesource 归档(固定性要核实);NEON/SVE 文件需单独参数;MSVC 路径要实测 |

### 音视频（6）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 63 | **lame** | C | 4.1 | LGPL-2.0-or-later | — | S | LMW | MP3 编码事实标准，已有库只能解码 MP3 | config.h 按平台写；日期取自发布包 Last-Modified |
| 64 | **portaudio** | C | 19.7.0 | MIT | 2.2k | S | LMW | 老牌跨平台音频 I/O（Audacity 等）；与 miniaudio 同领域 † | 各平台源文件和链接库不同 |
| 65 | **rnnoise** | C | 0.2 | BSD-3-Clause | 6.0k | S | LMW | 神经网络实时降噪 | 权重文件很大 |
| 66 | **taglib** | C++ | 2.3.2 | LGPL-2.1 OR MPL-1.1 | 1.5k | S | LMW | 音频文件标签读写,播放器普遍使用 | CI 中等 |
| 67 | **libopenmpt** | C++ | 0.8.11 | BSD-3-Clause | 819 ◇ | S | LMW | tracker 模块音乐解码事实标准(libmodplug 的后继) | GitHub 819 星,按老牌项目收(Debian/FFmpeg/VLC 依赖);CI 中偏重 |
| 68 | **sdl3_mixer** | C | 3.2.6 | Zlib | 773 ◇ | S | LMW | SDL3 官方混音库 | 自带 dr_flac、dr_mp3、stb_vorbis，全局符号会与 dr_libs、stb 冲突；773 星，不足约 1000，靠长期打包或官方/上游地位过线 |

### 图形、窗口与界面（17）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 69 | **libX11** | C | 1.8.13 | MIT/X11 | — | A | L | Linux 桌面程序的底层窗口接口；compat 已在本仓库，只差模块层 | 宏很多（DefaultScreen 一类）要进 macros 头；扩展库做子特性 |
| 70 | **xcb** | C | 1.17.0 | MIT | — | A | L | X11 协议的异步绑定，新一代工具包和 Vulkan 表面创建都用它 | xcb-util 系列做子特性 |
| 71 | **vma** | C++ | 3.5.0 | MIT | 3.6k | A | LMW | Vulkan 显存分配事实标准 | 编译期配置宏固定一套;C 风格接口 + 少量 VMA_* 宏 |
| 72 | **volk** | C | vulkan-sdk-1.4.370.0 | MIT | 2.0k | S | LMW | Vulkan 元加载器，多数 Vulkan 项目的标配 | 导出的是函数指针变量，不能与 vulkan loader 同时链接 |
| 73 | **spirv_cross** | C++ | 1.4.370.0 | Apache-2.0 | 2.6k | S | LMW | SPIR-V 反射与转 GLSL/HLSL/MSL 的通用工具,引擎普遍使用 | 版本按 vulkan-sdk 标签钉 |
| 74 | **vk_bootstrap** | C++ | 1.4.372 | MIT | 1.3k | S | LMW | Vulkan 实例/设备初始化样板 | 分发表头是上游预生成并入库 |
| 75 | **draco** | C++ | 1.5.9 | Apache-2.0 | 7.6k | S | LMW | †与 meshoptimizer 不同:有损几何熵编码,glTF 扩展标准实现 | 特性开关固定一套;CI 中偏重 |
| 76 | **ufbx** | C | 0.25.0 | MIT OR Unlicense | 1.5k | S | LMW | FBX 模型装载的事实开源选择 | - |
| 77 | **sokol** | C | 9319c728 | Zlib | 10.5k | S | LMW | 很常用的跨平台窗口、GPU、音频薄层 | macOS 上实现单元必须按 Objective-C 编译；后端宏决定 ABI |
| 78 | **nuklear** | C | 4.13.4 | MIT OR Unlicense | 11.6k | H | LMW | 无依赖的即时模式 GUI，可嵌进任意渲染后端；与 imgui 区别是纯 C † | 功能开关宏会改结构体布局，描述符里要固定 |
| 79 | **yoga** | C++ | 3.2.1 | MIT | 19.0k | S | LMW | Flexbox 布局引擎,React Native 等在用(C++ 实现 C 接口) | 公开接口是 C 函数和枚举,导出简单;最新发布 3.2.1(2024-12) |
| 80 | **implot** | C++ | 1.1 | MIT | 6.3k | S | LMW | imgui 的绘图扩展,使用极广 | 要与 imgui 版本对齐 |
| 81 | **imguizmo** | C++ | 1.10 | MIT | 4.1k | S | LMW | imgui 的 3D 变换手柄,编辑器常用 | 用 imgui 内部头,版本要对齐 |
| 82 | **indicators** | C++ | 2.3 | MIT | 3.4k | H | LMW | 进度条与转圈动画,C++ 命令行工具常用 | 光标控制函数是 static inline,需写适配函数;最新发布 2.3(2023) |
| 83 | **tinyfiledialogs** | C | 3.22.2 | Zlib | — | S | LMW | 最常用的原生对话框小库 | 日期取自发布包 Last-Modified |
| 84 | **sdl3_image** | C | 3.4.10 | Zlib | 1.0k | S | LMW | SDL3 官方图像装载库 | 内置 stb_image 已用 STB_IMAGE_STATIC；格式开关要定死 |
| 85 | **sdl3_ttf** | C | 3.2.2 | Zlib | 772 ◇ | S | LMW | SDL3 官方字体渲染库 | 依赖独立仓库的 sdl3，走 compat.sdl3；772 星，不足约 1000，靠长期打包或官方/上游地位过线 |

### 几何、物理与机器人（4）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 86 | **geographiclib** | C++ | 2.8 | MIT | 498 ◇ | S | LMW | 大地测量(测地线、投影)权威实现 | GitHub 498 星,按老牌项目收(SourceForge 起家,Debian 长期打包);标签 2.8 |
| 87 | **earcut** | C++ | 3.2.5 | ISC | 1.1k | H | LMW | †多边形快速耳切三角化,地图渲染常用 | 用户点类型靠特化 mapbox::util::nth |
| 88 | **qhull** | C | 2020.2 | Qhull (permissive) | 835 ◇ | S | LMW | 凸包与 Delaunay（SciPy、MATLAB 使用） | FORALL 类遍历宏要 macros.hpp；835 星，不足约 1000，靠长期打包或官方/上游地位过线 |
| 89 | **h3** | C | 4.6.0 | Apache-2.0 | 6.8k | S | LMW | Uber 的六边形分级地理索引，DuckDB、ClickHouse 等都在用 | 生成头带版本宏 |

### 游戏与脚本（5）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 90 | **entt** | C++ | 4.0.0 | MIT | 13.3k | H | LMW | †与 flecs 同领域:C++ 侧使用最广的 ECS,Minecraft 等在用 | 用户特化 component_traits/type_hash 要经模块可见;entt::literals 的字面量运算符需单独 using;ENTT_ASSERT 等少量配置宏 |
| 91 | **fastnoiselite** | C++ | 1.1.1 | MIT | 3.7k | H | LMW | 使用最广的单头噪声库(Perlin/Simplex/Cellular),地形生成常用 | - |
| 92 | **ozz_animation** | C++ | 0.17.0 | MIT | 3.5k | S | LMW | 骨骼动画运行时 | fbx/gltf 工具链不收 |
| 93 | **sol2** | C++ | 3.3.0 | MIT | 5.2k | H | LMW | †lua 之上最流行的 C++ 绑定层 | 3.3.0(2022)在新编译器下有已知编译错误,需钉 develop 提交并实测;模板极重 |
| 94 | **luau** | C++ | 0.751 | MIT | 6.3k | S | LMW | †Roblox 的带类型 Lua 方言虚拟机(与 lua 语言与 API 不同) | lua.h/lualib.h 与 compat.lua 同名,两个 feature 同开要处理头冲突(默认 C++ 链接,符号不撞);分析器部分 CI 偏重 |

### 数学与信号（5）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 95 | **xsimd** | C++ | 14.3.0 | BSD-3-Clause | 2.8k | A | LMW | 可移植 SIMD 封装,Arrow 等在用 | 函数式宏多但多为内部;公开 API 是 inline(非 static),可导出;按编译目标选指令集 |
| 96 | **xtensor** | C++ | 0.28.0 | BSD-3-Clause | 3.8k | H | LMW | NumPy 风格 C++ 数组库 | 运算符与惰性表达式靠 ADL;两个内部链接常量 |
| 97 | **nlopt** | C | 2.11.0 | MIT AND LGPL-2.1 | 2.3k | S | LMW | 非线性优化算法合集 | 部分算法是 LGPL；.cc 可选算法不编 |
| 98 | **osqp** | C | 1.0.0 | Apache-2.0 | 2.2k | S | LMW | 二次规划求解器 | qdldl 符号与 scs 自带拷贝重复 |
| 99 | **mpdecimal** | C | 4.0.1 | BSD-2-Clause | — | S | LMW | 任意精度十进制浮点（CPython decimal 使用） | MSVC 下用 ANSI 配置避开 .asm |

### 科学数据（1）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 100 | **cfitsio** | C | 4.8.0 | CFITSIO (NASA, permissive) | 74 ◇ | S | LMW | 天文 FITS 格式的标准库 | fits_* 长名是宏，要做宏映射或只导出 ff* 名；74 星，不足约 1000，靠长期打包或官方/上游地位过线 |

## 4. 第二梯队（57）

同样符合口径。放在后面是因为领域更窄、只支持部分平台、星数低，或配置工作明显更多。

### 通用工具与容器（4）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 101 | **nameof** | C++ | 0.12.0 | MIT | 2.4k | H | LMW | 取类型/枚举/变量名字的轻量反射,magic_enum 同作者(magic_enum 已在索引) | NAMEOF* 是函数式宏(进 macros.hpp),nameof_enum/nameof_type 可直接导出 |
| 102 | **sml** | C++ | 1.2.0 | BSL-1.0 | 1.4k | H | LMW | 编译期状态机 | 命名空间是 boost::sml(不属 Boost);转移表 DSL 依赖运算符重载,需逐个 using;两个 static 状态对象要适配 |
| 103 | **eventpp** | C++ | 0.1.3 | Apache-2.0 | 1.7k | H | LMW | 事件分发/回调列表库 | - |
| 104 | **marisa_trie** | C++ | 0.3.1 | BSD-2-Clause OR LGPL-2.1+ | 643 ◇ | S | LMW | 极省内存的静态 trie | 星数 643,按老牌项目收(Debian 长期打包、OpenCC 依赖) |

### 命令行、调试与性能（1）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 105 | **popt** | C | 1.19 | MIT | 69 ◇ | S | L M | 老牌基础库，rsync、logrotate、cryptsetup 都在用 | - |

### 解析、序列化与数据格式（3）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 106 | **muparser** | C++ | 2.3.5 | BSD-2-Clause | 540 ◇ | S | LMW | 轻量数学表达式解析器,Debian/vcpkg 长期打包 | 星数 540,按"发行版长期打包的老牌项目"收;OpenMP 批量模式默认关 |
| 107 | **avro-c** | C | 1.12.2 | Apache-2.0 | 3.3k | S | LMW | Apache Avro 的 C 实现，Kafka 周边使用 | 依赖的 jansson 目前没有 compat |
| 108 | **nanoarrow** | C | 0.10.0 | Apache-2.0 | 252 ◇ | S | LMW | 极小的 Arrow C 数据接口实现 | 生成的版本头固定；自带 flatcc；星数未到约 1000，靠 vcpkg 打包 |

### 压缩与归档（1）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 109 | **librsync** | C | 2.3.4 | LGPL-2.1 | 796 ◇ | S | LMW | rsync 增量算法库（rdiff） | 生成的导出头要手写；796 星，不足约 1000，靠长期打包或官方/上游地位过线 |

### 密码与认证（2）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 110 | **seal** | C++ | 4.7.3 | MIT | 4.1k | S | LMW | 同态加密事实标准库 | config.h 手写;CI 中等 |
| 111 | **libtasn1** | C | 4.21.0 | LGPL-2.1-or-later | — | S | LMW | ASN.1/DER 处理（GnuTLS、p11-kit） | gnulib 辅助文件要一并挑选 |

### 数据库与存储（1）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 112 | **freetds** | C | 1.6.5 | LGPL-2.0-or-later | 510 ◇ | S | LMW | SQL Server 与 Sybase 的开源客户端库 | 库与工具许可不同，只编库；config.h 较大；510 星，不足约 1000，靠长期打包或官方/上游地位过线 |

### 网络与通信（5）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 113 | **lwip** | C | 2.2.1 | BSD-3-Clause | 1.8k | S | LMW | 嵌入式和用户态协议栈事实标准（ESP-IDF 等）；主仓在 savannah，GitHub 为镜像 | 大量宏 API；lwipopts.h 的取值决定 ABI，要在描述符里定死 |
| 114 | **unbound** | C | 1.26.3 | BSD-3-Clause | 5.2k | S | LM | 验证型递归 DNS 解析库 | config.h 按平台写是主要工作量；Windows 先不收 |
| 115 | **libosip2** | C | 5.3.2 | LGPL-2.1-or-later | — | S | LMW | 老牌 SIP 协议解析与事务库 | 日期取自发布包 Last-Modified |
| 116 | **libetpan** | C | 2.0.1 | BSD-3-Clause | 635 ◇ | S | LM | IMAP、SMTP、POP3、MIME 邮件库 | 头文件铺排和配置是主要工作量；星数未到约 1000 |
| 117 | **libsmb2** | C | 7.0.0 | LGPL-2.1 | 440 ◇ | S | LMW | 用户态 SMB2/3 客户端（Kodi 等） | 星数未到约 1000，靠 Debian、vcpkg 打包；带 Clang module.modulemap（非 C++20 模块） |

### 并发与系统运行时（2）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 118 | **userspace-rcu** | C | 0.15.7 | LGPL-2.1 | 747 ◇ | S | LM | 用户态 RCU 与无锁数据结构 | 读侧 API 大量是宏和 static inline；各 RCU 风味符号靠宏改名；747 星，不足约 1000，靠长期打包或官方/上游地位过线 |
| 119 | **libnuma** | C | 2.0.19 | LGPL-2.1-only（库部分） | 514 ◇ | S | L | 数据库、DPDK、HPC 做 NUMA 绑定的标准库 | † 与 hwloc 同领域：hwloc 做拓扑发现，这个做分配策略；仓库里的工具是 GPL，只取库 |

### 系统、硬件与设备（6）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 120 | **wabt** | C++ | 1.0.42 | Apache-2.0 | 8.2k | S | LMW | WebAssembly 官方二进制工具包(wat/wasm 互转、解释器、校验) | config.h 手写;部分枚举表宏和 static inline 名称函数需适配 |
| 121 | **libfdt** | C | 1.8.1 | GPL-2.0-or-later OR BSD-2-Clause | 335 ◇ | S | LMW | 扁平设备树处理（内核、U-Boot、QEMU） | 按 BSD-2 分支使用；335 星，不足约 1000，靠长期打包或官方/上游地位过线 |
| 122 | **libftdi** | C | 1.5 | LGPL-2.1 | — | S | LMW | FTDI USB 串口与 MPSSE | - |
| 123 | **libnfc** | C | 1.8.0 | LGPL-3.0 | 2.0k | S | LM | NFC 读写器库 | 驱动开关要定死 |
| 124 | **libplctag** | C | 2.7.3 | MPL-2.0 | 916 | S | LMW | Allen-Bradley 与 Modbus PLC 通信 | 916 星（约 1000），Homebrew 打包 |
| 125 | **libuvc** | C | 0.0.10 | BSD-3-Clause | 1.2k | S | LMW | UVC 摄像头访问 | MJPEG 解码缺 compat.libjpeg-turbo |

### 图像、条码与文档（5）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 126 | **zbar** | C | 0.23.95 | LGPL-2.1 | 1.4k | S | LMW | 条码与二维码识别 | 关掉 video/window 的固定配置 |
| 127 | **lunasvg** | C++ | 3.5.0 | MIT | 1.2k | S | LMW | †SVG 渲染(nanosvg 只解析子集) | plutovg 自带 stb,符号已加前缀与否需 nm 核对 |
| 128 | **libgd** | C | 2.3.3 | GD (permissive) | 997 | S | LMW | 老牌服务端绘图与出图库（PHP GD） | JPEG 缺 compat.libjpeg-turbo；星数 997 |
| 129 | **zint** | C | 2.16.0 | BSD-3-Clause | 839 ◇ | S | LMW | 支持上百种码制的条码生成 | 只编 backend（前端 GPL）；星数 839，靠 Debian 打包 |
| 130 | **astc_encoder** | C++ | 5.7.1 | Apache-2.0 | 1.3k | S | LMW | ARM 官方 ASTC 纹理编解码 | 只构建一个指令集基线(SSE2/NEON) |

### 音视频（6）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 131 | **soundtouch** | C++ | 2.4.1 | LGPL-2.1 | — | S | LMW | 时间拉伸/变调,Audacity 等在用 | 不在 GitHub(codeberg);x86 SSE 文件需指令集参数 |
| 132 | **libmatroska** | C++ | 1.7.2 | LGPL-2.1 | 372 ◇ | S | LMW | MKV 容器读写官方库 | 星数低,同上 |
| 133 | **portmidi** | C | 2.0.8 | MIT | 215 ◇ | S | LMW | 跨平台 MIDI I/O | 星数未到约 1000，靠 Debian、vcpkg 打包 |
| 134 | **libebur128** | C | 1.2.6 | MIT | 506 ◇ | S | LMW | EBU R128 响度测量 | 星数未到约 1000，靠 Debian、vcpkg 打包 |
| 135 | **kvazaar** | C | 2.3.2 | BSD-3-Clause | 981 | S | LMW | HEVC 编码器库（替代 GPL 的 x265） | SIMD 文件要单独 ISA 选项；981 星，不足约 1000，靠长期打包或官方/上游地位过线 |
| 136 | **clap** | C | 1.2.11 | MIT | 2.4k | H | LMW | 开放的音频插件 ABI | 插件 ID 等是 static const（内部链接），要写 shim；主要是类型和结构体 |

### 图形、窗口与界面（5）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 137 | **libva** | C | 2.24.1 | MIT | 806 ◇ | S | L | Linux 硬件视频编解码接口（VA-API） | 驱动运行时 dlopen；806 星，不足约 1000，靠长期打包或官方/上游地位过线 |
| 138 | **u8g2** | C | 2.37.1 | BSD-2-Clause | 6.8k | S | LMW | 单色屏图形库 | 硬件回调由使用者提供；字库多、编译慢 |
| 139 | **openxr** | C++ | 1.1.65 | Apache-2.0 | 1.2k | S | LW | OpenXR 官方 loader | 需固定 common_config.h;Linux 依赖 GL/X11 头 |
| 140 | **libvterm** | C | 0.3.3 | MIT | — | S | LMW | 终端模拟器内核（Neovim、Vim、Emacs vterm） | neovim 的 GitHub 分叉已归档 |
| 141 | **libedit** | C | 20260512-3.1 | BSD-3-Clause | — | S | LM | BSD 行编辑库，GPL readline 的常用替代 † | 生成头要在升版时重做；与 linenoise 同领域 |

### 几何、物理与机器人（4）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 142 | **vhacd** | C++ | 4.1.0 | BSD-3-Clause | 1.7k | H | LMW | 近似凸分解事实标准,Bullet/Unity/Godot 生态在用 | 发布停在 4.1.0(2022) |
| 143 | **tinyspline** | C | 0.6.0 | MIT | 1.4k | S | LMW | NURBS、B 样条 | C++ 绑定不收 |
| 144 | **behaviortree_cpp** | C++ | 4.11.0 | MIT | 4.3k | S | LMW | ROS2 导航等使用的行为树库 | 自带第三方拷贝;Groot 发布器与 SQLite 日志做子特性 |
| 145 | **ruckig** | C++ | 0.19.4 | MIT | 1.5k | S | LMW | 实时加加速度受限轨迹生成,机器人常用 | 云端求解客户端要关掉(自带 httplib/json) |

### 数学与信号（8）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 146 | **symengine** | C++ | 0.16.1 | MIT | 1.4k | S | LMW | C++ 符号计算内核 | 配置头要手写;Windows 上 gmp 支持要核实 |
| 147 | **autodiff** | C++ | 1.1.2 | MIT | 2.0k | H | LMW | C++ 前向/反向自动微分 | 若干内部链接常量 |
| 148 | **sophus** | C++ | 1.24.6 | MIT | 2.5k | H | LMW | SO(3)/SE(3) 李群,SLAM 通用 | 上游基本停更(1.24.6,2024) |
| 149 | **suitesparse** | C | 7.14.1 | BSD-3-Clause / LGPL-2.1（按子模块） | 1.6k | S | LMW | 稀疏直接解法的标准库 | 必须排除 GPL 的 CHOLMOD 模块与 UMFPACK 等 |
| 150 | **sundials** | C | 7.9.0 | BSD-3-Clause | 716 ◇ | S | LMW | ODE/DAE 与非线性求解器套件 | 精度与索引宽度要定死；716 星，不足约 1000，靠长期打包或官方/上游地位过线 |
| 151 | **metis** | C | 5.2.1 | Apache-2.0 | 1.1k | S | LM | 图与网格划分的标准库 | IDXTYPEWIDTH、REALTYPEWIDTH 要定死 |
| 152 | **liquid-dsp** | C | 1.8.4 | MIT | 2.4k | S | LM | 软件无线电信号处理 | 接口用 C 的 float complex，C++ 侧按 std::complex 声明需验证；Windows 用 MSVC ABI 难 |
| 153 | **ta-lib** | C | 0.8.4 | BSD-3-Clause | 1.8k | S | LMW | 金融技术指标库 | - |

### 科学数据（4）

| # | 库 | 实现 | 版本 | 许可证 | 星 | 做法 | 平台 | 理由 | 注意 |
|---|---|---|---|---|---|---|---|---|---|
| 154 | **netcdf-c** | C | 4.10.1 | BSD-3-Clause | 608 ◇ | S | LM | 地球科学数组数据格式 | config.h 大，功能开关多；星数 608，靠发行版长期打包 |
| 155 | **htslib** | C | 1.25 | MIT AND BSD-3-Clause | 966 | S | LM | 基因组 SAM/BAM/VCF 格式标准库 | sam.h 里很多 static inline，要写包装；星数 966 |
| 156 | **matio** | C | 1.6.0 | BSD-2-Clause | 406 ◇ | S | LMW | 读写 MATLAB MAT 文件 | 星数未到约 1000，靠 Debian、vcpkg 打包 |
| 157 | **shapelib** | C | 1.6.3 | MIT OR LGPL-2.0 | 163 ◇ | S | LMW | 读写 ESRI Shapefile | 星数未到约 1000，老牌 GIS 基础库 |

## 5. 偏重的库（16）

按收录规则，“体量或特性矩阵会拖垮 CI”的应放独立仓库。这些都很知名，是否内置要单独决定。

| 库 | 版本 | 星 | 偏重的原因 | 值得收的理由 |
|---|---|---|---|---|
| **icu** | 79.1 | 3.7k | 内嵌数据，体量最大 | Unicode/国际化的基础库,几乎所有发行版和浏览器依赖 |
| **assimp** | 6.0.6 | 13.4k | 导入器多，自带第三方拷贝 | †与 tinygltf/tinyobjloader/cgltf 相比覆盖 40+ 种 3D 格式 |
| **geos** | 3.14.2 | 1.5k | 编译单元多 | †与 clipper2(仅多边形布尔)不同:完整 OGC 几何运算,PostGIS/GDAL/Shapely 的内核 |
| **libjxl** | 0.13.0 | 3.9k | 模板化 SIMD，依赖 highway | JPEG XL 参考实现(C++ 实现 C 接口) |
| **glslang** | 16.7.0 | 3.6k | 编译单元多，要固定生成头 | Khronos 官方 GLSL→SPIR-V 编译器 |
| **openexr** | 3.5.5 | 1.9k | 编译单元多 | 影视 HDR 图像格式官方实现 |
| **ceres** | 2.2.0 | 4.6k | 模板实例化重 | Google 非线性最小二乘求解器,SLAM/标定通用 |
| **bullet3** | 3.25 | 15.0k | 编译单元多 | †与 jolt 同领域:机器人/仿真(PyBullet)与老游戏引擎广泛使用 |
| **rmlui** | 6.3 | 4.8k | 编译单元多 | HTML/CSS 风格的游戏 UI 库 |
| **s2geometry** | 0.14.0 | 2.8k | 编译单元多，紧跟 abseil 版本 | 球面几何与空间索引,数据库地理索引常用 |
| **fcl** | 0.7.0 | 1.8k | 模板实例化重，要先收 libccd | †碰撞/距离查询库,MoveIt/Drake 在用(区别于物理引擎) |
| **blend2d** | 2026.9.5(提交 58ca9460b413) | 2.0k | SIMD 分文件选项 | 高性能 2D 矢量渲染(C 与 C++ 接口) |
| **highs** | 1.16.1 | 2.0k | 编译单元多 | 开源 LP/MIP 求解器,SciPy 默认后端 |
| **faiss** | 1.16.1 | 42.2k | 依赖 OpenMP 与 BLAS | †已有 usearch/hnswlib,但 faiss 是向量检索事实标准(42k 星) |
| **dlib** | 20.1 | 14.5k | 单个超大编译单元 | 通用 C++ 算法库(优化、SVM、图像处理) |
| **drogon** | 1.9.14 | 14.5k | 现有 compat 只有 Linux，依赖要改 | 知名度最高的 C++ Web 框架,trantor 已在集合里 |

## 6. 要先定口径的（8）

| 库 | 问题 | 理由 |
|---|---|---|
| **googletest** | 测试框架的接口几乎全是宏，模块里用不上；mcpp 的 mtest 已有 gtest 适配包 | 使用最广的 C++ 测试与 mock 框架 |
| **catch2** | 同上（TEST_CASE / REQUIRE 是宏） | †BDD 风格测试框架 |
| **rapidjson** | 集合里已有多个 JSON 库；但它存量依赖很大，且要钉提交 | †已有多个 JSON 库,但存量依赖极大(SAX/原地解析);是否要第 6 个请维护者定 |
| **dbus** | 许可证是 AFL-2.1 或 GPL-2.0+ 二选一，没有常见的宽松许可 | Linux 桌面和系统服务的进程间通信标准 |
| **libudev** | 现成 compat 是 libudev-zero（替代实现，295 星），不是 systemd 的 libudev | 设备枚举与热插拔的通用接口 |
| **cimg** | 许可证 CeCILL-C（类似 LGPL） | †单头图像处理库(区别于 opencv 的体量) |
| **portable_file_dialogs** | 许可证 WTFPL；和清单里的 tinyfiledialogs 同类 | 无依赖的跨平台文件对话框 |
| **opensubdiv** | 许可证 TOST-1.0（改过的 Apache） | Pixar 细分曲面库 |

另外两条影响上面清单的口径：

1. **能否把生成好的源文件写进描述符？** `jq`、`libzip`、`libedit` 需要（不只是配置头）。不允许的话这三个退出。
2. **`antlr4_runtime`** 只收运行时，语法解析器由使用者事先用 Java 工具生成。是否算“使用者构建里无代码生成”，需要确认。

## 7. 开工前要处理的事

| 事项 | 涉及 |
|---|---|
| 缺 `compat.libjpeg`（现有 `libjpeg_turbo` 是独立仓库的转发特性） | `qpdf` 必需；`leptonica`、`libgd`、`libuvc` 的 JPEG 支持 |
| 要先建依赖描述符 | `libmatroska`（libebml）、`libheif`（libde265）、`libdatachannel`（libjuice）、`avro-c`（jansson）、`libacl`（attr）、`libbsd`（libmd）、`metis`（GKlib） |
| 重复符号（用现有 `tools/check_symbols.py` 查） | `sdl3_mixer` 对 `dr_libs`、`stb`；`osqp` 对 `suitesparse`；`reflectcpp`（备选）自带 yyjson |
| macOS 要按 Objective-C 编译部分源文件 | `sokol`（必需）、`sdl3_image`（可选），要先确认 mcpp 支持 `.m` |
| SDL3 卫星库要和独立仓库 `sdl3` 用同一个 `compat.sdl3` 版本 | `sdl3_image`、`sdl3_ttf`、`sdl3_mixer` |
| 名字易混 | `libacl`（POSIX ACL）和现有的 `acl`（动画压缩） |
| 主要接口是宏 | `tracy`、`benchmark`（部分），使用者要 include `<mwrap/<lib>/macros.hpp>` |
| 下载源不固定 | `libyuv`（googlesource 归档），要镜像到 xlings-res |
| CI 容量 | 203 加 100 个以后库数到 303，全量分片和 `tests/all-features` 要按大类再拆 |

## 8. 备选与不收

**备选（195 个，符合口径但同领域已有更合适的）：**alembic、angelscript、apr、apriltag、argon2、argtable3、armadillo、bearssl、bitsery、blurhash、box3d、bsdiff、bzip3、c-periphery、cdt、cgns、chaiscript、chromaprint、cista、cmark、cmsis-dsp、cnpy、concurrencpp、cpp_ipc、cppzmq、cryptopp、d3d12ma、dataframe、detours、dlfcn-win32、double_conversion、dqlite、eastl、erfa、exprtk、fann、fatfs、finalcut、fishhook、flashdb、flite、foonathan_memory、fplus、frugally_deep、fusion、game_music_emu、geometry_central、gflags、glog、gperftools、graphite2、heatshrink、im3d、imath、imgui_file_dialog、imgui_node_editor、isl、janet、jsonnet、kissat、laszip、ldns、libaec、libaio、libbacktrace、libbluray、libccd、libcuckoo、libcups、libde265、libdmtx、libdwarf、libebml、libgbm、libgsm、libhackrf、libiio、libinjection、libiscsi、libjuice、liblbfgs、liblc3、liblo、libmspack、libmtp、libnet、libnfs、libopusenc、libplist、libraqm、librtmp、libseat、libsixel、libspatialindex、libstrophe、libtess2、libtomcrypt、libtommath、libucl、libv4l、libxmp、libyang、lp_solve、lzfse、lzlib、materialx、mdbtools、micro-ecc、minmea、mir、mongocxx、mpc、mpc-gnu、mpg123、msdf_atlas_gen、nana、nanobench、nanovg、ndpi、neco、netcode、numcpp、nuraft、oatpp、odpi、openmesh、opentimelineio、openxlsx、opusfile、orocos_kdl、paho_mqttpp、pcsclite、pdcurses、pdqsort、peglib、physfs、pocketsphinx、primesieve、pystring、qrcodegen、quickfix、quirc、rapidcheck、raygui、readstat、redis_plus_plus、reflectcpp、remotery、rhash、robin_map、rtklib、rttr、rvo2、sbc、scs、sdl3_net、serd、sha1collisiondetection、simpleini、sljit、snmalloc、sonic、squashfuse、squirrel、stk、stringzilla、talloc、theora、tidy-html5、tinyexpr、tinysoundfont、tlsf、tpm2-tss、tre、type_safe、udunits、umka、uvw、vgmstream、wasm3、wavpack、wepoll、woff2、wren、xatlas、xbyak、xdelta3、xerces_c、xls、xmlsec、yojimbo、zchunk、zfp、zopfli、zydis。
每一行的版本、许可证、构建形态见候选表。

**不收：**两路调研另外排除了约 481 个名字，主要原因是纯 GPL、上游自带模块（应直接进 mcpp-index，如 CLI11、glm、FTXUI、cpr、
argparse、oneTBB）、需要构建期代码生成（capnproto、sentencepiece、libepoxy）、功能重复、已归档。

## 9. 执行时采用的默认决定

§6 和报告里的问题没有逐条答复就下达了开始实现的指令，按建议默认执行，随时可改：

| 问题 | 默认 |
|---|---|
| 本轮范围 | 第一梯队 100 个；第二梯队在第一梯队完成后视余量再定 |
| 偏重的 16 个、`googletest`、`catch2`、`dbus`、`libudev` | 不做 |
| 低星但靠发行版打包过线的 | 收 |
| 生成好的源文件写进描述符（`jq`、`libzip`） | 允许 |
| `antlr4_runtime` 只收运行时 | 收 |
| mcpplibs/mwrap、mcpp-index 的 PR | 不开；全部留在 fork，何时提交主仓库由维护者决定 |

## 10. 上一批的开发经验（2026-12-23/24，97 个 C 库加 trantor-openssl）

### 10.1 流程

- 子代理只在自己的工作树里写库、本机验证、一库一提交；推送、CI、合并只由集成方做。
- 共享文件（`mcpp.toml`、`catalog.toml`、`owned.toml`、`tests/all-features`）用脚本按结构重放，不手工解冲突；
  README 表格用 `gen_readme.py` 重新生成。一次手工解冲突加链式命令把冲突标记提交了进去，之后解冲突单独一步、先核对再提交。
- **每个批次的 CI 都要带 `core`**（伞模块）。有两批没带，重复符号（`libserialport` 和 `libinput` 都定义 `list_append`）进了汇总分支。
- 一批一个分支：同一分支上新的手动运行会取消上一次。
- 按单个 job 判定，不看整个 run；Windows ARM64 的 job 是 `continue-on-error`，失败不会让 run 变红。
- `xorg.freedesktop.org`、`dri.freedesktop.org` 在 CI 上下载超时。解决办法是镜像到 `xlings-res/<名字>`，标签 `<版本>-src`；改下载地址要抬 `revision`。
- 机器可能重启并清空刚写的文件：一个库过了就提交一个。

### 10.2 描述符

- mcpp 编译源文件清单；不用 `install()` 钩子跑构建系统，不依赖构建工具；配置头写固定内容，平台差异在头里用预处理判断。
- 一个程序一份实现：自带依赖换成 `compat.<dep>`；描述符写范围，精确版本只写在 `[feature-deps]`。需要钉死时写 `"=x.y.z"`，
  裸版本号在第二个范围请求加入时会被抬到最新版。
- 静态库不能定义通用的全局符号名；撞名就在描述符里改名。用 `tools/check_symbols.py` 查。
- `-D_GNU_SOURCE` 只放 `linux` 块。已有描述符影响所有使用者，尽量不改。
- 带 mtest 的测试工程同时带 `mcpplibs` 索引：mcpp-index 里有同名 compat 时装的是索引副本，本地改描述符在版本同步前不生效。
- 模块导出的每个函数都要能链接：上游配置没编进去的，在 `surface.toml` 里写明原因跳过。

### 10.3 模块与导出

- CI 只编 dev。有的头只在 `_DEBUG` 下声明函数（sqlite3、flecs、libwebsockets），release 下 `export using` 会失败：每个库跑一次 release。
- CI 的导出审计看不到 `/usr/include`，本机 Clang 看得到：本机审计时用带 `-nostdlibinc` 的编译器包装；需要第三方头时在
  `modules/<lib>/audit/` 放桩头。
- 上游头在 `extern "C"` 里 include 了指令集 intrinsics 时，GCC 报 "conflicting language linkage"（croaring）。
- Clang 23.1.3 在 import 模块加 `<cstdio>` 的文件里对 `std::remove(path)` 死循环：测试用 `::remove` 或 `unlink`。
- GCC 16 在同一单元 import `abseil.log` 和 protobuf 模块会崩（mcpp#1126），不要当成本次改动引起的。

### 10.4 Windows 与 cl.exe（CI 的 ARM64 用它）

- 忽略 `-include`；`c_standard` 不传给它（C11 要加 `/std:c17`，原子操作再加 `/experimental:c11atomics`）。
- `ldflags` 里的 `-lws2_32` 无效，用 `runtime.libraries`。GCC 扩展要有回退，否则记 `NOT_ON windows-arm64`。
- 头里的 `static inline` 函数导入方用不了（C2129）；全局模块片段里的函数可能报二义（C2668、C2871、C2872）。
- 配置头不能定义 `_DEBUG`；上游的 Windows 宏（`UNICODE`、`_WIN32_WINNT` 等）从它的构建文件里取；`_MSC_VER` 分支要读一遍。
- 私有的 `gettimeofday`、`list_*` 一类被两个库定义就是 LNK2005；`#pragma comment(lib, …)` 要用依赖边补丁去掉。
- 测试和模板里的服务线程在连接失败时必须退出，否则 CI 会挂住。

### 10.5 本批新增：C++ 库

现有 C++ 模块（`nanoflann`、`clipper2`、`spdlog` 等）给出的做法：

- `surface.toml` 写 `lang = "c++"`、`namespaces`、`exclude-namespaces`，审计走 Clang AST；`new_lib.py` 用 `--namespace`、`--std`。
- 命名空间作用域的 `const` / `static` 常量是内部链接，不能 `using`：在 `mcpplibs::mwrap::<lib>` 里重新声明。
- 头里的模板用到内部链接实体时，用依赖边补丁改成 `inline`（`modules/clipper2/patches/`）。
- 头文件库的实现单元如果需要（单头带 `*_IMPLEMENTATION`），放进 compat 描述符的生成文件，不放进模块单元。

### 10.6 头文件隔离与符号重名（本批实现中发现）

- 依赖方看到的目录会排在工具链自带目录之前。很多 compat 包把整个源码目录放进了 `include_dirs`：`compat.libpcap` 根目录的
  `VERSION` 在不区分大小写的 macOS 上顶替了 C++ 的 `<version>`，全库编译因此失败；十个包同时公开了各自的 `config.h`。
- 规则：只公开上游会安装的头。构建用目录同时写进 `private_include_dirs`；公开头和内部头混在一起的，把该目录设为私有，
  在 `mcpp_generated/public` 里逐个写转发头（相对路径）。`"*"` 匹配包目录下的每一个目录，包括 `mcpp_generated`。
- `tools/check_headers.py` 读全库编译的 `compile_commands.json`（依赖方的目录以 `-isystem` 出现），拒绝与标准头、系统头
  或其他包重名的公开头；有意的替换在文件里列出并写原因。CI 的 "all libraries on" 在 Linux 和 macOS 上运行它。
- 全库一起链接才会暴露的重名：`libattr`/`ncurses` 的 `attr_get`、`libbsd`/`libelf` 的 `nlist`、`libbsd`/`libpq` 的
  `getpeereid`。做法是给其中一份换链接名（`#pragma redefine_extname`，内部函数用 `-D`），源码名不变。

### 10.8 第一梯队实现中新发现的（2026-12-24）

**CI 与分支**

- 批次分支的 CI 只跑本批的库（`-f modules="<库…>"`，不带 `core`）；`core` 和全库任务只在汇总分支上跑一次。
- 同一分支再次触发会取消上一次运行。
- `test_module.py --clean` 现在也删 mcpp 缓存里独立包的模块：clang 缓存的模块记着构建时项目内的头文件路径，项目清掉后，
  同一 runner 上的下一个库读不了它。

**cl.exe 与 Windows**

- 路径上限 260 字符：深目录库的转发头不要写成相对自身目录的 `../../../…`，写成从公开包含目录算起的 `<../../…>`。
- 不认 `-include`，用 `target_cfg` 里的 `/FI`。上游靠间接包含拿到 `<chrono>` 一类的，Windows 上会缺。
- 上游的 `inline namespace` 在模块里要写全：`export namespace a::inline b`。
- 导入方用到的、命名空间作用域的 `static` / `const` 实体要在特性边上补成 `inline`。
- 导入的内联函数里用到带析构的 `thread_local` 会链接失败（`__tlregdtor`），只能记进 `NOT_ON`。
- `link.exe` 忽略 `-l` 参数：Windows 的系统库写 `runtime = { libraries = {…} }`，不写进 `ldflags`。
- ARM64 的 `cl.exe` 定义 `_UTF8`，按它选字符类型的库（`plog`）在那里是窄字符。
- 导入方里 `cl.exe` 可能无法常量求值自定义字面量（`libpqxx` 的 `_zv`），在特性边上改成构造函数写法。
- 上游头把 POSIX 名定义成宏（`usrsctp` 的 `SHUT_RD` 等）时，模块声明同名常量前要 `#undef`。

**描述符**

- 从 mcpp-index 收编描述符，要取它 main 分支的当前版本，不取本机 registry 的快照，否则会丢 CN 镜像和 `revision`。
- `compat_index.py adopt` 会覆盖合集里更新的同名描述符，执行后查 `git status`。
- `private_include_dirs` 只对同时写在 `include_dirs` 里的条目生效。
- 一个程序里同一个 compat 包只能有一种变体：某条依赖边打了补丁、另一条没打，解析时直接报错。被别的包依赖的库，修复写进
  描述符（例如转发头），不写在特性边上（`libspng` 与 `libjpeg_turbo`）。
- 一个依赖第一次进全库编译时（`sdl3_image` 带进 `compat.sdl3`），它公开的目录也第一次进来：SDL 自带的旧 Vulkan 头盖过
  了 `compat.vulkan-headers`。头文件扫描报出的重名不能当作存量忽略。
- 依赖方只搜上游会安装的目录。自带的第三方头（SDL 的 Khronos 头）设为私有；只为补一个头而存在的包只公开那个头
  （`compat.glx-headers` 只给 `GL/glx.h`，GL 头归 `compat.opengl`）。
- 两个库有同名公开头（TagLib 与 libopusfile 的 `opusfile.h`）：一方只保留带前缀的写法。
- 收窄公共头之后要核对依赖方拿到的内容没有变少：`glx-headers` 只留 `GL/glx.h` 时，SDL3 使用者的 `<GL/gl.h>` 退成
  core profile，`glBegin` 一类没了，CI 没有发现。同一个头名只留一个提供者（`compat.opengl`），更完整的版本由它按
  `__has_include` 转过去；用 compat 头测试钉住（`modules/sdl3_image/tests/compat`）。
- clang 缓存的独立包 BMI 会记住某个测试目录里的头文件路径，目录删掉后要清掉对应缓存条目。
- 全库编译、`check_headers.py`、`check_symbols.py` 要在汇总分支上每合几批就本地跑一次，不要留到最后一次 CI。
- clang 一个编译单元只有 2 GiB 源码位置：汇总模块导入约 300 个库时 llvm 报 `ran out of source locations`。全库测试
  在 llvm 下分两组构建；一次开启约 250 个以上库的使用者同样会撞上。
- 本地重跑全库检查前先删 `tests/all-features/target`：`compile_commands.json` 会累积旧构建的条目，头文件检查因此误报。
- `check_symbols.py` 只扫 compat 包。独立 `-m` 包自带的第三方副本（`libjpeg-turbo-m` 的 spng）和 compat 包重名，要到
  链接时才发现。
- `cl.exe` 在导入方内联实例化到头里的 `static inline` 函数时报 C2129，补丁改成 `inline`。

**模块接口**

- 上游用 `namespace _ {…} using namespace _;` 公开的名字，不能 `using` 进外层命名空间：隐藏友元会撞名，函数模板会被 ADL
  找到而无限递归。在原辅助命名空间里导出，再导出同样的 `using namespace` 指令（`modules/range_v3`）。
- AST 的 JSON 转储放不进内存的头文件库，在 `surface.toml` 里写 `dump = "text"`（range-v3：JSON 25 GB，文本 2.9 GB 流式读）。
- 自带依赖副本又和合集里打过补丁的同名包冲突时，可以私有地用自带副本并改名编译（`compat.taglib` 的 utfcpp）。

**已知问题**

- `libdatachannel`：Windows x64 + LLVM 上，导入模块的程序调用 `rtc::Cleanup()` 会堆损坏；只用头文件正常，ARM64 的
  `cl.exe` 正常。原因未定位（推测是 clang 在 MSVC ABI 下为模块导入方生成代码的问题）。模板不调用它，模块 README 写明。

**暂不收**

- `luau`：C API 和 `lua` 同名但是 C++ 链接，两者不能同时导入，需要先定接口方案。
- `wil`：几百个带 `return` 的宏，接口依赖包含顺序，需要在 Windows 上单独设计。
- `crow`：Windows x64 启动即崩，cl.exe ARM64 编不过 Boost.System，适合做独立 `-m` 仓库。

### 10.7 发布（本批不做，记在这里）

- mcpp-index 同步前先把重名描述符从 `pkgs/compat` 挪到 `pkgs/mwrap-compat`，`git grep` 旧路径并跑 `tools/ci/tests`。
- 版本要等索引的 "Publish Index Artifact" 跑完才能解析；CN 镜像用 gitany 补到 GitCode。

## 11. 任务拆解

100 个库分 14 批。一批由一个子代理做完，一库一提交。顺序：现成 compat 和头文件库在前，需要新写描述符的按体量排后。

| 批 | 类型 | 库 | 要点 |
|---|---|---|---|
| b01 | 现成 compat（C++） | `sqlitecpp`、`soci`、`mio`、`xsimd`、`etl`、`jwt_cpp`、`libcoro` | C++ 流程试点；`soci`、`sqlitecpp` 的依赖版本 |
| b02 | 现成 compat（图形、网络） | `uwebsockets`、`crow`、`msdfgen`、`thorvg`、`zxing_cpp`、`vma` | `crow` 要 `boost-asio` |
| b03 | Linux 与系统（C） | `libX11`、`xcb`、`libbsd`、`libacl`、`tinyfiledialogs`、`portaudio` | 前两个现成；依赖 `libmd`、`libattr` |
| b04 | 头文件库（C++） | `range_v3`、`immer`、`frozen`、`gsl`、`parallel_hashmap`、`cxxopts`、`cereal`、`indicators` | 内部链接常量 |
| b05 | 头文件库 | `entt`、`pegtl`、`earcut`、`fastnoiselite`、`nuklear`、`minicoro`、`sol2`、`inja`、`xtensor` | `inja` 要 nlohmann 头，`xtensor` 要 `xtl` |
| b06 | 编译型 C++（小） | `simdutf`、`ada`、`snappy`、`yoga`、`tinyxml2`、`enkits`、`vk_bootstrap`、`backward` | |
| b07 | 编译型 C++（中） | `date`、`benchmark`、`hunspell`、`spirv_cross`、`geographiclib`、`asmjit`、`ozz_animation`、`tracy` | `tracy` 主要是宏 |
| b08 | 网络与数据库（C++） | `libzmq`、`libpqxx`、`prometheus_cpp`、`usrsctp`、`libdatachannel`、`srt`、`workflow` | `libdatachannel` 要 `libjuice` |
| b09 | 媒体与语言（C++） | `libraw`、`libheif`、`taglib`、`libopenmpt`、`draco`、`libyuv`、`luau`、`antlr4_runtime` | `libheif` 要 `libde265`；`libyuv` 归档校验值 |
| b10 | 编译型 C（一） | `libdeflate`、`sqlite-vec`、`h3`、`volk`、`enet`、`openjpeg`、`base64`、`libconfig`、`reproc` | |
| b11 | 编译型 C（二） | `lame`、`rnnoise`、`qhull`、`mpdecimal`、`nlopt`、`osqp`、`ufbx`、`cfitsio` | |
| b12 | 编译型 C（三） | `jq`、`libzip`、`libxslt`、`lexbor`、`libssh`、`nats.c`、`leptonica`、`sokol` | 固定生成源文件；`sokol` 的 macOS 要 `.m` |
| b13 | ImGui 与 SDL3 卫星库 | `implot`、`imguizmo`、`sdl3_image`、`sdl3_ttf`、`sdl3_mixer` | 版本和 `imgui`、`sdl3` 对齐；重复符号 |
| b14 | 要先改工具或定设计 | `minhook`、`wil`、`qpdf` | 只支持 Windows 的写法和导出审计；libjpeg 只能有一份 |

前置任务：

| # | 任务 | 在哪批之前 |
|---|---|---|
| T0 | fork 分支、草稿 PR、批量脚本支持 C++、按库清缓存的脚本 | b01 |
| T1 | `WINDOWS_ONLY`（仿 `LINUX_ONLY`），Windows 头的审计桩 | b14 |
| T2 | 决定 `qpdf` 的 libjpeg 从哪来（不能和 `libjpeg_turbo` 独立包链两份） | b14 |

收尾：全量跑一次 `modules=all`；release 配置扫一遍导出；`check_symbols.py` 查重复符号；汇总报告。

## 12. 实现与推进策略

- **分工：** 同时最多 4 个写库子代理（上限 5，按本机负载决定），一批用一个新的子代理；集成、推送、CI、清理由主代理做。
- **分支：** 汇总 `next-libs`（只进过了门槛的）、基线 `next-libs-base`（等于上游 `main` cc3e42a）、每批 `next-libs-bNN`。
  fork 内开草稿 PR `next-libs` → `next-libs-base` 做跟踪清单，CI 不会被它触发。
- **门槛：** 本机 gcc@16.2.0、llvm@23.1.3 的测试和模板通过，release 配置通过，导出审计、`check_repo.py` 通过；CI 上非 macOS 的
  job 成功；macOS 5 分钟分不到 runner 记为未跑；下载超时只重跑失败 job，最多 2 次。
- **CI：** `gh workflow run ci.yml -R openmci/mwrap --ref <批分支> -f modules="core <库…>" -f macos=true`。
- **空间：** 每个库测完删它的 `target/`；一批合入汇总分支并验证后，定点删掉这批的构建缓存（该批新增 compat 的包缓存、
  输入文件在该批工作树里的单元）。共享缓存里别的条目不动；不用 `test_module.py --clean`。剩余低于 20G 时停止派新批次并清理，低于 10G 停下报告。
