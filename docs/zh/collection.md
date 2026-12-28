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
mcpplibs.mwrap = { version = "2026.12.28.1", features = ["zlib", "lz4", "cjson"] }
```

`import mcpplibs.mwrap;` 是总模块：它重导出每个已开启 feature 的模块（`src/mwrap.cppm` 重导出
`mcpplibs.mwrap.enabled`，后者由本集合的 `build.mcpp` 按本次构建的 feature 写出，因此不指名未开启的库，也没有条件导入）。同时开多个
feature 时，建议改为明确导入要用的模块，让不同库的名字互不干扰；`tests/all-features` 把所有内置库一次全开并导入总模块（GCC 与 Clang，CI 四个平台）；没有放进去的会在其中列出并写明原因，
目前一个也没有。它发现的两个冲突都已在上游修复：`xxhash` 与 `lz4`、`zstd` 同开时后两者把自带的 `xxhash.h` 放进了 include
路径（mcpp-index#1017），以及 Linux 上链接 glfw 或 GL 运行时的可执行程序，例如 `imgui` 和 `slint`（`compat.glx-runtime`
的 GL farm 在 `DT_RPATH` 中排在 `$ORIGIN` 之前，加载器给出的 `libX11.so.6` 与链接读取的不是同一个文件；mcpp 2026.12.12.1，
mcpp#1073）。所以集合的 `[package] mcpp` 是 `>=2026.12.12.1`。

库的模块是 `mcpplibs.mwrap.<lib>`，宏常量在 `mcpplibs::mwrap::<lib>::macros`，必须保持为宏的在
`<mwrap/<lib>/macros.hpp>`。上游名字不变。默认不启用任何库，feature 只增不删。库的模板是 `templates/<lib>` 和
`templates/<lib>-<name>`：`mcpp new app --template mcpplibs.mwrap@2026.12.28.1:zlib`。

## 两类库

| 类别 | 封装在哪里 | 在集合里 |
|---|---|---|
| 内置 | 本仓库：`modules/<lib>/`、`upstreams/<lib>/`、`include/mwrap/<lib>/`、`templates/<lib>*` | 一个 feature：编译 `modules/<lib>/src` 的模块单元，实现是 `compat.<lib>` |
| 独立仓库 | 自己的仓库，`mcpplibs/<lib>-m`（包 `mcpplibs.mwrap.<lib>`）或开发者的 `<owner>/<lib>-m` | 组织的：一个只转发包的 feature，由集合版本锁定一个发布，附 `modules/<lib>/README.md`；开发者的：只列出（README 表格、sheet） |

除非封装复杂，库都内置。判据是封装的维护面，而不是某类文件是否出现：如果实现可以由 `compat.<lib>` 描述符承担
（上游 release 归档、source globs、flags、generated files，至多一个小 install 钩子），封装本身只保留模块单元、宏映射和
`modules/<lib>/src/` 下的小适配源码，不需要 `build.mcpp`、构建期工具或插件、大的平台矩阵，也不在封装里放改变行为的补丁，
就不算复杂。一处小的上游兼容补丁可以放在 `modules/<lib>/patches/`，通过 mcpp 的依赖边 `patches`/`patch_root`
（mcpp 2026.11+）挂到 feature 上。集合的 CI 成本也计入判断：构建或 feature 矩阵会主导 CI 的封装保持独立。
opencv-m 和 ffmpeg-m 是典型的独立仓库；`jolt`、`sdl3`、`libjpeg_turbo`、`onnxruntime`、`nanobind` 按各自档位保持独立。
独立仓库的包版本跟随上游（规范的规则，封装修订加第四位）；内置库的上游版本锁定在 `upstreams/<lib>/upstream.toml`，随集合发版变动。

内置库是一个 feature 加一个模块名。组织的独立仓库的库也是一个 feature，`import mcpplibs.mwrap.<lib>;` 写法相同，但模块是它的包的：
feature 依赖这个包（`[feature-deps.<lib>]` 钉一个发布），`modules/<lib>/` 只放一个 README（它是什么、包、仓库），
包自带 sheet（`mcpp info <包> --agent-skill-doc`）。封装留在维护它的地方：集合只转发依赖，不复制、不构建、不拥有代码。
feature 带来的是包的默认 feature；要打开包自己的某个 feature，直接依赖这个包。

## 独立仓库自己的 feature

`-m` 仓库自己可能有 feature（opencv 的模块、protobuf 的 `codegen`、llama.cpp 的后端）。集合用内置库子 feature（`cjson-utils`、`libwebp-demux`）
的同一条规则处理：

- `<lib>` 是锁定的发布加上包的**默认** feature。默认 feature 本来就开着，不镜像。
- 集合镜像的包 feature `<name>` 是子 feature `<lib>-<name>`，名字不改：
  `opencv-dnn = { implies = ["opencv"], forward = ["mcpplibs.mwrap.opencv/dnn"] }`。它隐含 `<lib>`，转发到包的 feature，别的什么都没有
  （没有 sources，没有 `[feature-deps.<lib>-<name>]`），所以包只在 `[feature-deps.<lib>]` 钉一次。`tools/check_repo.py` 检查这个形式，库的 README 写出每个子 feature。
- 镜像的是使用者逐项要的能力开关（OpenCV 的模块和编解码器，protobuf 的 `gzip`、`upb`、`codegen`）。不镜像、直接依赖包本身（锁定的版本；
  键 `"mcpplibs.mwrap"` 加引号；版本不同会被判为无法调和）的有：按平台或硬件选择的后端（llama.cpp 的 `backend-metal` 只给 macOS，别处 mcpp 在解析时就停下）、
  调优和仅测试的 feature、自己的依赖与集合对不上的 feature（opencv 的 `dnn-onnxruntime` 要的 onnxruntime 与 `onnxruntime` feature 锁定的不同）、
  以及大到列不完的一族（Boost 的 120 个）。README 写明漏掉了哪些、为什么。
- 包把构建规则或工具交给依赖它的人的 `build.mcpp` 时（protobuf 的 `protogen`、grpc 的 `grpcgen`、slint 的规则），`[feature-deps.<lib>]` 要写
  `reexport = true`：不写，规则停在集合这一层（在 protobuf 上实测：使用方的 `import protogen;` 报 "no build dependency provides it"；写了，生成的模块能构建运行）。
  除此之外都不需要：feature 打开后，程序可以直接 `import mcpplibs.mwrap.<lib>;`，也可以经 `import mcpplibs.mwrap;`。
- `tools/test_module.py <lib>` 解析一个打开该 feature 和所有子 feature 的程序。子 feature 转发到包里没有的 feature 时，mcpp 只给 warning、退出码 0，
  所以工具把这条 warning 当失败。
- 包的新发布增加、改名或删掉 feature，就在一个 PR 里同时移动钉住的版本和子 feature。
- 包与集合共用的依赖要写版本范围，不钉死某个发布（grpc：c-ares、OpenSSL、zlib）。同一依赖的两个精确发布解析不到一起，两个库就不能同时打开。

## 库怎样加入

开发者先从自己的仓库开始：`<owner>/<lib>-m`，包 `<owner>.mwrap.<lib>`，按规范的仓库布局、README、sheet 与 CI
（[skill `mwrap-new-wrapper`](../../.agents/skills/mwrap-new-wrapper/SKILL.md) 可以让 AI 完成）。它独立维护，也可以直接提交到 mcpp-index。
集合收下面这些库。star 数只是评审的参考，从不做检查。

- **不复杂的**（`compat.<lib>` 之上的模块单元、宏映射和小适配源码；需要一处小的上游兼容修复时，补丁放在
  `modules/<lib>/patches/` 并挂到依赖边上）：在本仓库写成内置库（`tools/new_lib.py builtin`），或把已有的封装，
  无论是组织的还是个人的 `<owner>.mwrap.<lib>`，迁进来（`tools/migrate_repo.py`：模块名改为 `mcpplibs.mwrap.<lib>`，此后由集合维护，
  原仓库和它已发布的包不动）。
- **复杂的**（实现无法用 compat 描述符表达，或只能写成[超过 2000 行](#compat-描述符)的：`build.mcpp` 生成、构建期工具或插件、改变行为的 port 或补丁集、依赖随目标平台不同，
  或者规模与 feature 矩阵会主导 CI）：默认保持独立仓库 `mcpplibs/<lib>-m`，在那里维护，不内置。集合**列出**它（README 表格、sheet），而且仓库属于组织时**转发**它：
  一个 feature `<lib>`，内容只有 `[feature-deps.<lib>]`（钉住名单里的那个发布）和 umbrella 的重导出。每个这样的仓库提供自己的 sheet
  （`docs/skill.md`），用 `mcpp info <包> --agent-skill-doc` 查看。开发者自己的 `<owner>/<lib>-m` 只列出：集合只锁定组织维护的仓库的版本。

知名：上游约 1000 star，或有等量的知名度（不在 GitHub 上的老牌基础设施项目：被 Debian、vcpkg、Conan、Homebrew 收录，是知名项目的依赖）；
或者开发者自己维护的 `-m` 仓库约 100 star，而上游当前只有头文件、不支持模块。上游已经提供 C++ 模块的，直接添加到 mcpp-index
（像索引里的 `fmtlib.fmt`、`nlohmann.json`），不走 mwrap。是基础设施（压缩、哈希与加密、解析与序列化、数据库、网络、文本与编码、
图像与音频编解码、内存与并发、数学与几何、脚本、系统、机器学习与大模型基础设施、分词与向量检索、智能体协议），不是应用；仍在维护，许可证与 Apache-2.0 的封装兼容。上游已归档但仍被广泛使用的库也可以收录（gumbo、oniguruma）：集合只维护模块封装、停在最后一个发布版本上，不接手上游的后续开发。

怎样添加：先开 issue（"添加库"表单），再提关闭它的 PR，一个 PR 一个库。作者至少人工审核一次全部内容，无论谁写的，在本地运行测试，
并留言说明；PR 模板列出这条留言要确认的事项。用 agent 时，agent 负责准备 PR 并告诉作者要审核什么，审核和留言是作者的事。内置库的提交者是该库的准维护者；成为维护者要经过[申请](maintainers.md#申请)。

同一个清单里既有集合、又有被列出的库的 `mcpplibs.mwrap.<lib>` 包时，两个键里要有一个加引号（`"mcpplibs.mwrap" = { ... }`），
因为 TOML 不能让同一个名字既是值又是表；其余情况都不加引号。

上游自己的贡献政策（有些上游拒绝用 AI 做的贡献）约束的是向那个上游提交的内容；它不约束封装——封装保留上游的许可证和声明、不改上游代码——
也不属于收录判断的一部分。mwrap 欢迎 agent 和人协作处理 issue 和 PR，只要求由人确认并验收结果（见[贡献](contributing.md#谁做的谁验收)）。

## 简单的官方仓库已迁入

组织下不复杂的封装按各自的发布 tag 迁进了本仓库（28 个），个人试点 `Sunrisepeak/sqlite3-m` 一起迁入；A 档低复杂度的
封装（`cgltf`、`meshoptimizer`、`manifold`、`basis_universal`、`md4c`、`acl`）随后按上面的复杂度规则迁入，
剩余 14 个 B、C 档封装保持独立仓库。每个内置库都记有 `migrated-from = "<repo>@<tag>"`。迁入之后：

- 迁走的仓库归档（只读），已发布的包 `mcpplibs.mwrap.<lib>` 留在 mcpp-index，按原有版本照常可装；
- 这些封装此后在本仓库维护，通过集合交付给使用者；
- 一个程序不能同时链接集合的 `mcpplibs.mwrap.<lib>` 和同名的旧包：同名的两个模块会被拒绝。程序从旧包换到集合的
  feature 要一步换完。

## compat 描述符

内置库运行在 `compat.<lib>` 上，它是索引里的一个包。集合需要的 compat 包的描述符（feature 的 `[feature-deps]`、测试工程和模板
用到的，以及这些描述符依赖的）写在本仓库的 [`mcpp/index/pkgs/compat/<名>.lua`](../../mcpp/index/README.md)，mcpp-index 在
`pkgs/mwrap-compat/` 下提供它们的一份拷贝。

- **一个身份。** 包在任何地方都是 `compat.<名>`：不加前缀，也没有集合自己的命名空间。同一个库有两个身份，会让一个程序里
  出现两份实现。
- **在这里写。** 这些包的问题和 PR 都提到本仓库；mcpp-index 里的拷贝不手改（它的 `tools/mwrap-compat/SYNC.toml` 记录目录的哈希，那边有 lint 守着）。
  通常改动先到这里，随下一个 mwrap 版本进入 mcpp-index；仓库管理员在特殊情况下可以直接改那边的拷贝，之后同样的改动也要
  做到这里（[贡献](contributing.md#把-mwrap-新版本提交到-mcpp-index)）。
- **没有自动更新。** 这里的描述符不带 `extensions.autoupdate`：版本随集合的锁定版本手动移动，mcpp-index 里没有东西会改它。
  所以从 mcpp-index 接管一个包，意味着放弃它的更新机器人，逐个包决定。
- **闭合。** 本仓库的测试把 `compat` 重定向到 `mcpp/index`（`[indices]`），测的就是发布出去的描述符。重定向会遮住整个命名空间，
  所以工程解析到的所有包都要在那里；`tools/compat_index.py check` 管着这一点。
- **短。** 一个描述符最多 2000 行（`tools/compat_index.py check`）：它写的是一个库怎样构建。上游归档里缺的一两个文件（如 `config.h`）
  写在里面；生成器写出的长代码（Bison、协议扫描器、汇编表）提交到这个库自己的仓库 `mcpplibs/<lib>-m`，放在 `generated/`，和生成它的
  工具在一起，描述符指向那个仓库的发布归档。上限之前写成的几个列在工具里（`OVER_LIMIT`），只许变短。
- **有测试。** 在这里新写的描述符有头文件测试（`modules/<lib>/tests/compat/`）；从 mcpp-index 接管的
  （`mcpp/index/owned.toml`）可以没有。

## 给 agent 用

集合以 [skill.md](../skill.md) 回答 `mcpp info mcpplibs.mwrap --agent-skill-doc`（`[package] agent_skill_doc`，
mcpp 2026.12.6.1 及以后）。一个包只有一份 sheet，所以它是入口，而不是每个库一页：怎么开 feature、封装是什么样子、
feature 列表（由 `tools/gen_readme.py` 按名单和清单写出），以及各库的页面（`modules/<lib>/README.md`）、测试和
template 在哪里。独立仓库库自己的 sheet 在它的仓库里。sheet、README 里的提示词和贡献提示词在两种语言里都用英文。

## 版本

集合有自己的版本号，与任何上游版本无关。每个版本锁定一份名单：每个内置库的上游版本，以及每个独立仓库 feature 依赖的包的发布（`[feature-deps.<lib>]`，即目录的 `version`）。
某个发布 tag 处的 `catalog.toml` 就是这份名单。两次发布之间收录的库随下一次发布。版本号与 mcpp 一样是日历版本
`YYYY.M.D.N`：发布当天的日期加当天的序号，不补零（`2026.12.12.1`，同一天第二次发布是 `2026.12.12.2`）。
固定节奏，发版前冻结，每个库在 Linux、macOS、Windows 上通过。提议：冻结时不通过的库保持上一版的锁定；
安全修复可以不等周期。

独立仓库的库保有它自己仓库的版本（跟随上游，封装修订加第四位）。集合锁定的是 feature 钉住的那一个：程序依赖某个版本的
`mcpplibs.mwrap`，每次得到的每个独立包的发布都相同；要更新的发布，换更新的集合，或者直接依赖这个包。独立仓库发了新版，
就提一个 PR 把钉住的版本移过去（`mcpp.toml` 和目录的 `version`，`tools/check_repo.py` 检查两者相等），随集合的下一次发布一起发出。
独立库的 feature 由 CI 在每个平台上解析（`tools/test_module.py <lib>`）；在这里保留测试工程的库（slint、llamacpp）还会构建并运行；
库本身由它自己仓库的 CI 测试。

### 程序拿到的是哪个上游版本

`import` 不写版本号。版本由依赖图决定，一个程序里每个库只有一份，集合的某个版本用它钉住的版本把选择固定下来。
上游有长期支持（LTS）线的，集合钉住这条线上最新的发布：OpenSSL 是 3.5.x（LTS，支持到 2030 年 4 月），不是 4.x。
需要其他版本的程序在根上覆盖这个包，此后这一组合由它自己负责，集合不测试（集合的键要加引号，两行才能同时被 TOML 接受）：

```toml
[dependencies]
"mcpplibs.mwrap"       = { version = "2026.12.28.1", features = ["openssl"] }
mcpplibs.mwrap.openssl = { version = "4.1.1", override = true }
```

精确版本只写在 `[feature-deps]` 里。包对共享库的依赖（`compat.libpng` 依赖的 `compat.zlib`，gRPC 依赖的 `compat.openssl`）
写范围：`^1.3.2`，需要留在 LTS 线上时写 `~3.5.9`。mcpp 认为同一个包的两个不同精确版本无法调和，而描述符被集合的每个发布版本读取，
所以在那里写精确版本，会让钉着其他版本的发布版本解析失败。

### 没有 tag 的上游

没有 tag 或 release 的上游，固定到上游自己地址上的提交归档，版本取该提交的日期 `YYYY.M.D`（同一天的第二个提交写 `YYYY.M.D.N`）。
描述符的 `url` 只写一个字符串，即上游自己的归档：不指向 fork 或个人地址，也不写 `{ GLOBAL, CN }` 表——CN 镜像（gitcode `mcpp-res`）由维护者不定期添加，
开发者不用管。集合里没有任何描述符带 `extensions.autoupdate`：版本钉死后，由人跟着集合一起手动升级。上游连归档都不提供的（少见），在加库 issue 里说明，由仓库维护者决定。

## 状态

| 状态 | 位置 | 含义 |
|---|---|---|
| 候选 | 本仓库，`status = "candidate"` | 在这里测试，尚未决定收录；发版时拒绝 |
| 已认证 | 某次发布的名单 | 随该次发布 |

经评审合入的 PR 加入的库即为已认证；`candidate` 用于需要先在这里测试、再做决定的库。

## 角色

| 角色 | 负责 | 记录在 |
|---|---|---|
| 仓库维护者 | 规范、工具、CI、收录裁定、发布；没有其他维护者的库 | [maintainers.md](maintainers.md) |
| 提交者 | 一个 PR，以及作者对它的确认 | 该 PR |
| 准维护者 | 一个内置库，从库加入的那天起（默认是提交者） | 名单中该库的 `associate-maintainers` |
| 维护者 | 一个内置库，并负责评审对它的改动；经申请获得 | 名单中该库的 `maintainers` |
| 独立仓库维护者 | 一个独立仓库 | 该仓库 |
| 上游 | 库本身 | 名单中的名称、版本、主页和上游记录；只是标识，不代表上游背书 |
