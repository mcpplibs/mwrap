# mwrap 仓库设计方案

> 日期：2026-12-06
> 状态：草案，待 review。PR1 建立了基础结构（清单、核心模块、CI、工具、规范镜像、名单），并按 review 定下的
> "内置 + 独立仓库"两类实现：新写内置 cjson、lz4、utf8proc；从 mcpplibs 下迁入 28 个不复杂的官方封装，从
> Sunrisepeak/sqlite3-m 迁入 sqlite3；复杂的保留独立仓库（20 个，其中 slint、llama.cpp 已接为 feature）。共 34 个 feature。
> 包尚未发布，迁走的仓库尚未归档（合入后进行）。实现中的实测结果写在第 12 节。
> 标注约定：未标注的条目是讨论中已确定的方向；标【提议】的是起草时补充、需要确认的；
> 标【待验证】的是依赖 mcpp 引擎行为、尚未实测的。

## 1. 背景

mwrap 规范目前在 `mcpp-index/docs/mwrap.md`，封装以"一库一仓"的形式存在于
`mcpplibs/<lib>-m`。2026-12-06 核对到的现状：

- mcpp-index 的 `pkgs/mwrap/` 下有 51 个描述符，其中 3 个是个人封装
  （`farnaherry.blake3`、`farnaherry.boringssl`、`farnaherry.brotli`）。
- 样板重复：本地 20 个 `-m` 仓库中，`tools/check_mwrap_release.py` 有 19 份逐字节相同，
  `release.yml`、`test_template.py` 基本是复制的。
- 多数封装很薄：lua-m、md4c-m、mimalloc-m、libpng-m、quickjs-ng-m 只有 30 来个文件、
  2–4 个 `.cppm`，实现来自 `compat.<lib>`。重的是少数（grpc-m 2969 个文件带 `build.mcpp`，
  jolt-m、acl-m 各 vendor 数百个上游文件）。
- 规范放在索引仓库里是错位的：每个 `-m` 仓库的清单都注释着指回 mcpp-index。
- 加一个库的固定成本高：建仓、CI、发布、描述符、CN 镜像、索引 PR，对薄封装不成比例。

## 2. 目标与非目标

目标：

- 建立 `mcpplibs/mwrap` 仓库，作为 mwrap 规范的归属地和官方认证的模块封装集合。
- 提供总入口包 `mcpplibs.mwrap`：对流行的 C 和 C++ 基础设施库做模块化支持，优先 C 库，
  通过 feature 选择启用哪些库。
- 让"加一个库"在规范和 SOP（skill）支持下成为一个 PR 能完成的事。
- 建立贡献、维护、CI、角色标识和分类体系。

非目标：

- 不为新库服务。新库应在自己的仓库里原生支持模块（见 6.2）。
- 不替代 mcpp-index。索引仍是开放的登记处，任何人都可以按规范自己维护封装；mwrap 集合是 mcpplibs 官方统一维护的那部分。
- 不改动已发布的包。现有 51 个封装的身份、版本和字节保持不变；迁入集合的封装，其原仓库只归档，不改内容（6.6）。
- 不把上游实体搬进新的 C++ 命名空间。上游 API 的拼写不变，这一条沿用现规范。

## 3. 定位：规范与集合

| 层 | 在哪里 | 谁能进 | 含义 |
|---|---|---|---|
| 规范 | mwrap 规范（本仓库 `spec/`，与 mcpp-index 同文） | 任何人 | 任何人都可以按规范封装任何库，并以 `<owner>.mwrap.<lib>` 自己维护、登记到索引 |
| 集合 | 本仓库，包 `mcpplibs.mwrap` | 通过收录规则的库 | mcpplibs 官方统一维护的封装集合 |

mwrap 仓库的三项职责：

1. **规范**：mwrap spec、README 规范、许可规范、集合规则。
2. **官方集合**：包 `mcpplibs.mwrap`，其中的内置封装，及每个版本的锁定名单。
3. **共享设施**：导出审计、模板测试、迁移与加库工具、可复用 CI、加库 SOP 与 skill。

下面两类来源、迁入与归档只是 mcpplibs 官方集合的规则；mwrap 规范本身不变，第三方照样可以按规范自己维护封装。

## 4. 两类来源

| 类别 | 代码位置 | 包身份 | 版本 | `mcpplibs.mwrap.<lib>` 模块的提供者 |
|---|---|---|---|---|
| 内置 | mwrap 仓库 `modules/<lib>/` 等 | 无独立包，是 `mcpplibs.mwrap` 的一部分 | 随 mwrap 总版本；上游版本锁定在 `upstreams/<lib>/` | mwrap 包自己的源码 |
| 独立仓库 | `mcpplibs/<lib>-m`（只能在 mcpplibs 组织下） | `mcpplibs.mwrap.<lib>` | 跟随上游版本（现规范不变） | 独立包 |

> 判据修订：本节“出现即复杂”的判定已由 `2026-12-17-a-tier-migration-and-cn-mirror.md` 第 1 节的阈值判据取代
> （低复杂度、可由 compat 描述符表达的小封装归内置；B/C 档保持独立 `-m`）。下面的表保留为历史记录。

分界：**除非复杂，一律内置**。复杂指以下任一种：

| 判定 | 例子 |
|---|---|
| vendor 上游源码（不只是文档） | opencv（约 1900 个文件）、boost、jolt、acl、libjpeg-turbo、md4c（md4c-html） |
| 有 `build.mcpp`（生成、适配） | openssl（`surface.tsv` 渲染）、grpc、llama.cpp、nanobind、opencv、boost |
| 有补丁或 port 层 | sdl3、recastnavigation、cgltf、onnxruntime |
| 需要构建期工具或插件（`build-dependencies`） | protobuf（protoc）、slint（构建规则插件） |
| 依赖随目标平台不同 | ffmpeg、protobuf（feature 不能带 target_cfg） |

