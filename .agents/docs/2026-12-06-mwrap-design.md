# mwrap 仓库设计方案

> 日期：2026-12-06
> 状态：草案，待 review。仓库的基础结构（清单、核心模块、CI、工具、规范镜像、名单）已随 PR1 建立，
> 还没有任何内置库，包也没有发布。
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
- 不替代 mcpp-index。索引仍是开放的登记处，mwrap 是其上的认证层。
- 不改动已发布的包。现有 51 个封装的仓库、身份、版本和字节保持不变。
- 不把上游实体搬进新的 C++ 命名空间。上游 API 的拼写不变，这一条沿用现规范。

## 3. 定位：登记与认证

| 层 | 仓库 | 谁能进 | 含义 |
|---|---|---|---|
| 登记 | mcpp-index | 任何符合描述符规范的包，含 `<owner>.mwrap.<lib>` | 可被安装 |
| 认证 | mwrap | 通过收录规则的库 | 官方维护或官方评审后锁定 |

mwrap 仓库的三项职责：

1. **规范**：mwrap spec、README 规范、许可规范、收录规范。
2. **认证发行版**：包 `mcpplibs.mwrap` 及其每个版本的锁定名单。
3. **共享设施**：导出审计、模板测试、发布检查、可复用 CI、加库 SOP 与 skill。

mwrap 规范本身保持通用：任何人都可以按规范封装任何库并以 `<owner>.mwrap.<lib>` 登记到索引。
受收录规则约束的只是 mwrap 仓库的认证名单。

## 4. 三类来源

| 类别 | 代码位置 | 包身份 | 版本 | `mcpplibs.mwrap.<lib>` 模块的提供者 |
|---|---|---|---|---|
| 内置 | mwrap 仓库 `modules/<lib>/` | 无独立包，是 `mcpplibs.mwrap` 的一部分 | 随 mwrap 总版本 | mwrap 包自己的源码 |
| 官方独立 | `mcpplibs/<lib>-m` | `mcpplibs.mwrap.<lib>` | 跟随上游版本（现规范不变） | 独立包 |
| 认证第三方 | `<owner>/<lib>-m` | `<owner>.mwrap.<lib>` | 由作者决定，mwrap 锁定具体版本 | mwrap 包里的统一命名层（见 5.4） |

分界：

- **复杂的库用独立仓库**：vendor 大量上游源码、有代码生成或 `build.mcpp`、feature 矩阵大、
  CI 重，或需要让使用者自己选择上游版本。
- **不复杂的库内置**：纯 `.cppm` 加 `macros.hpp`，实现来自 `compat.<lib>`，不 vendor 上游源码，
  无 `build.mcpp`，上游接口稳定、发布慢、只有一条活跃的大版本线。
- 只有独立仓库的包版本对应上游版本。内置库的上游版本是 mwrap 内部的 pin，由维护者管理。

对使用者，三类来源的写法相同：依赖 `mcpplibs.mwrap` 的某个版本，开对应 feature，
`import mcpplibs.mwrap.<lib>;`。库属于哪一类只体现在名单里。

## 5. 总入口包 `mcpplibs.mwrap`

### 5.1 feature

每个库一个 feature，名字是库的短名，默认不启用任何库。三类来源在清单中的形态（示意，
版本号和语法以实测为准）：

```toml
[package]
namespace = "mcpplibs"
name      = "mwrap"
version   = "0.1.0"

[features]
default = []
cjson   = { sources = ["modules/cjson/src/*.cppm"] }     # 内置
sqlite3 = { sources = ["modules/sqlite3/src/*.cppm"] }   # 认证第三方：统一命名层
zstd    = []                                          # 官方独立：只有依赖

[feature-deps.cjson]
compat.cjson = "1.7.19"

[feature-deps.zstd]
mcpplibs.mwrap.zstd = "1.5.7.1"

[feature-deps.sqlite3]
sunrisepeak.mwrap.sqlite3 = { version = "3.45.3", reexport = true }
```

feature 只增不删。库的来源类别变化时（见 6.5）feature 名和模块名都不变。

### 5.2 版本

- mwrap 有自己的总版本号，与任何上游版本无关。使用者选择的是 mwrap 版本，不直接选择上游版本。
- 【提议】用日历版本 `YYYY.M.N`，表达"一组一起测过的快照"，避免被读成某个上游的版本。
- 上游版本不由使用者选择，但必须公开：每个 mwrap 版本都附带锁定名单（5.3）。
  使用者仍需要知道拿到的是哪个上游版本，因为它决定 API。
