# mwrap 集合

[English](../collection.md)

> 草案。标"提议"的条目待 review，其余是仓库现在的做法。
> 设计与理由见 [.agents/docs/2026-12-06-mwrap-design.md](../../.agents/docs/2026-12-06-mwrap-design.md)。

[mwrap 规范](../../spec/zh/mwrap.md)规定怎样把任意 C 或 C++ 库封装为 C++ 模块，任何人都可以按它发布封装
（`<owner>.mwrap.<lib>`）。本文讲的范围更窄：集合 `mcpplibs.mwrap` 收录哪些封装、怎样收录。

## 一个包，每个库一个 feature

使用者依赖集合的某个版本，打开要用的库：

```toml
[dependencies]
mcpplibs.mwrap = { version = "0.1.0", features = ["zlib", "cjson", "sqlite3"] }
```

库的模块是 `mcpplibs.mwrap.<lib>`，宏常量在 `mcpplibs::mwrap::<lib>::macros`，必须保持为宏的在
`<mwrap/<lib>/macros.hpp>`。上游名字不变。默认不启用任何库，feature 只增不删。

## 三类库

| 类别 | 封装在哪里 | feature 做什么 | 版本 |
|---|---|---|---|
| 内置 | 本仓库 `modules/<lib>/`，基于 `compat.<lib>` | 编译 `modules/<lib>/src` 的模块单元 | 上游版本锁定在 `upstreams/<lib>/`，随集合发版变动 |
| 官方独立 | 自己的仓库 `mcpplibs/<lib>-m`，包 `mcpplibs.mwrap.<lib>` | 依赖该包的某个版本 | 包版本跟随上游（规范的规则） |
| 第三方 | 作者的仓库，包 `<owner>.mwrap.<lib>` | 编译一层命名层：导入该包的某个发布 tag，把其中的名字以 `mcpplibs.mwrap.<lib>` 导出 | 作者决定，集合锁定其中一个 |

对使用者三类没有区别：都是一个 feature 加一个模块名。库属于哪一类只体现在名单里。

封装只是模块单元和宏映射、建立在已有的 `compat.<lib>` 之上（不 vendor 上游源码、没有 `build.mcpp`、
只有一条活跃的大版本线）的库内置。需要更多的（vendor 源码、代码生成、大的 feature 矩阵、自己的发布节奏）
用独立仓库。内置库变复杂后迁到独立仓库，feature 名和模块名不变；组织接管的第三方库同理。

## 版本

集合有自己的版本号，与任何上游版本无关。集合的每个版本锁定一份名单：每个库发布的包版本（官方、第三方）
或上游版本（内置）。某个发布 tag 处的 `catalog.toml` 就是这份名单。两次发布之间收录的库随下一次发布。

提议：日历版本 `YYYY.M.N`；固定节奏，发版前冻结，每个库在 Linux、macOS、Windows 上通过；冻结时不通过的库
保持上一版的锁定；安全修复可以不等周期。

需要官方库的其它上游版本的程序，直接依赖该库自己的包，不经集合。

## 收录条件

上游（三类都适用）：

- 是成熟的库：不是新建的（提议：距首个稳定版本不少于三年，按项目谱系计算），使用广泛（star 多，或等量的
  名气：被 Debian、vcpkg、Conan、Homebrew 收录，是知名项目的依赖）；
- 是基础设施：被其它库和程序当零件用（压缩、哈希与加密、解析与序列化、数据库、网络、文本与编码、图像与
  音频编解码、内存与并发、数学与几何、脚本、系统），不是应用或大型框架；
- 仍在维护，许可证与 Apache-2.0 的封装兼容，自己没有提供 C++ 模块。

新库不需要集合：在自己的仓库里以自己的名字提供模块，就像索引里的 `fmtlib.fmt`、`nlohmann.json`。

第三方封装另外要求：

- 封装仓库 star 大于 100（必要条件，不是充分条件）；
- 已以 `<owner>.mwrap.<lib>` 登记在 mcpp-index，有不可变的 `mwrap-<version>` tag；
- 通过集合的门禁：导出审计、测试与模板、三平台 CI、双语 README；
- 提议：没有 `build.mcpp`，或其 `build.mcpp` 单独评审；锁定的归档镜像到组织可控的位置；每次升级锁定都重新评审。

## 状态

| 状态 | 位置 | 含义 |
|---|---|---|
| 已登记 | mcpp-index | 可安装；任何人都可登记封装 |
| 候选 | 本仓库，`status = "candidate"` | 在这里测试；尚未满足全部收录条件；发版时拒绝 |
| 已认证 | 某次发布的名单 | 随该次发布 |

第三方试点 `sqlite3`（`sunrisepeak.mwrap.sqlite3`）是候选：仓库是新建的，不到 100 star，且通过发布 tag
而不是索引使用。

## 角色

| 角色 | 负责 | 记录在 |
|---|---|---|
| 仓库维护者 | 规范、工具、CI、收录裁定、发布 | [maintainers.md](../maintainers.md) |
| 封装维护者 | 一个内置库，或一个第三方库的认证 | 名单中该库的 `maintainers` |
| 上游 | 库本身 | 名单中的名称、版本和上游记录；只是标识，不代表上游背书 |