opencv-m 和 ffmpeg-m 是典型的独立仓库。对使用者两类的写法相同：依赖 `mcpplibs.mwrap`，开 feature，
`import mcpplibs.mwrap.<lib>;`。

最初的设计还有第三类"认证第三方"：第三方以 `<owner>.mwrap.<lib>` 维护封装，集合在内部导入它，再经统一命名层以
`mcpplibs.mwrap.<lib>` 导出（PR1 中途实现过，工具 `tools/layer.py`）。review 后取消：集合不依赖个人仓库，第三方的封装
要加入集合，就把实现带进来（内置），复杂的转到 mcpplibs 下的仓库（第 6.3 节）。

## 5. 总入口包 `mcpplibs.mwrap`

### 5.1 feature

每个库一个 feature，名字是库的短名，默认不启用任何库。两类来源在清单中的形态（摘自仓库的 `mcpp.toml`，均已实测）：

```toml
[build]
sources      = ["src/*.cppm"]
include_dirs = ["include"]          # 各库的 <mwrap/<lib>/macros.hpp>；feature 不能加 include 目录

[features]
default         = []
zlib            = { sources = ["modules/zlib/src/*.cppm"] }                         # 内置
box2d           = { sources = ["modules/box2d/src/*.cppm"], flags = [{ glob = "modules/box2d/src/**", cxxflags = ["-ffp-contract=off"] }] }
libwebp-demux   = { sources = ["modules/libwebp/src/demux/*.cppm", "modules/libwebp/src/demux/*.cpp"],
                    implies = ["libwebp"], forward = ["compat.libwebp/demux"] }      # 内置库的子 feature
slint           = []                                                                 # 独立仓库：只有依赖

[feature-deps.zlib]
compat.zlib = "1.3.2"

[feature-deps.slint]
mcpplibs.mwrap.slint = "1.19.0.3"

[feature-deps.llamacpp]                                                              # 版本不是数字：锁 tag
mcpplibs.mwrap.llamacpp = { git = "https://github.com/mcpplibs/llama.cpp-m.git", tag = "mwrap-b10069.2" }
```

只有依赖的 feature 不需要 `reexport`：使用者开启 `slint` 后就能 `import mcpplibs.mwrap.slint;`。子 feature 的名字是
`<lib>-<name>`，隐含 `<lib>`，模块单元里看到的宏是 `MCPP_FEATURE_<LIB>_<NAME>`（迁入时把原来的 `MCPP_FEATURE_<NAME>`
改写过来，如 imgui 的 docking）。

feature 只增不删。库的类别变化时（见 6.5）feature 名和模块名都不变。

### 5.2 版本

- mwrap 有自己的总版本号，与任何上游版本无关。使用者选择的是 mwrap 版本，不直接选择上游版本。
- 用日历版本 `YYYY.M.D.N`（与 mcpp 相同：发布日期加当天序号，不补零，现在是 `2026.12.12.1`），表达"一组一起测过的快照"，避免被读成某个上游的版本。
- 上游版本不由使用者选择，但必须公开：每个 mwrap 版本都附带锁定名单（5.3）。
  使用者仍需要知道拿到的是哪个上游版本，因为它决定 API。
- 需要自己控制上游版本的使用者直接依赖独立包 `mcpplibs.mwrap.<lib>`，不经总入口。

### 5.3 锁定名单

每个 mwrap 版本对应一份名单，列出每个内置库锁定的上游版本、每个独立仓库库锁定的包版本：

| 库 | 类别 | 来源 | 锁定 | 上游版本 |
|---|---|---|---|---|
| zlib | 内置 | `modules/zlib`（迁自 `mcpplibs/zlib-m@mwrap-1.3.2.1`） | `compat.zlib` 1.3.2 | 1.3.2 |
| opencv | 独立仓库 | `mcpplibs.mwrap.opencv` | 5.0.0.1 | 5.0.0 |

名单在仓库根的 `catalog.toml`，是 README 表格的来源（`tools/gen_readme.py`），并由 `tools/check_repo.py` 与目录、
feature、上游记录互相核对。某个 tag 处的 `catalog.toml` 就是该版本的锁定名单。
【提议】进一步让它成为唯一事实源：CODEOWNERS 和根 `mcpp.toml` 的 feature 段也由它生成。

### 5.4 统一的名字

| 项 | 统一形式 |
|---|---|
| 模块 | `mcpplibs.mwrap.<lib>`，子模块 `mcpplibs.mwrap.<lib>.<part>` |
| 封装附加物的命名空间（宏映射、版本常量） | `mcpplibs::mwrap::<lib>` |
| 宏头文件 | `<mwrap/<lib>/macros.hpp>` |
| 模板 | `templates/<lib>`、`templates/<lib>-<name>`（`--template mcpplibs.mwrap@<v>:<lib>`） |
| 上游实体 | 上游原拼写、原命名空间，不变 |

迁入的官方封装原本就叫 `mcpplibs.mwrap.<lib>`，模块名和 API 不变；个人封装迁入时改名（`--rename`）。

（已取消的统一命名层留下一条实测结论，记在第 12 节：GCC 16 读不回"再导出导入的结构体兼同名 typedef"的模块。）

### 5.5 发布

- 发布列车：一个周期内收录的所有库，随下一个 mwrap 版本一起发布。
- 【提议】固定节奏（每月或每季，待定）；发版前冻结，要求全名单在三个平台通过。
- 【提议】某个库在冻结时不通过，就保持上一版的 pin，不拖住整列车。
- 【提议】只含安全修复的补丁版本可以不等周期。

## 6. 收录规则

### 6.1 上游条件（三类来源都适用）

mwrap 的核心目标是对 C 和 C++ 的基础设施做模块化支持，所以上游必须是：

