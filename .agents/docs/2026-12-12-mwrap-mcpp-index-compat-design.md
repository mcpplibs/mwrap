# mwrap 与 mcpp-index 的 compat 联动设计方案

> 日期：2026-12-12
> 状态：草案，待 review。mwrap 一侧（第 8 节第 2 项）已在同一个 PR 里实现；mcpp-index 一侧（第 8 节第 1 项）尚未提交，
> 在它合并之前不运行 `sync`（工具会拒绝）。
> 标注约定：未标注的条目是已确定的方向；标【提议】的是起草时补充、需要确认的；标【待验证】的是依赖引擎或
> 索引行为、尚未实测的。第 3 节的实测记录用 mcpp 2026.12.9.1，仓库锁定的 2026.12.12.1 未逐项复测。

## 1. 背景与问题

内置库（`kind = "builtin"`）的实现来自 `compat.<lib>`：mcpp-index 里的一个传统实现包，mwrap 的
`[feature-deps.<lib>]` 依赖它，封装只是模块单元和宏映射。今天新增内置库的前提是 `compat.<lib>` 已在 mcpp-index
发布，由此产生三个问题：

1. **跨仓库等待**：库的作者要先在 mcpp-index 合并描述符，再回到 mwrap 提交封装，两边各自评审、各自 CI。
2. **没有 `compat.<lib>` 就是死路**：库的准入判断在这里停止，计划中的大量新增（千库计划）被 mcpp-index 现有
   `compat.*` 的数量封顶（2026-12-12 为 213 个，其中不少是 boost 分部件、CUDA、系统库，并不适合封装）。
3. **mwrap 实际依赖的只有一小部分**：集合依赖 36 个 compat 包（占 17%），其余约 177 个与 mwrap 无关；两类描述符
   混在 `pkgs/<首字母>/` 下，看不出谁在维护什么。

## 2. 目标与非目标

目标：

- 新增内置库时，封装与它缺少的 `compat.<lib>` 描述符在**同一个 mwrap PR** 里提交、测试、评审。
- 使用者看到的依赖始终是**公开的 `compat.<lib>`**，发布 mwrap 不要求使用者做任何配置。
- 描述符的归属清楚：mwrap 需要的那部分以 mwrap 为准，mcpp-index 里是它的镜像；问题和 PR 提到 mwrap。
- mwrap 的测试测的是**仓库里的**描述符，且测试过的提交就是发布的提交。
- 提交 mwrap 新版本到 mcpp-index 时，compat 一次目录复制随之同步。

非目标：

- 不改变包身份模型，不引入新的命名空间，不要求使用者添加索引。
- 不自动化向 mcpp-index 开 PR：由工具生成内容、skill 说明步骤、人来提交。
- 不改变 mcpp 引擎；需要引擎支持的部分提出请求（第 9 节），不阻塞本方案。
- 不收复杂 compat 包（vendored 源码、`build.mcpp`、补丁、再生成流水线）：对应的库仍是独立仓库。
- 不在本文规定千库计划的候选清单与认领方式。

> 规则修订见 `2026-12-17-a-tier-migration-and-cn-mirror.md` 第 1 节：允许上游归档 + `sources` globs +
> `generated_files` 的内置描述符（可含小适配源），禁止总包 `build.mcpp`、再生成流水线与 patch 型 `install()`；
> 上游补丁走 mcpp 依赖边 `patches`/`patch_root`，补丁文件放在模块库侧 `modules/<lib>/patches/`。

## 3. 现状与实测

### 3.1 引擎行为（mcpp 2026.12.9.1）