- 需要自己控制上游版本的使用者直接依赖独立包 `mcpplibs.mwrap.<lib>`，不经总入口。

### 5.3 锁定名单

每个 mwrap 版本对应一份名单，列出该版本里每个库锁定的模块版本和上游版本：

| 库 | 类别 | 来源 | 模块版本 | 上游版本 | 封装维护者 |
|---|---|---|---|---|---|
| cjson | 内置 | `modules/cjson` | 随 mwrap | 1.7.19 | @… |
| zstd | 官方独立 | `mcpplibs.mwrap.zstd` | 1.5.7.1 | 1.5.7 | @… |
| sqlite3 | 认证第三方 | `sunrisepeak.mwrap.sqlite3` | 3.45.3 | 3.45.3 | @sunrisepeak |

（表中内容为示意。）

名单在仓库根的 `catalog.toml`。PR1 里它已经是 README 表格的来源（`tools/gen_readme.py`），
并由 `tools/check_repo.py` 与目录、feature、上游记录互相核对。
【提议】进一步让它成为唯一事实源：包元数据 `[package.metadata.mwrap]`、CODEOWNERS 和根 `mcpp.toml`
的 feature 段也由它生成，某个 tag 处的 `catalog.toml` 就是该版本的锁定名单。

### 5.4 统一命名层

三类来源对使用者呈现同一套名字：

| 项 | 统一形式 |
|---|---|
| 模块 | `mcpplibs.mwrap.<lib>`，子模块 `mcpplibs.mwrap.<lib>.<part>` |
| 封装附加物的命名空间（宏映射、版本常量） | `mcpplibs::mwrap::<lib>` |
| 宏头文件 | `<mwrap/<lib>/macros.hpp>` |
| 上游实体 | 上游原拼写、原命名空间，不变 |

认证第三方不做整包转发（不写 `export import <owner>.mwrap.<lib>;`）。mwrap 自己的模块在内部
`import` 第三方模块，再按统一规则导出：

```cpp
export module mcpplibs.mwrap.sqlite3;
import sunrisepeak.mwrap.sqlite3;            // 不导出
export using ::sqlite3_open;                 // 上游实体：逐名导出，拼写不变
export namespace mcpplibs::mwrap::sqlite3::macros {
    using namespace ::sunrisepeak::mwrap::sqlite3::macros;
}
```

这样导出面由 mwrap 决定而不是由第三方模块决定，第三方的 `<owner>::…` 名字不出现在使用者视野里。
【提议】导出名单不手写：由工具从公共头文件生成紧凑的名单提交到仓库，模块单元由名单渲染
（沿用 openssl-m 的 `surface.tsv` 做法）。每次升级 pin 时，名单的差异就是评审对象。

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
| 非新库 | 不接受新创建的库。【提议】写成滚动条件：收录时距首个公开稳定版本不少于 3 年，按项目谱系计算（SDL3、quickjs-ng 这类按整个项目的历史算），不写死年份 |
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

### 6.3 认证第三方的附加条件

- 封装仓库 star 大于 100。star 是必要条件，不是充分条件。
- 已以 `<owner>.mwrap.<lib>` 登记在 mcpp-index，有不可变的 tag 发布。
- 通过 mwrap 的门禁：导出审计、模板测试、三平台 CI、双语 README、可运行模板。
- 【提议】不带 `build.mcpp`，或经单独评审（它在使用者构建时执行代码）。
- 【提议】收录时把锁定版本的归档镜像到组织可控的位置（现有 CN 镜像在 gitcode `mcpp-res`），
  作者删除仓库不影响已发布的 mwrap 版本。
- 【提议】每次升级 pin 都重新评审。锁定只保证旧字节不变，新版本是新代码。

### 6.4 状态

【提议】三级状态：

| 状态 | 位置 | 含义 |
|---|---|---|
| 已登记 | mcpp-index | 任何人可登记 |
| 候选 | mwrap 仓库，未进名单 | 在 mwrap 的 CI 里跑门禁，尚未满足全部收录条件 |
| 已认证 | 某个 mwrap 版本的锁定名单 | 随该版本发布 |

### 6.5 毕业、接管与退出

- **毕业**（内置 → 官方独立，单向）：内置库变复杂后迁到 `mcpplibs/<lib>-m`。总入口里同名 feature
  从"自带源码"改为"依赖独立包"，模块名不变。