| 条件 | 内容 |
|---|---|
| 知名度 | 已定（取代"非新库"的年限提议）：上游仓库 1000+ star，或有等量的知名度（不在 GitHub 上的老牌基础设施项目）；或开发者自己维护的 `-m` 仓库 100+ star 且上游当前只有头文件、不支持模块。上游已支持模块的直接添加到 mcpp-index，不走 mwrap |
| 知名 | 高 star，或等量名气。【提议】等量名气的客观指标：被 Debian、vcpkg、Conan、Homebrew 等主流发行渠道收录，或是其它知名项目的依赖 |
| 属性 | 知名头文件库或基础设施库，不收一般的库。【提议】判断标准是"被别的库和程序当零件用"，应用和大型框架不属于此类 |
| 状态 | 仍在维护，许可证与 Apache-2.0 封装兼容 |
| 排除 | 上游已提供官方模块支持的 |

【提议】范围清单（范围之外不收，范围之内由仓库维护者裁定）：压缩、哈希与加密、解析与序列化、
数据库、网络基础、文本与编码、图像与音频解码、内存与并发、数学与几何、脚本与嵌入语言、
系统与 libc。分类只是名单里的字段，不进入包名和模块名。

### 6.2 新库的去向

- 新 C++ 库：在自己的仓库里原生提供模块，以自己的命名空间进入 mcpp-index。
- 新 C 库：在自己的仓库里随库附带 `.cppm`（索引中 wayland 的做法：模块层随库发布）。
- 索引里已有先例：`fmtlib.fmt`、`nlohmann.json`、`marzer.tomlplusplus` 以上游自己的名字登记，
  不经过 mwrap。

### 6.3 已有封装的加入

- 已有封装（组织自己的 `mcpplibs/<lib>-m`，或个人的 `<owner>.mwrap.<lib>`）加入集合，就是把实现带进 mwrap 仓库
  （`tools/migrate_repo.py`），此后由集合统一维护；复杂的转到 mcpplibs 下的独立仓库。集合不依赖个人仓库。
- 个人封装的 star 数是评审的参考，不是硬性规则（review 确定）。
- 加入不改动原仓库和已发布的包；个人封装可以照旧按规范自己维护。sqlite3 是这样加入的第一个个人封装
  （`Sunrisepeak/sqlite3-m@5c00566`），原仓库保留为按规范自行维护的示例。
- 门禁：测试与模板四平台通过、双语 README（集合层面）、导出审计（新写的内置库必须有 `surface.toml`；迁入的库后续补上）。

### 6.4 状态

| 状态 | 位置 | 含义 |
|---|---|---|
| 候选 | mwrap 仓库，`status = "candidate"` | 在 mwrap 的 CI 里测试，尚未决定收录；发版时拒绝 |
| 已认证 | 某个 mwrap 版本的锁定名单 | 随该版本发布 |

经评审合入的 PR 加入的库即为已认证；候选只在需要先测试再决定时使用（`new_lib.py --candidate`）。

### 6.5 迁入、毕业与退出

> 判据修订见 `2026-12-17-a-tier-migration-and-cn-mirror.md`：A 档低复杂度封装（cgltf、meshoptimizer、manifold、
> basis_universal、md4c、acl）按该方案迁入内置，普通迁移 PR 的 compat 描述符保持单一上游 URL，CN 镜像由维护者
> 单独维护；B/C 档保持独立仓库。

- **迁入**（独立仓库 → 内置）：不复杂的独立仓库按发布 tag 迁进 mwrap，此后在这里维护。原仓库归档（只读），已发布的包
  留在索引、照常可装（见 6.6）。
- **毕业**（内置 → 独立仓库）：内置库变复杂后迁到 `mcpplibs/<lib>-m`。总入口里同名 feature 从"自带源码"改为
  "依赖独立包"，模块名不变。一个库名只分配一次。
- 【提议】**退出**：上游自己提供官方模块后，mwrap 里的条目先改为转发，再标记弃用。mwrap 的范围随生态模块化自然收缩。

### 6.6 简单官方仓库的迁移（PR1 完成）

调查了 mcpplibs 下全部 48 个官方封装仓库（文件数、`build.mcpp`、vendor 的上游源码、补丁与 port、feature、依赖，
以及彼此之间的依赖）：

- **迁入 28 个**：zlib、zstd、xz、libarchive、mbedtls、xxhash、freetype、harfbuzz、fribidi、sheenbidi、libpng、libwebp、
  wuffs、libvpx、opus、miniaudio、dr_libs、lua、quickjs_ng、pocketpy、libc、abseil、mimalloc、concurrentqueue、box2d、
  imgui、accesskit、godot_cpp；连同个人试点 sqlite3，共 29 个。都按名单版本的发布 tag 迁入（`migrated-from`），原样保留
  模块单元、宏头文件、测试（含测试数据、两个嵌套测试工程）、模板和上游文档。
- **保留独立仓库 20 个**：openssl、opencv、ffmpeg、boost、grpc、llama.cpp、nanobind、protobuf、libjpeg-turbo、
  basis_universal、jolt、manifold、meshoptimizer、cgltf、recastnavigation、acl、md4c、sdl3、slint、onnxruntime（判定见第 4 节）。
- 仓库之间的依赖只有一条：opencv-m 依赖 onnxruntime-m，两者都保留独立，所以集合内部不会出现内置库与同名旧包并存。
- 迁移工具 `tools/migrate_repo.py` 机械完成：`src/`、`include/`、`tests/`、`templates/`、`upstream/` 各归其位，清单变成
  feature、子 feature 和 `[feature-deps]`，上游记录的归档、哈希、许可证取自 mcpp-index 的 compat 描述符（实现真正构建自它），
  多归档的（opus：opus、opusfile、ogg）记为 `[[archive]]`，C 标准库记为 `standard = true`。需要手工处理的只有一处：
  box2d 的一个测试引用了 examples 下的头文件，已拷到测试旁边。原仓库的 examples/、conformance/ 没有迁。
