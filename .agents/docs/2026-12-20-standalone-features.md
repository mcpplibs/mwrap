# 独立 `-m` 仓库以 feature 引入 mwrap

> 日期：2026-12-20
> 状态：已实施（单 PR）
> 范围：`mcpplibs/<lib>-m` 的 13 个独立仓库（openssl、libjpeg_turbo、opencv、ffmpeg、nanobind、protobuf、grpc、boost、
> jolt、sdl3、slint、onnxruntime、llamacpp）成为 mwrap 的 feature。取代 `2026-12-06-mwrap-design.md` 的
> 「不再把独立仓库接成 feature，只列出」。
> 不变：独立仓库的原则（有一定复杂度的封装不内置，在自己的 `-m` 仓库维护）。

## 1. 决定

- **原则不变**：封装复杂（`build.mcpp`、构建期工具、补丁集、依赖随平台不同、会主导 CI 的矩阵）的库留在 `mcpplibs/<lib>-m`，不进 `modules/<lib>/src`，不内置。
- **mwrap 侧只做依赖转发**：feature `<lib> = []`，`[feature-deps.<lib>]` 把 `mcpplibs.mwrap.<lib>` 钉在一个发布（数字版本；
  非数字版本如 llama.cpp 的 `b10069.2` 用仓库的 `mwrap-<version>` tag，以 `git` 写）。umbrella 照常重导出
  （`#ifdef MCPP_FEATURE_<LIB> export import mcpplibs.mwrap.<lib>;`）。
- **版本随 mwrap 版本锁定**：目录（`catalog.toml`）里每个独立库的 `version` 就是该版本集合锁定的发布，
  `tools/check_repo.py` 检查它与 `[feature-deps]` 相等。独立仓库发新版，就提一个 PR 移动钉住的版本，随集合的下一次发布发出
  （原设计待定项 5「接受滞后还是定期同步」：接受滞后，人工移动）。
- **`modules/<lib>/` 只放一个 README**：库是什么、包、仓库、使用 feature 要知道的（缺的平台、许可证）；不写版本号
  （钉住的版本只有一处）。`tests/` 可选，只有 slint、llamacpp 保留（它们构建程序）。
- **只收录 `mcpplibs` 组织的仓库**：开发者自己的 `<owner>/<lib>-m` 仍只列出（目录条目，没有 feature、没有 `modules/<lib>/`），
  因为集合只锁定组织维护的仓库的版本。目前目录里没有这样的条目。

## 2. 工具

| 工具 | 改动 |
|---|---|
| `check_repo.py` | 独立库：目录只能有 `README.md`（和可选的 `tests/`），README 要写包、仓库、feature、模块和每个子 feature，不写版本、不留 TODO；子 feature 只能是 `{ implies, forward }`，且不再有自己的 `[feature-deps]`；全 feature 测试把独立库的子 feature 一并排除；组织的独立库必须有目录、feature 和钉住的版本；个人仓库不能有目录；`version` 对组织的独立库必填 |
| `test_module.py` | 没有 `tests/mcpp.toml` 的独立库：建一个依赖 mwrap（路径）并打开该 feature 和它全部子 feature 的消费者工程，`mcpp resolve`，找出名不对应发布的钉子和转发到包里没有的 feature（mcpp 只给 warning，这里算失败）；有测试工程的独立库（slint、llamacpp）也先做这一步；`NOT_ON` 跳过该平台没有的包（grpc 的包没有 Windows 条目） |
| `new_lib.py standalone` | 写 README（带 TODO，`check_repo` 拒绝没补完的）、feature 和钉子，`--sub-feature <name>` 写子 feature，不再写会失败的测试存根；个人仓库拒绝 |
| `gen_readme.py` | feature 列链接到 `modules/<lib>/README.md`；sheet 里分出「独立 feature」和「只列出」 |
| `select_modules.py` | 不改：README 或钉子变化选中该库，矩阵里的 `test_module.py` 走解析 |

## 3. 包自己的 feature、reexport（实测）

- **直接 import**：打开 feature 后，程序可以直接 `import mcpplibs.mwrap.<lib>;`（只开 `libjpeg_turbo` 的程序实测，不经 umbrella、不需要 `reexport`），
  也可以经 `import mcpplibs.mwrap;`。
- **`reexport` 只管构建规则**：protobuf 的 `codegen` 把 `protogen` 交给使用方的 `build.mcpp`。钉子边不写 `reexport`：使用方的
  `import protogen;` 报 `no build dependency provides it`；写 `reexport = true`：生成 `addressbook.pb`，往返序列化通过。grpc 的 `grpcgen`、slint 的规则
  同形，也写了（构建这两条未实测）。
- **包自己的 feature**：沿用内置库子 feature 的语义，镜像成 `<lib>-<name> = { implies = ["<lib>"], forward = ["mcpplibs.mwrap.<lib>/<name>"] }`，
  钉子仍只有 `[feature-deps.<lib>]` 一份（实测：打开 `protobuf-gzip` 后依赖里出现 `compat.zlib`）。使用方不能在 feature 列表里写 `dep/feature`（只给 warning，不生效）；
  自己再依赖一份包可以合并，但版本不同时被判为 `irreconcilable versions`（锁不会被悄悄绕开），要写版本号、`"mcpplibs.mwrap"` 要加引号。
- **镜像范围**：opencv 的模块与编解码器（21 个）、protobuf 的 3 个、grpc 的 `codegen`。不镜像：llamacpp 的后端（`backend-metal` 在别的平台上 mcpp 解析时 build.mcpp 就中止；
  vulkan 随平台与硬件）、opencv 的平台后端与 `simd`/`unifont`、`dnn-onnxruntime`（它要的 onnxruntime 与集合锁定的 `onnxruntime` 版本不同，同时打开报
  `irreconcilable versions`）、nanobind 的 `tests`、boost 的 120 个。
- **校验**：转发到包里没有的 feature，mcpp 只给 warning、退出码 0；`test_module.py` 把这条 warning 当失败，`check_repo` 检查子 feature 的形式和 README 是否写出它们。
- **已知冲突**：`grpc` 与 `c_ares` 同时打开，`compat.c-ares` 报 `irreconcilable versions`（grpc-m 钉 1.34.5，集合的 `c_ares` 是 1.34.9）；要 grpc-m 发一个修订，README 写明。

## 4. 取舍

- **不在 CI 构建这 11 个库**：opencv、ffmpeg、boost、grpc 的构建会主导矩阵；它们的仓库自己的 CI 构建并测试。mwrap 侧保证的是：钉子指向索引里存在的发布，
  在每个平台上能解析，且 13 个 feature 同时打开能解析；umbrella 与一个独立 feature 一起构建过（libjpeg_turbo）。
- **`<lib>` 只带包的默认 feature**：包自己的 feature 按第 3 节的规则镜像成子 feature，不镜像的（平台后端、调优、版本对不上的、boost 的一族）依赖包本身打开。
- **全部 feature 打开的测试（`tests/all-features`）仍不含独立库**：它们的构建太大。

## 5. 未包含（另行）

- `spec/`（与 mcpp-index 的 `docs/` 逐字节相同）里还写着集合「不接成 feature」：要在 mcpp-index 的 `docs/mwrap.md`（及 zh）改，
  再同步到这里；本 PR 不动。
- mcpp-index 里 `mcpplibs.mwrap.mwrap` 的发布：随下一次集合发版。
