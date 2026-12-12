# mwrap 与 mcpp-index 的 compat 联动设计方案

> 日期：2026-12-12
> 状态：草案，待 review。本文只写设计，不含实现；实现随后在 mwrap 与 mcpp-index 两个仓库分别提交。
> 标注约定：未标注的条目是已确定的方向；标【提议】的是起草时补充、需要确认的；标【待验证】的是依赖引擎或
> 索引行为、尚未实测的。第 3 节的实测记录用 mcpp 2026.12.9.1，仓库锁定的 2026.12.12.1 未逐项复测。

## 1. 背景与问题

内置库（`kind = "builtin"`）的实现来自 `compat.<lib>`：一个在 mcpp-index 里发布的传统实现包，mwrap 的
`[feature-deps.<lib>]` 依赖它，封装只是模块单元和宏映射。今天新增一个内置库的前提是 `compat.<lib>` 已在 mcpp-index
发布，由此产生三个问题：

1. **跨仓库等待**：库的作者要先在 mcpp-index 合并描述符，再回到 mwrap 提交封装，两边各自评审、各自 CI。
2. **没有 `compat.<lib>` 就是死路**：库的准入判断在这里停止，计划中的大量新增（千库计划）会被 mcpp-index 的现有
   `compat.*` 数量封顶（2026-12-12 为 213 个，其中不少是 boost 分部件、CUDA、系统库，并不适合封装）。
3. **compat 描述符分散**：213 个 compat 描述符按名字首字母散在 `pkgs/<首字母>/` 下（212 个在 `pkgs/c/`，1 个在
   `pkgs/e/`），而 mwrap 的描述符已经集中在 `pkgs/mwrap/`；从 mwrap 的库找到它的 compat 描述符没有规律可循。

## 2. 目标与非目标

目标：

- 新增内置库时，封装与它缺少的 `compat.<lib>` 描述符在**同一个 mwrap PR** 里提交、测试、评审。
- 使用者看到的依赖始终是**公开的 `compat.<lib>`**；mwrap 的发布不要求使用者做任何配置。
- 描述符的归属清楚：暂存在 mwrap，晋升之后归 mcpp-index，不出现两处各改一份。
- compat 包自己的头文件测试跟着库的 CI 跑，晋升前后是同一份测试。
- mcpp-index 里的 compat 描述符集中到 `pkgs/compat/`。

非目标：

- 不改变包身份模型，不引入新的包格式，不要求使用者添加索引。
- 不改变 mcpp 引擎；需要引擎支持的部分提出请求（第 9 节），不阻塞本方案。
- 不收复杂 compat 包（vendored 源码、`build.mcpp`、补丁、再生成流水线）：它们对应的库仍是独立仓库。
- 不在本文规定千库计划的候选清单与认领方式。

## 3. 现状与实测

### 3.1 引擎行为（mcpp 2026.12.9.1，隔离的 `MCPP_HOME`）

| # | 做法 | 结果 |
|---|---|---|
| E1 | 项目写 `[indices] compat = { path = "<只含一个描述符的目录>" }`，同时依赖 `compat.cjson` 与 `compat.zlib` | `compat.zlib` 解析失败（`no package found for exact selector`）：路径索引**遮住整个命名空间** |
| E2 | `mcpp index add <名> <目录>`（home 级），目录里有 `pkgs/compat/<名>.lua` | 暂存的包与已发布的 `compat.zlib` **同时**解析成功：叠加，不遮挡 |
| E3 | 同 E2，目录分别是「git 仓库的一个子目录」和「普通目录（无 git）」 | 两者都被接受并解析成功 |
| E4 | 包 `a` 声明 `[indices]` 并依赖该索引的包；项目 `b` 以 `path` 依赖 `a` | 在 `a` 里解析成功；在 `b` 里 `no package found`：**依赖声明的 `[indices]` 不被读取**（与 mcpp 清单语义 §9.10「作用域 C」一致） |
| E5 | 暂存索引里描述符放在 `pkgs/compat/` 而不是 `pkgs/c/` | 被正常识别 |
| E6 | `mcpp xpkg parse <描述符>` | 按解析器的方式校验描述符，可在本地验证 |

结论：在 mwrap 一侧暂存描述符、用 home 级 `mcpp index add` 叠加，今天就能工作；项目内的 `[indices]` 不能用来做
这件事（E1），包也不能把索引带给使用者（E4）。后者已向 mcpp 提出请求（第 9 节）。

### 3.2 mcpp-index

