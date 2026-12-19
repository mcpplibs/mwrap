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
| `check_repo.py` | 独立库：目录只能有 `README.md`（和可选的 `tests/`），README 要写包、仓库、feature、模块，不写版本、不留 TODO；组织的独立库必须有目录、feature 和钉住的版本；个人仓库不能有目录；`version` 对组织的独立库必填 |
| `test_module.py` | 没有 `tests/mcpp.toml` 的独立库：建一个依赖 mwrap（路径）并打开该 feature 的消费者工程，`mcpp resolve`，找出名不对应发布的钉子；`NOT_ON` 跳过该平台没有的包（grpc 的包没有 Windows 条目） |
| `new_lib.py standalone` | 写 README（带 TODO，`check_repo` 拒绝没补完的）、feature 和钉子，不再写会失败的测试存根；个人仓库拒绝 |
| `gen_readme.py` | feature 列链接到 `modules/<lib>/README.md`；sheet 里分出「独立 feature」和「只列出」 |
| `select_modules.py` | 不改：README 或钉子变化选中该库，矩阵里的 `test_module.py` 走解析 |

## 3. 取舍

- **不在 CI 构建这 11 个库**：opencv、ffmpeg、boost、grpc 的构建会主导矩阵；它们的仓库自己的 CI 构建并测试。mwrap 侧保证的是：钉子指向索引里存在的发布，
  在每个平台上能解析，且 13 个 feature 同时打开能解析；umbrella 与一个独立 feature 一起构建过（libjpeg_turbo）。
- **feature 只带包的默认 feature**：包自己的 feature（opencv 的各模块、protobuf 的 `gzip`/`upb`/`codegen`、boost 的各库）依赖这个包本身打开。
  这与 slint、llamacpp 一致，不在 mwrap 里重复声明。
- **全部 feature 打开的测试（`tests/all-features`）仍不含独立库**：它们的构建太大。

## 4. 未包含（另行）

- `spec/`（与 mcpp-index 的 `docs/` 逐字节相同）里还写着集合「不接成 feature」：要在 mcpp-index 的 `docs/mwrap.md`（及 zh）改，
  再同步到这里；本 PR 不动。
- mcpp-index 里 `mcpplibs.mwrap.mwrap` 的发布：随下一次集合发版。