- 迁入库的导出审计：原仓库各自的审计脚本依赖其布局，没有迁；`tools/surface.py` 的 `surface.toml` 后续逐个补上。
- **老的不动，保留可用性**：不修改原仓库的内容、tag、release，不修改 mcpp-index 的描述符；已发布的
  `mcpplibs.mwrap.<lib>` 各版本照常可装。
- **归档**：PR1 合入之后，把迁走的 28 个仓库设为 archived（只读）。在合入之前归档，实现就只存在于未合入的 PR 里，所以放在
  合入之后，作为单独一步。
- **同名模块**：集合的 `mcpplibs.mwrap.zlib` 与旧包 `mcpplibs.mwrap.zlib` 是同名的两个模块，mcpp 拒绝在一个程序里同时链接
  （"One module per name in each program"）。程序从旧包换到集合要一步换完；以后新的独立仓库若需要某个内置库，依赖集合的
  feature，而不是旧包。

## 7. 仓库布局

PR1 建立的结构：

```text
mwrap/
  README.md  README.zh.md      简介、用法、库表格（表格由 catalog.toml 生成）
  LICENSE  NOTICE              封装为 Apache-2.0，上游保留各自许可
  mcpp.toml                    包 mcpplibs.mwrap：核心模块，加每个库一个 feature
  .xlings.json                 锁定的 mcpp 与 Python 版本（CI 和本地都由 xlings 安装）
  catalog.toml                 名单：分类，以及每个库的类别、简介、主页、上游版本、来源
  src/mwrap.cppm               核心模块 mcpplibs.mwrap：集合自身的版本信息
  tests/                       核心模块的测试
  modules/<lib>/               每个 feature 一个目录：内置封装（单元、测试），或独立仓库库的 feature 测试
  include/mwrap/<lib>/         内置库必须保持为宏的部分（macros.hpp 等）
  templates/<lib>[-<name>]/    各库的模板工程；templates/quickstart 是集合自己的默认模板
  upstreams/<lib>/             内置库的上游记录：版本、来源、哈希、许可证、迁移来源，及原样保留的上游文档
  spec/                        规范，与 mcpp-index 的 docs/mwrap*.md 逐字节相同
  tools/                       加库、迁入、导出审计、选库、按库测试、模板测试、一致性检查、README 生成、规范比对
  docs/                        集合规则、贡献流程（中英）、维护者
  .github/workflows/ci.yml     CI
  .github/actions/setup-xlings/ 安装 xlings 及 .xlings.json 锁定的 mcpp、Python，可选地设定工具链
  .agents/docs/                设计与计划记录
  .agents/skills/              加库 SOP 的 skill（mwrap-add-library）
```

`modules/<lib>/` 内部按类别不同（详见 `modules/README.md`）：

| 类别 | 内容 |
|---|---|
| 内置 | `src/`（根模块 `src/<lib>.cppm` 及其它单元）、`tests/`（测试工程；测试源码、数据与嵌套测试工程都直接在 `tests/` 下，清单 `[test] discover = ["*.cpp"]`）、`README.md`、`surface.toml`（导出审计；迁入的库后续补） |
| 独立仓库 | `tests/`、`README.md`（证明 feature 带来了这个库） |

宏头文件不放在 `modules/<lib>/` 里，而在仓库根的 `include/`：feature 不能加 include 目录（feature 的表只接受
`implies`、`forward`、`defines`、`sources`、`flags` 等），所以由 `[build] include_dirs` 统一提供；未开启的库的头文件对使用者无害。
模板同理放在仓库根的 `templates/`（模板属于包），按库命名，随该库的测试一起渲染、构建、运行。

`upstreams/<lib>/`（详见 `upstreams/README.md`）：

```text
upstreams/<lib>/
  upstream.toml      name、version、license、source、sha256 或 commit、provider，迁入的另有 migrated-from、note，
                     多归档的 [[archive]]，以及每份保留文档的 path、source、sha256
  LICENSE…           上游许可证，字节不变，保留上游的文件名和相对路径
  README…            上游 README，字节不变
  NOTICE-wrapper     迁入的库：原仓库的 NOTICE
```

上游信息集中在 `upstreams/` 而不是分散在各库目录里，许可证审计和版本盘点只看一个目录。
记录的字段与独立 `-m` 仓库的 `upstream/documents.json` 对应，多出版本和 SPDX 许可证两项。
独立仓库的库不在这里记录，它们的上游信息在各自仓库。

核心模块 `mcpplibs.mwrap` 只导出集合自身的版本（`version_major`、`version_minor`、`version_patch`、
`version_string`），不导出任何库。库一律通过 `mcpplibs.mwrap.<lib>` 导入。
【提议】有了内置库之后，核心模块再提供"本次构建启用了哪些库、各自的上游版本"的查询。

## 8. CI

目标：改动只触发对应库的测试，保留手动触发的全量测试。

| 改动 | 触发 |
|---|---|
| `modules/<lib>/**`、`upstreams/<lib>/**`、`include/mwrap/<lib>/**`、`templates/<lib>[-<name>]/**` | 该库（测试工程、嵌套测试工程、模板） |
| `mcpp.toml` 中某个库自己的 feature、`feature-deps` | 该库 |
| `mcpp.toml` 的其它部分 | 全部 |
| `src/`、`.xlings.json`、`.github/`、选库和按库测试的脚本 | 全部 |
| `tests/`、`templates/quickstart/` | 核心包 |
| `spec/` | 规范比对 |
| 文档、`catalog.toml`、README | 只跑记录检查 |
| 手动触发，输入 `all`（默认） | 全部 |
| 手动触发，输入库名 | 指定的库 |

`mcpp.toml` 按内容而不是按文件判断：升级一个库的依赖版本、新增一个库都要改根清单，
如果改清单就触发全部，按库触发就失去意义。`tools/select_modules.py` 解析改动前后的清单，
只有某个库自己的段变化时才只选那个库，其余变化（版本号、`default`、构建设置）选全部。
解析失败或拿不到基准版本时也选全部。