| # | 做法 | 结果 |
|---|---|---|
| E1 | 项目 `[indices] compat = { path = "<只含一个描述符的目录>" }`，同时依赖 `compat.cjson` 与 `compat.zlib` | `compat.zlib` 解析失败：路径索引**遮住整个命名空间** |
| E2 | `mcpp index add <名> <目录>`（home 级），目录里是**新的身份** | 与已发布的 `compat.*` 同时解析成功：叠加 |
| E3 | 同 E2，目录是「git 仓库的子目录」或「普通目录（无 git）」 | 两者都被接受 |
| E4 | 包 `a` 声明 `[indices]` 并依赖该索引的包；项目 `b` 以 `path` 依赖 `a` | 在 `a` 里成功，在 `b` 里 `no package found`：**依赖声明的 `[indices]` 不被读取**（mcpp 清单语义 §9.10「作用域 C」） |
| E5 | 描述符放在 `pkgs/compat/` 而不是 `pkgs/c/` | 被正常识别 |
| E6 | `mcpp xpkg parse <描述符>` | 按解析器的方式校验描述符，可在本地验证 |
| E7 | home 级添加的索引里有**同一身份同一版本**（以 `compat.zlib@1.3.2` 测）：字节相同，或只改 `description` | 解析成功 |
| E8 | 同 E7，但**只改构建配方**（`mcpp = { ... }`，故意写坏 `include_dirs`） | 构建成功：**静默使用默认索引的配方**，仓库里的改动没有被测到 |
| E9 | 同 E7，但 `sha256` 不同 | `xlings: package 'compat:zlib@1.3.2' is ambiguous, candidates: ...` |
| E10 | home 级添加的索引里有已发布身份的**新版本**（`1.3.9`） | 从添加的索引解析成功 |
| E11 | 项目 `[indices] compat = { path = "<绝对路径>" }`，新版本只在该目录里，经由一个 `path` 依赖的 `[feature-deps]` 请求 | 解析成功；同一个故意写坏的配方使构建**失败**，即项目里的描述符被完整使用 |

> 注：`mcpp info` 只读默认索引，不能用来判断解析结果；E7–E9 用解析器和构建测得。

结论：

- home 级 `mcpp index add` 只适合**新身份**和**新版本**（E2、E10）；对已发布的同身份同版本，配方的差异被静默忽略（E8）、
  下载信息的差异报歧义（E9）。**它测不到对已有描述符的修改。**
- 项目级 `[indices]` 重定向会完整使用仓库里的描述符（E11），但遮挡整个命名空间（E1），所以仓库里的目录必须
  包含图里需要的**全部** compat 包（第 6.1 节的闭合不变式）。
- 包不能把索引带给使用者（E4），所以发布出去的依赖必须能在**已发布**的索引里解析。

### 3.2 mcpp-index

- 描述符按声明的身份 `(namespace, name)` 被找到，文件名只是提示；已有按命名空间分的目录 `pkgs/mwrap/`（52 个）、
  `pkgs/mcpp/`，客户端本来就扫描全部一级子目录。`index.toml` 的 `min_mcpp` 为 `2026.9.18.3`。
- 213 个 compat 描述符：212 个在 `pkgs/c/`，1 个在 `pkgs/e/`；其中 110 个带 `extensions.autoupdate`（机器人每天开版本
  PR），198 个有 CN 镜像表，约 2.1MB；最大的两个（ffmpeg、gmp）由 `tools/` 下的再生成流水线生成。约 288 个测试成员里
  231 个引用 compat，多数用 `[indices] compat = { path = "<仓库根>" }` 指向检出的整个仓库。
- 脚本和 lint 基本使用 `pkgs/*/*.lua` 一层通配；写死 `pkgs/c/compat.*` 路径的只有少数几处：`validate.yml` 里读取
  `compat.ffmpeg` 的步骤和注释、`tools/compat-ffmpeg/gen_config.sh` 的默认输出、`tests/test_select_members.py` 的夹具，
  以及 `docs/` 中的描述符布局说明。
- 每个包配一个「消费者测试」的约定存在，但不是机械强制的（`select_members.py` 对没有成员触达的描述符只发提示）。
- `pkgs/mwrap/mwrap.lua` 带 `extensions.autoupdate`：标签出现后机器人开 PR 增加新版本。描述符以 CC0 发布。

### 3.3 mwrap