- 描述符按声明的身份 `(namespace, name)` 被找到，文件名只是提示；已有按命名空间分的目录 `pkgs/mwrap/`（52 个）、
  `pkgs/mcpp/`，客户端本来就扫描全部一级子目录。`index.toml` 的 `min_mcpp` 为 `2026.9.18.3`。
- 脚本和 lint 基本使用 `pkgs/*/*.lua` 一层通配，不依赖首字母目录。写死 `pkgs/c/compat.*` 路径的只有少数几处：
  `.github/workflows/validate.yml`（读取 `compat.ffmpeg` 描述符的步骤和注释）、`tools/compat-ffmpeg/gen_config.sh`
  的默认输出、`tests/test_select_members.py` 的夹具，以及 `docs/` 中的描述符布局说明（`repository-and-schema.md`、
  `descriptor-examples.md`、`package-types.md`、`openkal-compat.md` 及中文版）。
- 每个包配一个「消费者测试」的约定存在（`tests/examples/<成员>/`，约 288 个成员），但不是机械强制的：
  `tests/select_members.py` 对「没有成员触达的描述符」只发警告。
- `pkgs/m/mwrap.lua` 带 `extensions.autoupdate`：标签出现后由机器人开 PR 增加新版本。
- 描述符以 CC0 发布。

### 3.3 mwrap

- `tools/select_modules.py` 把 `modules/<lib>/`、`upstreams/<lib>/`、`include/mwrap/<lib>/`、`templates/<lib>*/`
  映射到该库；`tools/test_module.py` 依次运行 `modules/<lib>/tests` 与嵌套工程 `modules/<lib>/tests/tests/<名>/mcpp.toml`。
- 状态 `candidate`：在本仓库测试、尚未收录，发布时拒绝（`docs/collection.md`）。
- 规范 `spec/mwrap*.md` 与 mcpp-index 的 `docs/mwrap*.md` 逐字节相同，`tools/check_spec_sync.py` 对 mcpp-index
  main 比较。集合自身的规则不在规范里，写在本目录的设计方案和 `docs/` 中。

## 4. 方案总览

```text
 mwrap 仓库                                           mcpp-index 仓库
 ──────────                                           ──────────────
 库 PR：封装 + 缺少的 compat 描述符
   mcpp/index/pkgs/compat/<名>.lua   ── 暂存 ──┐
   modules/<库>/tests/tests/compat/            │  CI：mcpp index add 叠加暂存索引
   status = candidate                          │      封装测试 + compat 头文件测试
                                               ▼
                                   晋升 PR（只含描述符）──────────▶ pkgs/compat/<名>.lua
                                               │                       （此后归 mcpp-index）
 后续 PR：删除暂存副本，库转为 certified ◀───────┘ 合并之后
 发布冻结：每个 compat.* 依赖都已在已发布索引里（门禁）
```

要点：**暂存而不是发布**；**只新增、不覆盖**；**compat 先于 mwrap 发布**；**测试留在 mwrap**。

## 5. 已确定的决定

1. 依赖使用公开命名空间 `compat`，名字是 `compat.<lib>`；不引入内部命名空间。
2. 暂存索引放在仓库的 `mcpp/index/`，布局照搬 mcpp-index；`mcpp/` 同时是以后放构建插件等 mcpp 相关内容的目录。
3. 暂存集合只含 mcpp-index 里**尚不存在**的描述符；晋升之后从 mwrap 删除；已发布描述符的任何修改（含新版本）
   都在 mcpp-index 进行，mwrap 的工具不覆盖它。
4. 依赖暂存描述符的库必须是 `candidate`；晋升完成后才能 `certified`。
5. compat 包的头文件测试放在 mwrap，是库的嵌套测试工程（第 6.3 节）；mcpp-index 对这类包不要求再写消费者测试。
6. mcpp-index 里的全部 compat 描述符（213 个，含 `pkgs/e/` 的 1 个）迁入 `pkgs/compat/`，文件名为 `<名>.lua`
   （与 `pkgs/mwrap/` 一致）。
7. 描述符模式不复制进 mwrap 的文档：用链接指向 mcpp 与 mcpp-index 的权威文档，并用 `mcpp xpkg parse` 校验。
8. 引擎侧的需求提为 mcpp 的 issue（第 9 节），不阻塞本方案。

## 6. 设计

### 6.1 归属与不变式

- 一个 compat 描述符在任一时刻**只有一个归属**：暂存期归 mwrap，晋升之后归 mcpp-index。
- 不变式 I1：暂存集合与已发布集合不相交（E2 的叠加只证明不同名时可并存；同一身份出现在两个索引里时的行为
  【待验证】，按规范设计应报歧义，不依赖它）。