- **接管**（认证第三方 → 官方独立）：组织自己发布 `mcpplibs.mwrap.<lib>` 后，feature 从统一命名层
  切到依赖官方包，机制同上。一个库名只分配一次。
- 【提议】**退出**：上游自己提供官方模块后，mwrap 里的条目先改为转发，再标记弃用。
  mwrap 的范围随生态模块化自然收缩，这是设计目标。

## 7. 仓库布局

PR1 建立的结构：

```text
mwrap/
  README.md  README.zh.md      简介、用法、库表格（表格由 catalog.toml 生成）
  LICENSE  NOTICE              封装为 Apache-2.0，上游保留各自许可
  mcpp.toml                    包 mcpplibs.mwrap：核心模块，加每个库一个 feature
  .xlings.json                 锁定的 mcpp 版本
  catalog.toml                 名单：分类，以及每个库的类别、版本、上游版本、来源
  src/mwrap.cppm               核心模块 mcpplibs.mwrap：集合自身的版本信息
  tests/                       核心模块的测试
  modules/<lib>/               内置封装与认证第三方的统一命名层，一库一目录
  upstreams/<lib>/             内置库的上游记录：版本、来源、哈希、许可证，及原样保留的上游文档
  spec/                        规范，与 mcpp-index 的 docs/mwrap*.md 逐字节相同
  tools/                       选库、按库测试、一致性检查、README 生成、规范比对
  docs/                        贡献指南、维护者指南（占位）
  .github/workflows/ci.yml     CI
  .github/actions/setup-mcpp/  安装 xlings、mcpp 和工具链的共用步骤
  .agents/docs/                设计与计划记录
  .agents/skills/              加库 SOP 的 skill（占位）
```

`modules/<lib>/` 内部（详见 `modules/README.md`）：

```text
modules/<lib>/
  src/<lib>.cppm                    根模块 mcpplibs.mwrap.<lib>
  src/macros.cppm                   可映射为常量和函数的宏
  include/mwrap/<lib>/macros.hpp    必须保持为宏的
  tests/mcpp.toml                   该库的测试工程
  tests/tests/*.cpp
  templates/<name>/                 可运行模板
  README.md
```

`upstreams/<lib>/`（详见 `upstreams/README.md`）：

```text
upstreams/<lib>/
  upstream.toml      name、version、license、source、sha256 或 commit、provider，
                     以及每份保留文档的 path、source、sha256
  LICENSE            上游许可证，字节不变
  README             上游 README，字节不变
```

上游信息集中在 `upstreams/` 而不是分散在各库目录里，许可证审计和版本盘点只看一个目录。
记录的字段与独立 `-m` 仓库的 `upstream/documents.json` 对应，多出版本和 SPDX 许可证两项。
认证第三方和官方独立的库不在这里记录，它们的上游信息在各自仓库。

核心模块 `mcpplibs.mwrap` 只导出集合自身的版本（`version_major`、`version_minor`、`version_patch`、
`version_string`），不导出任何库。库一律通过 `mcpplibs.mwrap.<lib>` 导入。
【提议】有了内置库之后，核心模块再提供"本次构建启用了哪些库、各自的上游版本"的查询。

## 8. CI

目标：改动只触发对应库的测试，保留手动触发的全量测试。

| 改动 | 触发 |
|---|---|
| `modules/<lib>/**`、`upstreams/<lib>/**` | 该库 |
| `mcpp.toml` 中某个库自己的 feature、`feature-deps` | 该库 |
| `mcpp.toml` 的其它部分 | 全部 |
| `src/`、`.xlings.json`、`.github/`、选库和按库测试的脚本 | 全部 |
| `tests/` | 核心包 |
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
| records and selection | `check_repo.py`、README 表格与名单一致、工具自身的单元测试、选库 | Linux |
| core | 构建不带任何库的包，跑核心模块测试 | Linux GCC、Linux LLVM、macOS LLVM、Windows LLVM |
| `<lib>` | `tools/test_module.py <lib>`：该库的测试工程 | 同上四个 |
| specification mirror | `spec/` 与 mcpp-index 的 `docs/` 逐字节比对 | Linux |
| CI | 汇总；分支保护只需要要求这一个检查 | Linux |