作业：

| 作业 | 内容 | 平台 |
|---|---|---|
| records and selection | `check_repo.py`、README 表格与名单一致、工具自身的单元测试、导出审计（`surface.py check --all`）、命名层与渲染一致（`layer.py --check`）、选库 | Linux |
| core | 构建不带任何库的包，跑核心模块测试，渲染并运行模板 | Linux GCC、Linux LLVM、macOS LLVM、Windows LLVM |
| `<lib>` | `tools/test_module.py <lib>`：该库的测试工程 | 同上四个 |
| specification mirror | `spec/` 与 mcpp-index 的 `docs/` 逐字节比对 | Linux |
| CI | 汇总；分支保护只需要要求这一个检查 | Linux |

一个库的测试是它自己的 mcpp 工程 `modules/<lib>/tests`，经 path 依赖本包并开启该库的 feature，
与使用者的写法一致。CI 调用的都是仓库里的脚本，本地可以用同样的命令复现：
`python3 tools/test_module.py <lib>`。

CI 的环境由 xlings 管理：每个作业经 `.github/actions/setup-xlings` 安装 xlings，再按 `.xlings.json` 安装 mcpp
和 Python 3.13（不用 `actions/setup-python`），编译作业再设定工具链；本地 `xlings install` 得到同一套工具。
唯一的例外是导出审计用的 C 预处理器，取 runner 自带的 `cc`（xlings 的 GCC 单独做 `cc -E` 时找不到系统头文件）。

尚未做的：缓存；库多了之后全量运行的分片；每周定时的全量运行；发布 workflow；
供独立 `-m` 仓库引用的可复用 workflow。

## 9. 角色与标识

| 角色 | 职责 | 标识位置 |
|---|---|---|
| 仓库维护者 | 规范、工具、CI、收录裁定、发布 | `docs/` 的维护者名单 |
| 封装维护者 | 某个库的封装，跟进上游版本 | `catalog.toml` 的字段，生成 CODEOWNERS 和名单表格 |
| 上游 | 库本身 | 名单里的名称、版本和许可证；只是标识，不代表上游背书 |

`catalog.toml` 每条记录的字段：`name`、`title`、`summary`/`summary_zh`（一句话简介）、`homepage`（上游主页）、
`category`、`kind`（`builtin` 或 `standalone`）、`upstream`；独立仓库另有 `package`、`version`、`repo`（必须是
`mcpplibs/<...>-m`）；内置库另有 `maintainers`，迁入的有 `migrated-from`；可选 `status`、`featured`。
【提议】后续补充：语言、平台；由 `maintainers` 生成 CODEOWNERS。
名单共 52 个库、12 类：内置 32 个、独立仓库 20 个，其中 34 个已是 feature。README 表格五列：库、feature、简介、
mwrap（`import mcpplibs.mwrap.<lib>;`，链接到根模块的代码：内置的链到本仓库，独立的链到其仓库对应发布 tag）、
上游（版本，链到上游项目）。不折叠的常用库小表是 6 个功能各不相同、名字短、知名度高的库（zlib、libpng、Lua、cJSON、SQLite、Dear ImGui），其余按分类折叠。

## 10. 加库 SOP

已实现：流程写在 `docs/contributing.md`（中英），agent 用的版本是 `.agents/skills/mwrap-add-library/SKILL.md`。三条路：

| 路 | 工具 | 做什么 |
|---|---|---|
| 新写内置封装 | `tools/new_lib.py builtin` | 上游记录、审计配置、测试工程、feature、名单记录，及由 `tools/surface.py skeleton` 从头文件生成的模块草稿；宏的处理（常量、函数、保留为宏、跳过并注明理由）由审计逐条列出 |
| 迁入已有封装 | `tools/migrate_repo.py` | 按发布 tag 迁入单元、宏头文件、测试、模板、上游文档，清单变成 feature 与子 feature，上游记录取自 compat 描述符；个人封装用 `--rename` 改名 |
| 接入独立仓库 | `tools/new_lib.py standalone` | README、feature（依赖名单版本的包，非数字版本锁 tag）；测试工程可选（2026-12-20 起，见 `2026-12-20-standalone-features.md`） |

新写内置库的流程：

1. 对照收录规则确认上游合格，确认 `compat.<lib>` 已存在。
2. 建 `modules/<lib>/` 和 `upstreams/<lib>/`，记录上游版本、哈希和许可证。
3. 写根模块和宏映射，跑导出审计。
4. 写测试工程和模板 `templates/<lib>/`。
5. 在 `mcpp.toml` 加 feature 和 `feature-deps`，在 `catalog.toml` 加记录，重新生成 README 表格。
6. 提 PR。CI 只跑这个库，四个平台通过后合并，随下一个 mwrap 版本发布。

## 11. 与 mcpp-index 的关系

- 规范在两个仓库里是同一份文本：`spec/mwrap*.md`、`spec/zh/mwrap*.md` 与 mcpp-index 的
  `docs/mwrap*.md`、`docs/zh/mwrap*.md` 逐字节相同。索引在评审描述符的地方需要这些规则，
  本仓库是编写封装的地方。修改时两边一起改，`tools/check_spec_sync.py` 负责比对。
- 集合自身的规则（两类来源、迁入与归档、总版本与锁定名单、收录规则）已写成草案 `docs/collection.md`（中英），
  是单独的文档，不并入 `mwrap.md`，这样 `mwrap.md` 可以继续与索引保持一致。其中标"提议"的条目待定。
- "官方关键字专属于组织托管的封装"这一条不用改：取消第三方类别后，`mcpplibs.mwrap.<lib>` 模块只来自 mcpplibs 托管的
  代码（mwrap 仓库，或 `mcpplibs/<lib>-m`）。规范只需补一句：官方封装可以是集合的内置库（不单独成包）。这是两边一起改的规范改动，不在 PR1 里。