- 不变式 I2：库的 `[feature-deps]` 里的每个 `compat.<名>`，要么在暂存集合里，要么已发布；在暂存集合里的，库必须是 `candidate`。
- 需要已发布 compat 包的**新版本**（例如库要升级上游）：在 mcpp-index 里添加版本（它已有自动更新流程），mwrap 的
  PR 等它合并。这是唯一仍要「先等另一个仓库」的情形，只发生在版本变化时；暂存同名描述符违反 I1，不允许。

### 6.2 mwrap 一侧的暂存索引 `mcpp/index/`

```text
mcpp/
  index/
    index.toml                      # 版本契约，同 mcpp-index：[index] min_mcpp
    README.md                       # 这是暂存区，不是发布位置；规则见本文
    pkgs/compat/<名>.lua            # 与晋升后在 mcpp-index 的内容逐字节相同
  plugins/                          # 【提议】以后放构建插件，本方案不涉及
```

- 描述符文件头写 CC0 声明（与 mcpp-index 的许可一致，避免晋升时的许可歧义）；`mcpp/index/README.md` 说明这一点。
- `mcpp/` 与 mcpp 的机器状态目录 `.mcpp/` 只差一个点，README 里注明两者不同；目录内不使用 `xpkgs/` 命名
  （在 mcpp 的术语里它是已安装载荷的目录，不是描述符目录）。
- 描述符写法遵循 mcpp-index 的模式：身份 `(namespace = "compat", name = "<名>")`、`xpm` 下载与 sha256、`mcpp` 段。
  规范来源见第 6.8 节的链接；本仓库不复制。

### 6.3 compat 包的头文件测试

测试证明「描述符本身能构建、链接，头文件可用」，与模块封装的测试（证明 `import` 的契约）是两件事。

- **位置**：`modules/<库>/tests/tests/compat/`，一个嵌套测试工程：`mcpp.toml` **只依赖** `compat.<库>`（不依赖
  `mcpplibs.mwrap`），`tests/*.cpp` 用 `#include` 直接调用上游函数并断言。
- **为什么放这里**，比较过的三处：

  | 位置 | 评价 |
  |---|---|
  | `modules/<库>/tests/tests/compat/` | **采用**。`tools/test_module.py` 已经按 `tests/tests/*/mcpp.toml` 运行嵌套工程；`select_modules.py` 已把 `modules/<库>/` 映射到该库的 CI；晋升之后暂存文件被删除，测试仍在，且解析路径从暂存索引变成已发布索引，测试本身不变 |
  | `mcpp/index/tests/` | 随暂存区一起消失，晋升之后测试就没有了；还要新增选择规则与 job |
  | 顶层 `tests/compat/` | 顶层 `tests/` 在 `select_modules.py` 里只触发核心，不触发该库的 CI |

- **何时要求**：依赖暂存描述符的库必须有；其余库可选（已发布的 compat 包在 mcpp-index 里通常已有消费者测试）。
  `tools/check_repo.py` 检查前一种情形。
- **mcpp-index 一侧**：这类包的测试在 mwrap，因此晋升 PR 不带 `tests/examples` 成员；在描述符里记录出处
  （【提议】`extensions = { tested_by = { repo = "mcpplibs/mwrap", path = "modules/<库>/tests/tests/compat" } }`；
  【待验证】解析器与 lint 是否接受该键，不接受则用头部注释代替）。mcpp-index 的贡献文档写明这条途径。

### 6.4 CI 与本地运行

- 一个小工具（【提议】`tools/compat_index.py`）负责：`register`（把 `mcpp/index` 以 `mcpp index add staged <目录>`
  加入当前 home，幂等）与 `unregister`（`mcpp index remove staged`）。E3 说明目录不需要是 git 仓库。
- CI：核心、库、umbrella 三类 job 在安装工具之后、运行测试之前执行 `register`（放进 `setup-xlings` 动作的一个可选输入，
  暂存目录有描述符时才执行）。runner 是一次性的，不需要清理。
- 本地：`tools/test_module.py` 与 `tools/test_template.py` 在运行前 `register`、结束后 `unregister`（`finally`），
  避免暂存索引长期留在开发者的 home 里。隔离的 `MCPP_HOME` 需要重新安装工具链，成本高，不作为默认。