一个库的测试是它自己的 mcpp 工程 `modules/<lib>/tests`，经 path 依赖本包并开启该库的 feature，
与使用者的写法一致。CI 调用的都是仓库里的脚本，本地可以用同样的命令复现：
`python3 tools/test_module.py <lib>`。

尚未做的：缓存；库多了之后全量运行的分片；每周定时的全量运行；发布 workflow；
供独立 `-m` 仓库引用的可复用 workflow。

## 9. 角色与标识

| 角色 | 职责 | 标识位置 |
|---|---|---|
| 仓库维护者 | 规范、工具、CI、收录裁定、发布 | `docs/` 的维护者名单 |
| 封装维护者 | 某个库的封装，跟进上游版本 | `catalog.toml` 的字段，生成 CODEOWNERS 和名单表格 |
| 上游 | 库本身 | 名单里的名称、版本和许可证；只是标识，不代表上游背书 |

`catalog.toml` 目前每条记录的字段：`name`、`title`、`category`、`kind`、`package`、`version`、
`upstream`、`repo`、`featured`。【提议】后续补充：语言、封装维护者、平台、状态。
PR1 的名单收录了索引中现有的 48 个官方封装（读自 mcpp-index `pkgs/mwrap/`，提交 c439c78b），
分 11 类。README 里先放一张不折叠的常用库小表，其余按分类折叠，折叠标题写分类和数量。

## 10. 加库 SOP

【提议】写成 skill，并由 `tools/new_lib` 生成骨架。内置库的流程：

1. 对照收录规则确认上游合格，确认 `compat.<lib>` 已存在。
2. 建 `modules/<lib>/` 和 `upstreams/<lib>/`，记录上游版本、哈希和许可证。
3. 写根模块和宏映射，跑导出审计。
4. 写测试工程和默认模板。
5. 在 `mcpp.toml` 加 feature 和 `feature-deps`，在 `catalog.toml` 加记录，重新生成 README 表格。
6. 提 PR。CI 只跑这个库，四个平台通过后合并，随下一个 mwrap 版本发布。

官方独立和认证第三方只做第 1、5、6 步，第三方另加统一命名层和导出名单。

## 11. 与 mcpp-index 的关系

- 规范在两个仓库里是同一份文本：`spec/mwrap*.md`、`spec/zh/mwrap*.md` 与 mcpp-index 的
  `docs/mwrap*.md`、`docs/zh/mwrap*.md` 逐字节相同。索引在评审描述符的地方需要这些规则，
  本仓库是编写封装的地方。修改时两边一起改，`tools/check_spec_sync.py` 负责比对。
- 集合自身的规则（三类来源、总版本与锁定名单、收录规则）还没有写成规范。写成之后是单独的文档，
  不并入 `mwrap.md`，这样 `mwrap.md` 可以继续与索引保持一致。
- "官方关键字专属于组织托管的封装"这一条需要改写为：官方名 = 组织托管，
  或经评审并锁定版本后由 mwrap 统一命名层提供。这是两边一起改的规范改动，不在 PR1 里。
- `tests/check_mwrap_repo_identity.lua` 目前强制官方包的 repo 和下载地址在
  `github.com/mcpplibs/<...>-m` 下。总入口包的身份是 namespace `mcpplibs`、name `mwrap`，
  登记到索引时描述符放在哪个目录、是否落入该检查，需要届时确定。
- 独立 `-m` 仓库逐步改为引用 mwrap 仓库的可复用 workflow 和共享工具，不要求一次完成。

## 12. 引擎行为：已实测与待验证

已实测（Linux x86_64，mcpp 2026.11.20.1，GCC 16.1.0 / 16.2.0 与 LLVM 23.1.3）：

1. 包 `mcpplibs.mwrap`（namespace `mcpplibs`，name `mwrap`）可以构建；它用 feature 挂
   `modules/<lib>/src/*.cppm`，导出模块 `mcpplibs.mwrap.<lib>`，`--strict` 下无告警。
2. 嵌套的测试工程经 path 依赖本包并开启 feature，可以同时 `import mcpplibs.mwrap;` 和
   `import mcpplibs.mwrap.<lib>;`。