- 集合依赖 36 个 compat 包：abseil、accesskit、box2d、cjson、concurrentqueue、dr_libs、freetype、fribidi、glfw、
  godot-cpp、harfbuzz、imgui、libarchive、libpng、libvpx、libwebm、libwebp、lua、lz4、mbedtls、mimalloc、miniaudio、ogg、
  opengl、opus、opusfile、pocketpy、quickjs-ng、sheenbidi、sqlite3、utf8proc、wuffs、xxhash、xz、zlib、zstd。
- `tools/select_modules.py` 把 `modules/<lib>/` 等映射到该库；`tools/test_module.py` 依次运行 `modules/<lib>/tests` 与
  嵌套工程 `modules/<lib>/tests/<名>/mcpp.toml`；`tools/test_template.py` 把模板渲染到临时目录并改写清单后构建。
- 规范 `spec/mwrap*.md` 与 mcpp-index 的 `docs/mwrap*.md` 逐字节相同；集合自身的规则不在规范里，写在本目录和 `docs/`。

## 4. 方案总览

```text
 mwrap 仓库                                            mcpp-index 仓库
 ──────────                                            ──────────────
 mcpp/index/pkgs/compat/<名>.lua  ← 以此为准            pkgs/compat/<名>.lua        mcpp-index 自己维护（约 177 个）
   │                                                    pkgs/mwrap-compat/<名>.lua   mwrap 的镜像（先 36 个及依赖闭包）
   │ 测试：每个测试工程                                   tools/mwrap-compat/SYNC.toml    来源版本与目录哈希
   │   [indices] compat = { path = ".../mcpp/index" }     pkgs/mwrap/mwrap.lua              mwrap 版本（无自动更新）
   │
   └── 提交 mwrap 新版本到 mcpp-index 的那个 PR：mwrap.lua 新版本 + 目录复制 + SYNC.toml
```

要点：**身份只有一个 `compat.<lib>`**；**按所有权分目录，不分命名空间**；**测试走项目级重定向，不改写任何东西**；
**同步是随 mwrap 版本的一次目录复制**。

## 5. 已确定的决定

1. 依赖使用公开命名空间 `compat`，名字是 `compat.<lib>`；不加内部前缀，不拆出 `mwrap.compat` 之类的命名空间。
2. mwrap 需要的 compat 描述符以 mwrap 为准，存放在 `mcpp/index/`（布局照搬 mcpp-index）；`mcpp/` 同时是以后放构建
   插件等 mcpp 相关内容的目录。**这些描述符一律不带 `extensions.autoupdate`**（`tools/compat_index.py check` 检查，同步进
   mcpp-index 后那边的 lint 也检查）：版本随集合的锁定版本移动。
3. mcpp-index 里 compat 按所有权分两个扁平目录：`pkgs/compat/` 与 `pkgs/mwrap-compat/`；命名空间都是 `compat`，
   文件名 `<名>.lua`。初始的 mwrap 部分是第 3.3 节的 36 个加它们的依赖闭包；其余留在 `pkgs/compat/`。
4. mwrap 的所有测试工程都用项目级 `[indices] compat = { path = ... }` 指向 `mcpp/index`；模板测试由工具注入，
   面向使用者的模板不带。
5. compat 包的头文件测试放在 mwrap，是库的嵌套测试工程（第 6.3 节）；mcpp-index 对这类包不要求再写消费者测试。
6. 同步不自动化：每次把 mwrap 新版本提交到 mcpp-index 时，由工具生成 PR 内容、skill 说明步骤、人来提交；
   同一个 PR 同时更新 `pkgs/mwrap/mwrap.lua` 与 `pkgs/mwrap-compat/`，并去掉 `mwrap.lua` 的 `extensions.autoupdate`。
