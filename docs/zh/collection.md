# mwrap 集合

[English](../collection.md)

> 草案。标"提议"的条目待 review，其余是仓库现在的做法。
> 设计与理由见 [.agents/docs/2026-12-06-mwrap-design.md](../../.agents/docs/2026-12-06-mwrap-design.md)。

[mwrap 规范](../../spec/zh/mwrap.md)规定怎样把任意 C 或 C++ 库封装为 C++ 模块，它是开放的：任何人都可以按它
发布并自己维护封装，以 `<owner>.mwrap.<lib>` 登记在 mcpp-index。本文的范围更窄，讲的是 mcpplibs 维护的集合
`mcpplibs.mwrap`：收哪些库、封装放在哪里、库怎样加入。

## 一个包，每个库一个 feature

使用者依赖集合的某个版本，打开要用的库：

```toml
[dependencies]
mcpplibs.mwrap = { version = "2026.12.12.1", features = ["zlib", "lz4", "cjson"] }
```

`import mcpplibs.mwrap;` 是总模块：它重导出每个已开启 feature 的模块（`src/mwrap.cppm`，由
`tools/gen_umbrella.py` 按 `mcpp.toml` 写出；mcpp 为每个开启的 feature 定义 `MCPP_FEATURE_<NAME>`）。同时开多个
feature 时，建议改为明确导入要用的模块，让不同库的名字互不干扰；`tests/all-features` 把内置库一次全开并导入总模块，
没有放进去的在其中列出并写明原因（目前：`xxhash` 与 `lz4`、`zstd` 同用时，后两者把自带的旧 `xxhash.h` 放进 include 路径，已在 mcpp-index#1017 修复；
`imgui`，见下）。

Linux 上用到 `imgui` 的可执行程序会被 mcpp 2026.11.27.1 及以后拒绝（运行时闭包检查）：`libX11.so.6`（以及 Xext、xcb、
Xau、Xdmcp）从 `compat.x11`（`compat.glfw` 构建、mcpp 部署在程序旁的那份）链接，却从 `xim:libX11` 加载，因为
`compat.glx-runtime` 的 GL farm（它用 `xim:graphics` 栈补齐自己成员的依赖）在 `DT_RPATH` 中排在 `$ORIGIN` 之前。链接读取的文件
不是加载器加载的文件。它与同时开启的其他库无关。修复在 mcpp（mcpp#1073：包发布的运行时搜索目录排在 `$ORIGIN` 之后，
SubOS 视图已经如此）；在有这个修复的版本发布之前，`tests/all-features` 不含 `imgui`。

库的模块是 `mcpplibs.mwrap.<lib>`，宏常量在 `mcpplibs::mwrap::<lib>::macros`，必须保持为宏的在
`<mwrap/<lib>/macros.hpp>`。上游名字不变。默认不启用任何库，feature 只增不删。库的模板是 `templates/<lib>` 和
`templates/<lib>-<name>`：`mcpp new app --template mcpplibs.mwrap@2026.12.12.1:zlib`。

## 两类库

| 类别 | 封装在哪里 | feature 做什么 |
|---|---|---|
| 内置 | 本仓库：`modules/<lib>/`、`upstreams/<lib>/`、`include/mwrap/<lib>/`、`templates/<lib>*` | 编译 `modules/<lib>/src` 的模块单元，实现是 `compat.<lib>` |
| 独立仓库 | 组织下自己的仓库 `mcpplibs/<lib>-m`，包 `mcpplibs.mwrap.<lib>` | 依赖该包的某个版本 |

除非封装复杂，库都内置。复杂指以下任一种：vendor 了上游源码、有 `build.mcpp`（生成、适配）、有补丁或 port 层、
需要构建期工具或插件、依赖随目标平台不同，或者规模和 feature 矩阵大到会主导集合的 CI。opencv-m 和 ffmpeg-m 是
典型的独立仓库。独立仓库的包版本跟随上游（规范的规则）；内置库的上游版本锁定在 `upstreams/<lib>/upstream.toml`，
随集合发版变动。

对使用者两类没有区别：都是一个 feature 加一个模块名。

## 库怎样加入

- **新封装**在本仓库里写成内置库（`tools/new_lib.py builtin`）；复杂的，新建仓库 `mcpplibs/<lib>-m`，集合以独立仓库
  feature 接入。