3. 该包可以与索引里的 `mcpplibs.mwrap.libc` 17.0.0.1 同处一个依赖图，三个模块一起导入通过。
4. **清单书写**：同一个 `[dependencies]` 表里不能同时写不带引号的
   `mcpplibs.mwrap = { … }` 和 `mcpplibs.mwrap.libc = "…"`，TOML 的内联表不能再被扩展。
   mcpp 的文档（docs/05-dependencies.md）已经规定了这种情况：一个包和它 namespace 下的包同表时，
   其中一个用带引号的键，这种带引号的写法不在弃用范围内。实测 `"mcpplibs.mwrap" = { … }`
   与 `mcpplibs.mwrap.libc` 共存，`--strict` 下无告警（2026.11.20.1 与 2026.11.27.1）。
   所以本仓库凡是依赖总入口的地方都写带引号的键，并加一行注释说明原因。
   两个都不加引号时 mcpp 的诊断不清楚（一种顺序报"unrecognized key"，另一种顺序没有清单层面的提示，
   依赖被静默丢弃），已提 [mcpp#1043](https://github.com/mcpp-community/mcpp/issues/1043)。
5. 已知限制：feature 不能带 `target_cfg`，所以内置库的源码不能有按平台区分的部分。
   薄封装的平台差异都在 `compat.<lib>` 里，符合这个限制。

以上实测用的是临时的探针库，没有提交。CI 锁定的 mcpp 是 2026.11.23.1（与 mcpp-index 的 CI 一致），
本地是 2026.11.20.1，锁定版本上的结果以 PR 的 CI 为准。

【待验证】：

1. `runtime.deploy` 能否按 feature 生效。不能的话，未启用的库的上游许可证也会被部署。
2. 总入口锁定的版本与使用者直接依赖同一个独立包时，解析器如何合并。
3. 内置库对 `compat.<lib>` 写范围约束时，使用者能否自己锁一个补丁版本。可行的话，
   "升级被捆绑"的代价会小很多（安全更新不必等总版本）。
4. 统一命名层的两跳导出（第三方模块 → mwrap 模块 → 使用者）在 GCC 和 Clang 上的行为：
   类型定义的可达性、ADL 运算符的导出、`using namespace` 形式是否足够。
5. 只有依赖、没有源码的 feature 的写法，以及 feature 依赖上 `reexport = true` 的行为。
6. Windows 和 macOS 上的以上各项。

## 13. 待决问题

需要 review 时确定：

1. ~~总入口的包名~~ 已定：保持 `mcpplibs.mwrap`，依赖它时写带引号的键（第 12 节第 4 条）。
2. 总版本的格式和发布节奏。PR1 的清单暂用 `0.1.0`：以后改成日历版本 `YYYY.M.N` 是单调递增的，
   反过来则不行，所以这个起点对两种选择都安全。
3. 上游"非新库"的年限（提议滚动 3 年，按项目谱系）。
4. 现有官方封装里更像框架或应用层的几个（slint、godot-cpp、llama.cpp）是否进入总入口的 feature。
   提议不进。PR1 的名单和 README 表格里列了它们，因为它们是现有的官方封装；名单与总入口的 feature
   是否同一个范围，由这个问题决定。
5. 第三方试点：以 sunrisepeak 名下新建一个 mwrap 生态里还没有的常用基础库封装，走完整个第三方通道。
   候选是 sqlite3 或 lz4（索引里 `compat.sqlite3`、`compat.lz4` 已有，尚无 mwrap 封装）。
6. 试点仓库是新建的，达不到 100 star。提议试点只走到"候选"状态，不进正式名单，
   达标后再转正；另一种做法是在规范里明写启动期例外。
7. 规范两边同文时以哪边为先：改动先在哪个仓库提，另一边跟进。
8. 分类的划分和 README 里不折叠的 6 个常用库（zlib、Zstandard、OpenSSL、libpng、Lua、Boost）的选择。
9. 名单里的版本会随各封装发版而落后于索引。是把它当作"锁定版本"接受滞后，还是加一个定期同步的任务。

## 14. 分期

| PR | 内容 |
|---|---|
| PR1（本 PR） | 设计方案、README、清单与核心模块、`modules/` 与 `upstreams/` 的结构、名单与 README 表格、工具、CI、规范镜像 |
| PR2 | 第一个内置库，走通 `modules/`、`upstreams/`、feature、按库 CI 的全流程 |
| PR3 | 第 12 节剩余的引擎实测，结果写回本文 |
| PR4 | 集合规则写成规范；两边一起改写"官方关键字"一条 |
| PR5 | 导出审计、模板测试等共享工具，可复用 workflow，发布 workflow |
| PR6 | 加库 skill 与 `new_lib` |
| 之后 | 总入口接入官方独立库；第三方试点；第一个 mwrap 版本 |