7. mcpp-index 里的镜像目录受保护：lint 发现被手改就失败；compat 问题和 PR 到 mwrap 仓库。紧急修复也走 mwrap，再随下一次同步进入
   mcpp-index；仓库管理员在特殊情况下可以直接向 mcpp-index 提 PR 修改镜像（同时更新 `tools/mwrap-compat/SYNC.toml` 的哈希并写 `hotfix = "<原因>"`），
   此后 mwrap 一侧的 `check --index` 一直失败，直到同样的改动也进入 `mcpp/index`，下一次同步要显式带 `--acknowledge-hotfix`。
   mcpp-index 的 lint 对这种 PR 以 `tools/mwrap-compat/SYNC.toml` 的 `hotfix` 为准放行。
8. 描述符模式不复制进 mwrap 的文档：链接到 mcpp 与 mcpp-index 的权威文档，并用 `mcpp xpkg parse` 校验。
9. 引擎侧的需求提为 mcpp 的 issue（第 9 节），不阻塞本方案。

被比较并放弃的做法：

| 做法 | 放弃的原因 |
|---|---|
| 暂存后晋升，所有权归 mcpp-index | 有状态机和逐库的跨仓库 PR；新增库仍要等另一个仓库合并 |
| mwrap 内部用带前缀的命名空间，提交 mcpp-index 时去掉前缀 | 使用者拿到的是标签的压缩包，其中 `mcpp.toml` 的依赖键也要改写，发布的提交与测试过的提交不同；改写点多（清单、锁文件、模板、文档）且错误只在使用者构建时出现 |
| 命名空间拆分（`mwrap.compat` 与 `compat`） | 同一个库有两个身份，别的依赖拉 `compat.zlib`、mwrap 拉另一个，同一程序会链接两份实现；规范（`spec/mwrap.md`）要求在进入依赖图之前避免重复实现 |
| home 级 `mcpp index add` 测试仓库内描述符 | 对已发布的同身份同版本不可靠（E8、E9）|
| 包自带索引 | 引擎不支持（E4）|

## 6. 设计

### 6.1 归属与不变式

- **I1 闭合**：mwrap 的任何工程（库的测试、嵌套工程、模板、`tests/all-features`）在重定向后解析出的每个 compat 包，
  包括 compat 描述符之间的传递依赖，都在 `mcpp/index` 里。重定向遮挡整个命名空间（E1），所以这是必要条件。
  `tools/compat_index.py check`（在 `tools/check_repo.py` 里运行）检查它；依赖关系取自描述符 `deps` 表里的 `compat.<名>`，
  测试工程、模板和根清单里的名字另外收集。
- **I2 唯一归属**：一个 compat 包要么在 `pkgs/compat/`，要么在 `pkgs/mwrap-compat/`，不同时在两处。
- **I3 只新增**：同步只新增和更新镜像里的文件；描述符里已有的版本不删除；删除一个描述符需显式标志并单独评审。
- 依赖一个**尚未归 mwrap 的**compat 包（包括它的新版本）：先把该包转给 mwrap（在 mcpp-index 里把文件从
  `pkgs/compat/` 移到 `pkgs/mwrap-compat/`，同时去掉它的 `extensions.autoupdate`），再在 mwrap 的 `mcpp/index` 里
  取同一份开始修改。这样 mwrap 不会依赖一个自己看不见的版本。

### 6.2 mwrap 一侧的 `mcpp/index/`

```text
mcpp/
  index/
    index.toml                      # 版本契约，同 mcpp-index：[index] min_mcpp
    owned.toml                      # 从 mcpp-index 原样接管的描述符名单：它们的头文件测试可选
    README.md                       # 说明：这里是 compat 描述符的源头；问题和 PR 提到本仓库；规则见本文
    pkgs/compat/<名>.lua            # 与同步后在 mcpp-index 的 pkgs/mwrap-compat/<名>.lua 逐字节相同
  plugins/                          # 【提议】以后放构建插件，本方案不涉及
```

- 描述符以 `-- SPDX-License-Identifier: CC0-1.0` 开头（与 mcpp-index 的许可一致），随后一行说明它在 mwrap 维护；
  接管时 `compat_index.py adopt` 去掉 `extensions.autoupdate` 并加上这两行。