- 选择：`select_modules.py` 把 `mcpp/index/pkgs/compat/<名>.lua` 映射到 `[feature-deps]` 里依赖 `compat.<名>` 的库；
  映射不到的、以及 `mcpp/index/index.toml`、`tools/compat_index.py` 的改动，选择全部。
- 导出审计不变：它读上游归档头文件，与描述符来源无关。

### 6.5 晋升流程

1. **库 PR（mwrap）**：封装、暂存描述符、compat 头文件测试、`status = "candidate"`。CI 通过。
2. **晋升 PR（mcpp-index）**：由工具（【提议】`tools/compat_index.py promote <库>`）生成：把
   `mcpp/index/pkgs/compat/<名>.lua` 原样放到 `pkgs/compat/<名>.lua`，加出处记录，先用 `mcpp xpkg parse` 校验；
   工具**拒绝**覆盖已存在的描述符。该 PR 按 mcpp-index 自己的规则评审与测试。
3. **收尾 PR（mwrap）**：晋升 PR 合并之后，删除暂存副本，库改为 `certified`；这是机械改动，可由同一个工具生成。
4. **发布**：先于 mwrap 的发布完成第 2 步。`pkgs/m/mwrap.lua` 的自动更新机器人在标签之后开 PR，只要
   compat 先已发布，它与本流程不冲突；因此**不把 compat 描述符与 mwrap 版本做成同一个 mcpp-index PR**。

### 6.6 发布门禁

发布冻结时（需要联网，放在发布脚本，不放 PR 的 CI）：在**不含暂存索引的干净 home** 里，`mcpp.toml` 中每个
`compat.<名>` 依赖都能以要求的版本解析。有一个解析不到，对应的库保持 `candidate`，本次发布拒绝它。

### 6.7 mcpp-index 一侧：迁入 `pkgs/compat/`

- 范围：全部 213 个 `namespace = "compat"` 的描述符，一次提交里 `git mv`，文件名 `<名>.lua`，内容不变。
  只迁一部分会让 compat 同时存在于两处，不采用。
- 同一个 PR 更新写死的路径：`validate.yml` 里读取 `compat.ffmpeg` 描述符的步骤和注释、
  `tools/compat-ffmpeg/gen_config.sh` 的默认输出、`tests/test_select_members.py` 的夹具、`docs/` 里的布局说明
  （「`<x>` 是首字母」一类的描述改为「compat 在 `pkgs/compat/`」）。历史计划文档（`.agents/docs`、`docs/superpowers`）
  是历史记录，不改。
- 新增 lint：`namespace = "compat"` 的描述符必须在 `pkgs/compat/` 下，且该目录下只能是 compat（与 mwrap 的
  身份 lint 同构）。
- 约 288 个测试成员的 `[indices] compat = { path = "../../.." }` 指向仓库根，不受影响。
- CI 代价：213 个描述符变化，按依赖图选成员，基本等于全量运行一次；这是一次性的。
- 回退：纯重命名，`git revert` 即可。
- 兼容：`pkgs/mwrap/`、`pkgs/mcpp/` 已证明客户端接受命名空间目录；在 `min_mcpp` 对应的最低版本上
  【待验证】，迁移 PR 里用最低支持版本跑一次解析。
- 顺序：迁移 PR **先于**本文第 6.5 节的晋升（晋升的目标路径是 `pkgs/compat/`）。

### 6.8 规范、文档与 skill

- **规范（`spec/`，与 mcpp-index `docs/mwrap*.md` 字节镜像）**：本方案的规则属于集合自身的规则，写在本设计方案和
  `docs/` 中，**不进规范**，因此不触发镜像的联动修改。若以后要把暂存规则写进规范，需两个仓库同时改。
- `docs/collection.md`：新增「compat 描述符」一节（归属、不变式、状态与晋升）；准入里「`compat.<lib>` 已存在」
  改为「已存在，或随库暂存」。
- `docs/contributing.md`（及中文）：内置库的步骤里加「没有 `compat.<lib>` 时」：暂存、头文件测试、`candidate`、晋升。
- `docs/branch-protection.md`（及中文）：CI 触发表加 `mcpp/index/` 一行。
- skill `mwrap-add-library`：把「没有 `compat.<lib>` 就停止」改为暂存流程；描述符编写只放链接（mcpp-index 的
  `docs/repository-and-schema.md`、`docs/descriptor-examples.md`、其添加包的 skill，mcpp 的
  `docs/specs/package-identity.md`）和验证命令 `mcpp xpkg parse`。