- `tests/check_mwrap_repo_identity.lua` 目前强制官方包的 repo 和下载地址在
  `github.com/mcpplibs/<...>-m` 下。总入口包的身份是 namespace `mcpplibs`、name `mwrap`，
  登记到索引时描述符放在哪个目录、是否落入该检查，需要届时确定。
- 迁入的库不改动索引：它们的描述符和各版本保留，旧包照常可装。集合发布后，索引里同一个库会有旧包和集合两个来源，
  需要在索引的说明（或描述符注释）里指向集合，【提议】在集合首次发布时一起做。
- 保留的 20 个独立仓库逐步改为引用 mwrap 仓库的可复用 workflow 和共享工具，不要求一次完成。

## 12. 引擎行为：已实测与待验证

已实测（Linux x86_64，mcpp 2026.11.20.1，GCC 16.1.0 / 16.2.0 与 LLVM 23.1.3）：

1. 包 `mcpplibs.mwrap`（namespace `mcpplibs`，name `mwrap`）可以构建；它用 feature 挂
   `modules/<lib>/src/*.cppm`，导出模块 `mcpplibs.mwrap.<lib>`，`--strict` 下无告警。
2. 嵌套的测试工程经 path 依赖本包并开启 feature，可以同时 `import mcpplibs.mwrap;` 和
   `import mcpplibs.mwrap.<lib>;`。