- `mcpp/` 与 mcpp 的机器状态目录 `.mcpp/` 只差一个点，README 里注明两者不同；目录内不使用 `xpkgs/` 命名
  （在 mcpp 的术语里它是已安装载荷的目录）。
- 描述符写法遵循 mcpp-index 的模式；规范来源见第 6.8 节的链接，本仓库不复制。
- 同步进 mcpp-index 的描述符里不保留 `extensions.autoupdate`：更新由 mwrap 一侧的「移动锁定版本」流程负责。

### 6.3 compat 包的头文件测试

测试证明「描述符本身能构建、链接，头文件可用」，与模块封装的测试（证明 `import` 的契约）是两件事。

- **位置**：`modules/<库>/tests/compat/`，一个嵌套测试工程：`mcpp.toml` **只依赖** `compat.<库>`（不依赖
  `mcpplibs.mwrap`），`tests/*.cpp` 用 `#include` 直接调用上游函数，并按 mtest 的写法（`UTest`、`expect`，无 `main`）断言。
  整个仓库的测试统一使用 mtest（`mcpplibs.mtest`，一个版本，`tools/mwrap_repo.py`），不使用 GoogleTest，`check_repo.py` 检查。
- **为什么放这里**：`tools/test_module.py` 已经按 `tests/*/mcpp.toml` 运行嵌套工程；`select_modules.py` 已把
  `modules/<库>/` 映射到该库的 CI；测试不随目录移动而消失。比较过的另外两处：`mcpp/index/tests/`（要新增选择规则与
  job）、顶层 `tests/compat/`（顶层 `tests/` 在 `select_modules.py` 里只触发核心，不触发该库的 CI）。
- **何时要求**：新增的 compat 描述符必须有；已有的 36 个可选，逐步补。`tools/check_repo.py` 检查前一种情形。
- **mcpp-index 一侧**：镜像里的包由 mwrap 承担测试，不要求 `tests/examples` 成员；mcpp-index 的 `pkgs/mwrap-compat/README.md`
  与贡献文档写明这一点。

### 6.4 CI 与本地运行

- 每个测试工程的 `mcpp.toml` 带 `[indices] compat = { path = "<相对路径>" }`，路径锚定在该清单所在目录
  （库的测试工程 `../../../mcpp/index`，嵌套工程 `../../../../../mcpp/index`，`tests/all-features` `../../mcpp/index`）。
  `tools/new_lib.py` 生成它，`tools/check_repo.py` 检查它存在且指向 `mcpp/index`。
- `tools/test_template.py` 渲染模板后改写清单时追加 `[indices] compat = { path = "<mcpp/index 的绝对路径>" }`
  （路径用 `as_posix()` 写成 TOML 字符串；绝对路径已验证有效，E11）。`templates/` 里的文件不带这一项。
- 不需要 `mcpp index add`，不改开发者的 home，CI 里不需要新增注册步骤。
- 选择：`select_modules.py` 把 `mcpp/index/pkgs/compat/<名>.lua` 映射到解析闭包含该包的库（依赖关系同 I1 的计算）；
  映射不到的、以及 `mcpp/index/index.toml` 与注入工具的改动，选择全部。
- 导出审计不变：它读上游归档头文件，与描述符来源无关。

### 6.5 提交 mwrap 新版本到 mcpp-index

1. mwrap 打标签、发布。
2. 同步工具（`tools/compat_index.py sync --index <mcpp-index 检出> --version <v> --sha256 <标签 v<v> 的归档>`）在 mcpp-index 的检出里：
   - 把 `mcpp/index/pkgs/compat/` 复制到 `pkgs/mwrap-compat/`：新增和修改的文件写入；某个名字已在 `pkgs/compat/`
     时拒绝（I2，需先按第 6.1 节转给 mwrap）；拒绝删除（I3）；
   - 更新 `tools/mwrap-compat/SYNC.toml`：来源仓库、mwrap 版本、目录哈希；
   - 更新 `pkgs/mwrap/mwrap.lua`：新版本、下载地址、sha256；删除 `extensions.autoupdate`；
   - 对复制的文件运行 `mcpp xpkg parse` 与 mcpp-index 的 lint（有检出时）。