- **已有的封装**，无论是组织自己的还是个人的 `<owner>.mwrap.<lib>`，把实现带进本仓库即可加入
  （`tools/migrate_repo.py`）：模块单元、测试、模板、上游文档迁进来，模块名改为 `mcpplibs.mwrap.<lib>`，此后由集合维护。
  复杂的则迁到 mcpplibs 下的仓库。集合不依赖个人仓库。
- 加入不改动原仓库和它已发布的包：个人封装可以照旧按规范自己维护。

上游（每个库都适用）：

- 是成熟的库：不是新建的（提议：距首个稳定版本不少于三年，按项目谱系计算），使用广泛（star 多，或等量的名气：
  被 Debian、vcpkg、Conan、Homebrew 收录，是知名项目的依赖）；
- 是基础设施：被其它库和程序当零件用（压缩、哈希与加密、解析与序列化、数据库、网络、文本与编码、图像与音频编解码、
  内存与并发、数学与几何、脚本、系统），不是应用；
- 仍在维护，许可证与 Apache-2.0 的封装兼容，自己没有提供 C++ 模块。

新库不需要集合：在自己的仓库里以自己的名字提供模块，就像索引里的 `fmtlib.fmt`、`nlohmann.json`。已有的个人封装，
star 数是评审的参考，不是硬性规则。

## 简单的官方仓库已迁入

组织下不复杂的封装按各自的发布 tag 迁进了本仓库（28 个），个人试点 `Sunrisepeak/sqlite3-m` 一起迁入；20 个复杂的
保留独立仓库。每个内置库都记有 `migrated-from = "<repo>@<tag>"`。迁入之后：

- 迁走的仓库归档（只读），已发布的包 `mcpplibs.mwrap.<lib>` 留在 mcpp-index，按原有版本照常可装；
- 这些封装此后在本仓库维护，通过集合交付给使用者；
- 一个程序不能同时链接集合的 `mcpplibs.mwrap.<lib>` 和同名的旧包：同名的两个模块会被拒绝。程序从旧包换到集合的
  feature 要一步换完。

## 给 agent 用

集合以 [skill.md](../skill.md) 回答 `mcpp info mcpplibs.mwrap --agent-skill-doc`（`[package] agent_skill_doc`，
mcpp 2026.12.6.1 及以后）。一个包只有一份 sheet，所以它是入口，而不是每个库一页：怎么开 feature、封装是什么样子、
feature 列表（由 `tools/gen_readme.py` 按名单和清单写出），以及各库的页面（`modules/<lib>/README.md`）、测试和
template 在哪里。独立仓库库自己的 sheet 在它的仓库里。sheet、README 里的提示词和贡献提示词在两种语言里都用英文。

## 版本

集合有自己的版本号，与任何上游版本无关。每个版本锁定一份名单：每个内置库的上游版本和每个独立仓库的包版本。
某个发布 tag 处的 `catalog.toml` 就是这份名单。两次发布之间收录的库随下一次发布。版本号与 mcpp 一样是日历版本
`YYYY.M.D.N`：发布当天的日期加当天的序号，不补零（`2026.12.12.1`，同一天第二次发布是 `2026.12.12.2`）。
固定节奏，发版前冻结，每个库在 Linux、macOS、Windows 上通过。提议：冻结时不通过的库保持上一版的锁定；
安全修复可以不等周期。

需要独立仓库的库的其它上游版本的程序，直接依赖它的包，不经集合。

## 状态

| 状态 | 位置 | 含义 |
|---|---|---|
| 候选 | 本仓库，`status = "candidate"` | 在这里测试，尚未决定收录；发版时拒绝 |
| 已认证 | 某次发布的名单 | 随该次发布 |

经评审合入的 PR 加入的库即为已认证；`candidate` 用于需要先在这里测试、再做决定的库。

## 角色

| 角色 | 负责 | 记录在 |
|---|---|---|
| 仓库维护者 | 规范、工具、CI、收录裁定、发布 | [maintainers.md](../maintainers.md) |
| 封装维护者 | 一个内置库 | 名单中该库的 `maintainers` |
| 独立仓库维护者 | 一个独立仓库 | 该仓库 |
| 上游 | 库本身 | 名单中的名称、版本、主页和上游记录；只是标识，不代表上游背书 |