3. 该包可以与索引里的 `mcpplibs.mwrap.libc` 17.0.0.1 同处一个依赖图，三个模块一起导入通过。
4. **清单书写**：只依赖总入口时，键不加引号（`mcpplibs.mwrap = { … }`）。此时加引号反而是弃用写法：
   mcpp 报弃用警告，`--strict` 拒绝，而本仓库的 CI 用 `--strict`。
   同一个表里同时依赖总入口和某个 `mcpplibs.mwrap.<lib>` 时，两个键不能都不加引号
   （TOML 不能让同一个名字既是值又是表），其中一个加引号。mcpp 的文档 docs/05-dependencies.md
   规定了这种情况，此时带引号的键不在弃用范围内，`--strict` 下无告警。
   以上各种组合在 2026.11.20.1 与 2026.11.27.1 上实测。
   两个都不加引号且值是内联表时 mcpp 的诊断不清楚（一种顺序报"unrecognized key"，另一种顺序没有清单层面的提示，
   依赖被静默丢弃），已提 [mcpp#1043](https://github.com/mcpp-community/mcpp/issues/1043)。
5. 已知限制：feature 不能带 `target_cfg`，所以内置库的源码不能有按平台区分的部分。
   薄封装的平台差异都在 `compat.<lib>` 里，符合这个限制。

第一批库实现时又实测了以下几项（本地 Linux x86_64，GCC 16.1.0 与 LLVM 23.1.3；四个平台以 PR 的 CI 为准）：

6. **只有依赖的 feature**（独立仓库库）：`slint = []` 加 `[feature-deps.slint]` 即可，不需要 `reexport`，
   使用者开启 feature 后能直接 `import mcpplibs.mwrap.slint;`。原待验证第 5 条解决。
7. **内置库的子 feature**：`cjson-utils = { sources = [...], implies = ["cjson"] }`，其 feature 依赖
   `compat.cjson = { version = "1.7.19", features = ["utils"] }` 会与 `cjson` 的依赖合并，开启 compat 的 `utils`。
8. **feature 不能加 include 目录**：feature 的表不接受 `include_dirs`，所以宏头文件统一放在 `include/mwrap/<lib>/`。
9. **`runtime.deploy` 不能按 feature 生效**（原待验证第 1 条）：只开 `zlib` 时，`[[runtime.deploy]]` 列出的 cjson 许可证
   也被部署；而 compat 包自己不部署上游许可证。为了不漏掉已启用库的许可声明，内置库的上游文档全部无条件部署
   （到 `licenses/mwrap/upstreams/<lib>/`），由 `check_repo.py` 保证每份都被部署。部署项的 `from` 支持 glob
   （mcpp 2026.11.17.1 起），所以只要两条：`from = "{LICENSE,NOTICE}"` 和 `from = "upstreams/*/**"`（后者保留
   `<lib>/` 下的相对路径，连同 `upstream.toml` 一起部署），加库不用再改。多部署未启用库的许可证无害，
   漏部署才有问题。若 mcpp 支持按 feature 部署，可再收紧（建议向 mcpp 提需求，尚未提）。
10. **GCC 16 的两跳再导出问题**（原待验证第 4 条，来自已取消的统一命名层）：一个模块再导出从另一个模块导入的、同时是
    结构体标签和同名 typedef 的名字（`typedef struct sqlite3 sqlite3;`）时，GCC 16.1/16.2 读不回这个模块（"failed to read
    compiled module cluster: Bad file data"），Clang 23 正常；三文件最小复现已确认。在全局模块片段里同时包含上游头文件可绕过。
    集合不再有命名层，但以后任何"导入一个模块再逐名导出"的做法都要注意这一点。
11. **git 依赖锁定发布 tag**：`{ git = "...", tag = "mwrap-<version>" }` 可用，`check_repo.py` 要求锁定的是名单版本的 tag。
12. **xlings 的 mcpp 是项目范围的 shim**：在仓库外的临时目录里不能运行，模板测试因此渲染到仓库内的 `target/templates/`。
13. **Windows 的 UCRT 没有可链接的 `printf` 符号**（`__builtin_printf` 在 lld-link 下未定义）：测试里用 `<cstdio>`。
14. **非数字版本不能写成版本依赖**：mcpp 把不是版本范围的版本字符串（llama.cpp 的 `b10069.2`）当作精确索引键并报
    schema 警告，`--strict` 下即为错误，没有别的写法。llamacpp 因此用 git 锁定发布 tag
    （`tag = "mwrap-b10069.2"`）；`check_repo.py` 要求独立仓库锁定的是名单版本或其 `mwrap-<version>` tag。

15. **迁入保持字节与行为**：28 个官方封装按发布 tag 迁入，模块单元、宏头文件、测试原样；改动只有三类：子 feature 的
    `MCPP_FEATURE_<F>` 宏名（imgui 的 docking、viewports）、嵌套测试工程的依赖路径、box2d 一个测试的 include 路径。
    本地抽测 zlib、concurrentqueue、libwebp（含嵌套测试工程和模板）通过，其余以 CI 为准。
16. **迁入时要连同仓库的编译选项**：box2d-m 的 `[build] cxxflags = ["-ffp-contract=off"]` 同样作用于它的测试；迁入后只挂在
    模块单元上，测试里搭场景的浮点运算在 macOS 的 Clang 上被合成 FMA，确定性哈希对不上（Linux 的 GCC 在 -O0 下不合成，
    所以没暴露）。`migrate_repo.py` 现在把仓库的 cxxflags 也写进测试工程。
17. **开窗口的模板**：imgui 的 window、docking 模板在没有显示器的 CI 机器上无法运行。`tools/template_tests.toml` 声明它们，
    Linux 上用 `xvfb-run` 加 `--smoke-test` 运行（与 imgui-m 原来的做法相同），其它平台只构建。

18. **给 agent 的 sheet**：`[package] agent_skill_doc = "docs/skill.md"`（mcpp 2026.12.6.1 起）。一个包只有一份 sheet，所以集合的
    sheet 是入口而不是每库一页：依赖写法、模块与宏的命名规则、feature 列表（`gen_readme.py` 从名单和清单写出，`--check` 防漂移）、
    各库页面与 template 的位置。`.xlings.json` 因此升到 mcpp 2026.12.9.1，`check_repo.py` 检查 sheet 存在、有 front matter、
    不超过 120 行、锁定的 mcpp 认识这个键；`mcpp build --strict` 已在 2026.12.9.1 上通过。README 的快速开始与贡献各有一条折叠的
    agent 提示词，提示词与术语在中英文 README 里都用英文；规范增加"Agent sheet"和"Agent 提示词"两节，需与 mcpp-index 同步。
    尚未验证：包发布后 `mcpp info mcpplibs.mwrap --agent-skill-doc` 的实际输出，以及 payload 是否含 `modules/<lib>/README.md`。

19. **总模块 `import mcpplibs.mwrap;`**：mcpp 编译包的源码时为每个开启的 feature 定义 `MCPP_FEATURE_<NAME>`，所以
    `src/mwrap.cppm` 可以在 `#ifdef` 下 `export import` 各库的模块（`tools/gen_umbrella.py` 写出，`check_repo.py` 检查）。
    GCC 16.1 与 LLVM 23.1.3 上把 37 个内置库一次全开，只 import 总模块，编译、链接、运行通过
    （`tests/all-features`，CI 四个平台）。整体 `export import` 不触发第 10 条的两跳再导出问题。同时发现两个冲突，
    都不是总模块造成的：(a) `xxhash` 与 `lz4`、`zstd`（及带入 lz4 的 `libarchive`）同开时，`#include <xxhash.h>` 找到它们 include
    目录里自带的旧版（compat.lz4 暴露 `lib/`，compat.zstd 暴露 `lib/common`），xxhash 的宏模块无法编译；compat.lz4 还把自带 xxhash.c
    按原名编译，与 compat.xxhash 链接时重复定义。已在 mcpp-index#1017 修复（lz4 只暴露五个公共头的转发、XXH_NAMESPACE=LZ4_，
    zstd 用 private_include_dirs）；(b) 用到 `imgui` 的可执行程序在 Linux 上被 mcpp 2026.11.27.1 起的运行时闭包检查拒绝：`libX11.so.6` 等从 `compat.x11`
    （compat.glfw 链接、mcpp 部署在 `bin/`）链接，却从 `xim:libX11` 加载。根因：`compat.glx-runtime` 的 GL farm 自 2026.09.10
    起用 `xim:graphics` 补齐成员所需的 soname（含 `libX11.so.6`），而 mcpp 把包发布的运行时搜索目录渲染进 `$ldflags`，
    排在每单元的 `$ORIGIN` 之前，`DT_RPATH` 是 `glibc : gcc : <glx farm> : $ORIGIN : <subos>/lib`，加载器先在 farm 里找到
    xim 的那份。这正是 mcpp 的 link_line 为 SubOS farm 修过的问题，包 farm 留在了前面。与其他库无关，单开 imgui 也如此。
    逐个换 mcpp 版本验证：2026.11.22.1、11.26.1 在扫描阶段就拒绝条件导入（"import statement inside conditional preprocessor
    block"），11.27.1、12.6.1、12.9.1 都在闭包检查处失败；原先 PR 的 CI 锁定 2026.11.23.1，没有这个检查。用补丁后的 mcpp
    （包的运行时搜索目录改到 `$ORIGIN` 之后，mcpp#1073）验证：`DT_RPATH` 变为 `glibc : gcc : $ORIGIN : <glx farm> : <subos>/lib`，
    imgui 单独构建、模块测试（4 个）和模板运行通过。这也是 imgui 和 slint 在 PR1 的 Linux CI 上失败的原因。mcpp 2026.12.12.1 已发布（含 mcpp#1073，xim-pkgindex#2102），
    `.xlings.json` 升到它，`[package] mcpp` 下限改为 `>=2026.12.12.1`；mcpp-index#1017 已合入，`tests/all-features` 不再排除任何库
    （41 个 feature，GCC 与 Clang 本地通过，imgui 模块测试、slint 测试通过）。
    总模块要求 mcpp 2026.11.27.1 起，sheet 要求 2026.12.6.1 起，`mcpp.toml` 的 `[package] mcpp = ">=2026.12.6.1"`
    写明下限。使用建议：同时开多个 feature 时明确导入要用的模块，不要用总模块。

【待验证】：

1. 总入口锁定的版本与使用者直接依赖同一个独立包时，解析器如何合并。
2. 内置库对 `compat.<lib>` 写范围约束时，使用者能否自己锁一个补丁版本。可行的话，
   "升级被捆绑"的代价会小很多（安全更新不必等总版本）。
3. 集合以 git 依赖引用独立仓库（llamacpp）时能否发布到索引。
4. 迁入的 29 个库在 macOS、Windows 上的表现：原仓库在三个平台上测过，迁入后以集合的 CI 为准（PR1 的 CI）。

## 13. 待决问题

review 已确定：

1. 总入口的包名保持 `mcpplibs.mwrap`；键只在与 `mcpplibs.mwrap.<lib>` 同表时加引号（第 12 节第 4 条）。
2. 总版本：日历版本 `YYYY.M.D.N`，与 mcpp 的格式相同，现在是 `2026.12.12.1`；固定节奏、发版前冻结。
3. 集合只有两类：内置和 mcpplibs 下的独立仓库。简单的都内置统一维护，复杂的才独立（opencv-m、ffmpeg-m 是典型）。
   第三方和新建的封装加入集合，就把实现按规范带进 mwrap 仓库；这只是官方集合的规则，mwrap 规范仍允许第三方自己维护封装。
4. mcpplibs 下不复杂的封装仓库：实现迁入 mwrap，仓库保留但归档；老的不动，已发布的包保留可用。
5. 个人封装的 star 数只是参考。sqlite3 据此迁入。
6. slint、godot-cpp、llama.cpp 进入 feature（godot-cpp 已迁入为内置）。
7. 内置库的封装维护者填 `Sunrisepeak`。
8. README 库表格为 库 | feature | 简介 | mwrap（`import …;`，链到代码）| 上游。
9. `templates/` 放各库的模板工程。
10. CI 环境由 xlings 管理（Python 3.13 由 `.xlings.json` 锁定）。
11. 指导建议：鼓励开发者先自己建 `-m` 仓库（`<owner>.mwrap.<lib>`），按规范的布局与 README，独立维护，也可以提交到 mcpp-index。
12. 收录到集合：不复杂；上游 1000+ star 或等量的知名度，或自己的 `-m` 仓库 100+ star 且上游只有头文件；上游已支持模块的直接进 mcpp-index。
13. 【2026-12-20 起：组织的独立仓库接成只转发依赖的 feature，见 `2026-12-20-standalone-features.md`；个人仓库仍只列出】复杂的封装默认保持独立仓库，集合只在 README 表格和 sheet 里列出（名单），不内置、不接成 feature、不重导出，没有版本跨仓库；每个 `-m` 仓库
    提供标准的 `agent_skill_doc`（`mcpplibs` 下必须，其他推荐），用 `mcpp info <包> --agent-skill-doc` 查用法。slint、llamacpp 是此前接的，保留，不再新增。
    star 数只是参考，不做检查；名单也可以列个人的 `<owner>/<lib>-m`。20 个独立仓库目前都还没有 sheet，要各自补。
14. 新增封装要有 issue 和 PR；PR 作者至少人工审核一次并留言确认，保证人与 AI 协作时作者知道内容并已在本地自检（issue 与 PR 模板、skill 都写了）。
15. 开发者自己的仓库：规范只是指导，由 skill `mwrap-new-wrapper` 让 AI 创建；规范写明如何识别 mwrap 仓库（`<lib>-m`、topics `mcpp` `mwrap` `cpp-modules`、命名空间、布局、README、sheet、模板、CI、`mwrap-<version>` tag）；`mcpplibs` 下严格执行。

仍待确定：

1. 迁走的 28 个仓库何时归档：提议 PR1 合入后立即进行（需要组织管理权限）。
2. （已定）知名度用 star 数和等量的名气定：上游 1000+，或自己的 `-m` 仓库 100+ 且上游只有头文件；上游已支持模块的进 mcpp-index。
3. 规范两边同文时以哪边为先：改动先在哪个仓库提，另一边跟进。
4. 分类的划分（新增了"数据库"）。
5. 名单里独立仓库的版本会随其发版而落后于索引：当作锁定版本接受滞后，还是加一个定期同步的任务。
6. 内置库的上游许可证无条件部署（未启用的库也部署）是否可接受；是否向 mcpp 提按 feature 部署的需求。
7. 迁入库的 `surface.toml`（导出审计）补齐的顺序；原仓库的 examples/、conformance/ 是否迁入（例如做成模板或单独的检查）。
8. （已定，2026-12-20 改为：`mcpplibs` 下的独立仓库都接成 feature，只转发依赖，版本随集合锁定；个人仓库只列出）~~不再把独立仓库接成 feature，只列出；slint、llamacpp 保留。~~

## 14. 分期

| PR | 内容 | 状态 |
|---|---|---|
| PR1（本 PR） | 设计方案、README、清单与核心模块、目录结构、名单与 README 表格、工具、CI、规范镜像；新写内置 cjson、lz4、utf8proc；迁入 28 个官方封装与 sqlite3；接入独立仓库 slint、llama.cpp；导出审计、迁移与加库工具、各库模板、集合规则与贡献文档 | 已完成，待 review |
| PR1 合入后 | 归档迁走的 28 个仓库；（sqlite3 的原仓库是个人仓库，不归档） | |
| 下一步 | 迁入库的 `surface.toml`；其余独立仓库接为 feature；第 12 节剩余实测；发布检查（拒绝候选、锁定名单）与发布 workflow | |
| 之后 | 集合规则写成规范，两边补"官方封装可以是集合的内置库"；共享工具与可复用 workflow 供独立 `-m` 仓库使用；索引说明指向集合；第一个 mwrap 版本 | |