3. 人读 diff，提交一个 PR；mcpp-index 评审与测试。
4. skill `mwrap-add-library`（或新增的发布 skill）写明这一流程；不自动开 PR。

同一个 PR 里同时有 mwrap 版本与它的 compat，没有「版本可装但依赖缺失」的窗口。

### 6.6 发布前的检查

发布脚本在**不含重定向的干净 home** 里（只有已发布索引）确认：`mcpp/index` 的每个描述符与已发布镜像一致或是同步的
新增；`mcpp.toml` 里每个 `compat.<名>` 依赖，在「已发布索引 + 本次要同步的内容」里能以要求的版本解析。
需要联网，放在发布脚本，不放 PR 的 CI。

### 6.7 mcpp-index 一侧的改动

- **目录整理**（一次提交，纯重命名）：212 个在 `pkgs/c/`、1 个在 `pkgs/e/` 的 compat 描述符，按所有权移入
  `pkgs/compat/`（约 177 个）与 `pkgs/mwrap-compat/`（第 3.3 节的 36 个加依赖闭包），文件名改为 `<名>.lua`，内容不变。
  mwrap-compat 部分同时删除 `extensions.autoupdate`。
- **同一个 PR 更新写死的路径**：`validate.yml` 里读取 `compat.ffmpeg` 的步骤与注释、`tools/compat-ffmpeg/gen_config.sh`
  的默认输出、`tests/test_select_members.py` 的夹具、`docs/` 里的布局说明（「`<x>` 是首字母」一类的描述）。历史计划文档
  （`.agents/docs`、`docs/superpowers`）不改。
- **新增 lint**：
  - `namespace = "compat"` 的描述符必须在 `pkgs/compat/` 或 `pkgs/mwrap-compat/`，且这两个目录下只能是 compat（I2 的检查）；
  - `pkgs/mwrap-compat/` 的内容必须与 `tools/mwrap-compat/SYNC.toml` 记录的目录哈希一致，被手改就失败，错误信息指向 mwrap 仓库；
  - `pkgs/mwrap-compat/` 里不得有 `extensions.autoupdate`。
- **两个 README**：`pkgs/mwrap-compat/README.md` 说明「由 mcpplibs/mwrap 同步，勿直接编辑；compat 的问题与 PR 提到 mwrap」；
  `pkgs/compat/README.md` 说明哪些包归 mwrap、怎样转给 mwrap（第 6.1 节）。
- **工具**：`tools/compat-ffmpeg`、`tools/gmp` 的再生成流水线随各自的包保留在 mcpp-index，除非该包转给 mwrap（转时一并迁走）。
- CI 代价：213 个描述符的路径变化，按依赖图选成员，基本等于全量运行一次；一次性。
- 兼容：`pkgs/mwrap/`、`pkgs/mcpp/` 已证明客户端接受命名空间目录；在 `min_mcpp` 对应的最低版本上【待验证】。
- 顺序：这一步先于 mwrap 一侧的实现。

### 6.8 规范、文档与 skill

- **规范（`spec/`，与 mcpp-index `docs/mwrap*.md` 字节镜像）**：本方案的规则属于集合自身的规则，写在本设计方案和
  `docs/` 中，**不进规范**，因此不触发镜像的联动修改。
- `docs/collection.md`：新增「compat 描述符」一节（归属、不变式 I1–I3、同步）；准入里「`compat.<lib>` 已存在」
  改为「已存在，或随库在 `mcpp/index` 里提交」。
- `docs/contributing.md`（及中文）：内置库的步骤里加「没有 `compat.<lib>` 时」：写描述符、头文件测试、测试工程里的
  `[indices]`；加「提交 mwrap 新版本到 mcpp-index」。
- `docs/branch-protection.md`（及中文）：CI 触发表加 `mcpp/index/` 一行。
- skill `mwrap-add-library`：把「没有 `compat.<lib>` 就停止」改为写描述符的流程；描述符编写只放链接
  （mcpp-index 的 `docs/repository-and-schema.md`、`docs/descriptor-examples.md`、其添加包的 skill，mcpp 的
  `docs/specs/package-identity.md`）和验证命令 `mcpp xpkg parse`。