- 千库计划的说明（README 提示框、`docs/contributing.md`）：「mcpp-index 已有 `compat.<lib>`」的限定放宽为
  「已有，或按暂存流程随库提交」；不适合的仍然拒收：复杂 compat 包、boost 分部件、系统库。
- mcpp-index 的贡献文档：说明来自 mwrap 的 compat 包由 mwrap 承担测试，描述符里的出处记录是什么。

### 6.9 对千库计划的影响

- 解除「必须先有 `compat.<lib>`」这一最大的前置限制：agent 可以在一个 PR 里交付封装、描述符与两类测试。
- 每个缺 compat 的库仍然是两个仓库的两次评审（库 PR、晋升 PR）；评审容量与同时开放的 PR 数量需要限制，
  这是计划本身要定的，不在本文范围。
- compat 描述符的质量由 mcpp-index 的评审与 lint 兜底；mwrap 一侧至少保证 `mcpp xpkg parse` 通过且头文件测试通过。

## 7. 风险与缓解

| 风险 | 缓解 |
|---|---|
| 暂存与已发布同名，造成歧义 | I1；`check_repo.py` 检查暂存集合与（联网时）已发布集合；晋升工具拒绝覆盖 |
| 暂存描述符长期不晋升 | 库保持 `candidate`，发布拒绝；门禁（6.6）兜底 |
| 本地 `mcpp index add` 污染开发者的 home | 工具在 `finally` 里 `unregister`；文档注明 |
| 迁入 `pkgs/compat/` 的 CI 代价大、路径遗漏 | 一次性；列出的写死路径一并更新；新 lint 防回退；纯重命名可回退 |
| `tested_by` 键不被解析器或 lint 接受 | 退回头部注释；提前用 `mcpp xpkg parse` 与 lint 验证 |
| 引擎行为变化（叠加语义、`mcpp index add` 对目录的支持） | 第 3.1 节实测记录；已向 mcpp 提出请求（第 9 节）；CI 里有一个暂存描述符的冒烟测试 |
| 描述符许可歧义 | 暂存文件带 CC0 声明 |
| 暂存描述符的下载地址来自 PR，CI 会下载并编译它 | `pull_request` 事件对来自 fork 的 PR 没有机密；描述符只允许上游官方发布地址并带 sha256；评审核对地址与摘要；晋升时 mcpp-index 的 lint 再校验一次 |
| 并行 PR 在共享的生成文件上冲突（`mcpp.toml`、`catalog.toml`、README 表格、`src/mwrap.cppm`） | 本文不解决；约定 rebase 后重新运行 `gen_*` 工具，不手工合并生成块 |

## 8. 分期

1. **mcpp-index**：迁入 `pkgs/compat/`、新 lint、路径与文档更新、贡献文档里的出处说明。
2. **mwrap（第一部分）**：`mcpp/index/` 暂存区、`tools/compat_index.py`（`register`、`unregister`、`check`）、CI 的
   `register` 步骤、`select_modules.py` 映射、`check_repo.py` 的不变式与测试要求、文档与 skill、一个冒烟用的暂存描述符测试。
3. **mwrap（第二部分）**：`promote` 子命令与收尾 PR 的生成、发布门禁（6.6）接入发布脚本。
4. **mcpp（独立）**：叠加索引与包自带索引的请求，落地之后用它们替换 home 级的 `mcpp index add`，依赖键不变。

## 9. 向 mcpp 提出的请求

mcpp-community/mcpp#1080：（A）项目级的叠加索引条目，语义是叠加而不是遮挡，同一身份两处出现时拒绝；
（B）包自带索引，只用于解析该包自己的依赖，在 `mcpp.lock` 里记录，带清单下限。落地后，暂存索引可以随项目声明
而不必修改 home；本方案的依赖键与目录布局不需要变化。

## 10. 待验证与待决

- 【待验证】`tested_by` 一类的 `extensions` 键是否被 mcpp-index 的解析与 lint 接受。
- 【待验证】在仓库锁定的 mcpp 2026.12.12.1 与 `min_mcpp` 的最低版本上复测 E2、E3、E5；`mcpp index add` 在 macOS、Windows 上的行为。
- 【待决】晋升 PR 由工具自动开，还是工具只生成文件、由人开 PR。
- 【待决】`mcpp/index/README.md` 与 `docs/collection.md` 的措辞边界（哪些写在设计方案，哪些写在面向贡献者的文档）。
- 【待决】对已发布 compat 包「需要新版本」的情形，mwrap 的 PR 在等待期间用什么状态（`candidate`，或 PR 保持 draft）。