- 千库计划的说明（README 提示框、`docs/contributing.md`）：「mcpp-index 已有 `compat.<lib>`」的限定放宽为
  「已有，或按流程随库提交」；不适合的仍然拒收：复杂 compat 包、boost 分部件、系统库。

### 6.9 对千库计划的影响

- 解除「必须先有 `compat.<lib>`」这一最大的前置限制：agent 可以在一个 PR 里交付封装、描述符与两类测试。
- 评审仍是一次（mwrap 的 PR）；mcpp-index 一侧只在提交 mwrap 新版本时做一次集中评审。
- compat 描述符的质量在 mwrap 一侧至少由 `mcpp xpkg parse`、闭合检查和头文件测试兜底；mcpp-index 的 lint
  在同步时再检查一次。

### 6.10 实施中发现的约束与取舍（对第 3–6 节的修订）

- **客户端只扫描 `pkgs/<目录>/*.lua` 一层**（mcpp 2026.12.9.1 实测：`pkgs/mwrap/compat/x.lua` 找不到，`pkgs/compat/x.lua` 找得到）。
  所以镜像目录是一层的 `pkgs/mwrap-compat/`，不是 `pkgs/mwrap/compat/`；嵌套需要客户端（mcpp 或 xlings）改动。
- **`pkgs/` 里只放描述符。** mcpp-index 的站点构建（xpkgindex）按 git 历史回放 `pkgs/`，把其中每个文件当作一个包；镜像的说明和
  `SYNC.toml` 因此放在 `tools/mwrap-compat/`，不放在 `pkgs/mwrap-compat/`。
- **集合自己的包 `mcpplibs:mwrap` 在 `pkgs/mwrap/mwrap.lua`**（与它的封装同目录）；mcpp-index 的身份 lint 为它留了例外。
- **项目级索引与 xim 运行时依赖（mcpp-community/mcpp#1081）。** compat 重定向到 `mcpp/index` 时，来自该索引的包所依赖的
  xim 包（glx-runtime → `xim:graphics` → libglvnd、mesa）被装进工程私有环境 `<project>/.mcpp/.xlings/subos/_/`，而产物的 RUNPATH
  和 mcpp 的运行时校验只看机器的 `subos/default/lib`：libGL 两处都不在，`--strict` 下报 72 条 degradation，没有系统 GL 的机器上
  窗口程序也加载不到它。同一个 `MCPP_HOME` 里别处先装过 `xim:graphics`，这个现象就消失，所以只在干净 runner 上出现。
  办法：需要 GL 的工程（imgui 的测试工程、`tests/all-features`、imgui 的三个模板）在自己的工作区写
  `[xlings.workspace] "xim:graphics" = { linux = "" }`，装到机器环境里；其他平台没有对应的键，什么也不声明。mcpp 修复后删掉。
- **imgui 的测试工程不在 Windows 上运行**：mtest 的依赖图是 openkal，而 glfw 要求 kernel-abi 为 windows（`NOT_ON`）；imgui 模块
  仍由 `tests/all-features` 在 Windows 上构建并运行。
- **mtest 的消息流不接受流操纵符**（`std::hex` 等）：用 `std::format` 写进消息。

## 7. 风险与缓解

| 风险 | 缓解 |
|---|---|
| 镜像被直接改动，下次同步被覆盖 | `tools/mwrap-compat/SYNC.toml` 的目录哈希 lint；README 指向 mwrap；紧急修复也走 mwrap 并做一次计划外同步 |
| mwrap 发布节奏约束 compat 的更新 | 转给 mwrap 的只是 mwrap 依赖的部分；其余仍由 mcpp-index 自己的机器人和流程更新；计划外的同步是允许的 |
| 转入镜像的包失去自动更新机器人 | 版本更新走 mwrap 的「移动锁定版本」流程；这是转入的代价，逐包决定是否值得转 |
| 重定向遮挡整个命名空间，漏了一个依赖就解析失败 | I1 的闭合检查；`check_repo.py` 在 PR 阶段就报 |
| 同步时才发现 mcpp-index 的 lint 失败 | 同步工具在有检出时本地先跑 lint；`mcpp xpkg parse` 在 mwrap 的 PR 阶段就跑 |
| 每个测试工程的 `[indices]` 路径写错 | `new_lib.py` 生成，`check_repo.py` 检查；模板测试由工具注入 |
| 暂存描述符的下载地址来自 PR，CI 会下载并编译它 | `pull_request` 事件对来自 fork 的 PR 没有机密；描述符只允许上游官方发布地址并带 sha256；评审核对地址与摘要；同步时 mcpp-index 的 lint 再校验 |
| 描述符许可歧义 | 保留 CC0 声明 |
| 同时进行的转入与 mcpp-index 的机器人更新冲突 | 转入时在 mcpp-index 一侧先去掉该文件的 `extensions.autoupdate`，且确认没有待合并的更新 PR |
| 并行 PR 在共享的生成文件上冲突（`mcpp.toml`、`catalog.toml`、README 表格、`src/mwrap.cppm`） | 本文不解决；约定 rebase 后重新运行 `gen_*` 工具，不手工合并生成块 |

## 8. 分期（带实现状态）

1. **mcpp-index（已提交为 mcpplibs/mcpp-index#1032）**：第 6.7 节：目录整理、路径与文档更新、新 lint、两个 README、初始的 `tools/mwrap-compat/SYNC.toml`、`mwrap.lua` 去掉自动更新。
2. **mwrap（已实现，在同一个 PR 里）**：`mcpp/index/`（初始内容是第 3.3 节的 36 个连同依赖闭包共 53 个描述符，
   全部在 `owned.toml` 里，去掉了 `extensions.autoupdate`；测试曾经用的 `compat.gtest` 随测试改用 mtest 而移除）、`tools/compat_index.py`（`check`：解析、闭合、唯一归属、测试工程的
   重定向、头文件测试；`adopt`；`sync`，含管理员 hotfix 的处理）、35 个测试工程的 `[indices]`、`test_template.py` 的注入、
   `new_lib.py`、`check_repo.py`、`select_modules.py`、文档与 skill。头文件测试（第 6.3 节）一个也还没写：现有描述符都是接管的，
   它们的头文件测试可选；新写的描述符才要求有。
3. **第一次同步**：随下一个 mwrap 版本，按第 6.5 节提交到 mcpp-index。
4. **mcpp（独立）**：#1080 的请求落地之后，用「本地优先」的叠加条目取代每个工程里的整命名空间重定向，
   闭合不变式 I1 随之放宽；依赖键与目录布局不变。

## 9. 向 mcpp 提出的请求

mcpp-community/mcpp#1080：（A）项目级的叠加索引条目；（B）包自带索引；补充的评论（实测 E7–E11）说明本方案需要
**本地优先**：路径索引里的身份与版本优先于默认索引，其余仍来自默认索引，由项目显式声明。落地后，mwrap 不必再让
`mcpp/index` 包含图里的全部 compat 包。

## 10. 待验证与待决

- 【待验证】在仓库锁定的 mcpp 2026.12.12.1 与 `min_mcpp` 的最低版本上复测 E1、E8、E11，以及 `pkgs/mwrap-compat/` 的识别。
- 【待验证】`[indices]` 重定向在 macOS、Windows 上的行为，及 Windows 绝对路径写法。
- 【待验证】闭合检查取依赖关系的办法：`mcpp xpkg parse` 的输出是否包含 `deps`，否则解析描述符的 `deps` 字段。
- 【待决】转入 mwrap 的下一批包：按什么标准逐包扩大（有 mwrap 依赖、机器人与镜像的处理已定）。
- 【待决】`mcpp/index/README.md` 与 `docs/collection.md` 的措辞边界。
