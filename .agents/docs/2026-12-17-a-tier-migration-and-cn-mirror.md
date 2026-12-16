# A 档库迁入 mwrap 与 CN 镜像覆盖方案

> 日期：2026-12-17
> 状态：方案
> 范围：A 档 6 个库（`cgltf`、`meshoptimizer`、`manifold`、`basis_universal`、`md4c`、`acl`）从
> `mcpplibs/<lib>-m` 迁为 `mcpplibs.mwrap` 内置库；以及 A 档 compat 与 mwrap 既有 compat 缺口的 CN
> 镜像覆盖（作为维护者资源维护单独执行，不是普通加库流程的条件）。
> 不在范围：B 档（`jolt`、`sdl3`、`libjpeg_turbo`、`onnxruntime`、`nanobind`）与 C 档（`opencv`、
> `ffmpeg`、`boost`、`grpc`、`protobuf`、`slint`、`llamacpp`、`openssl`、`recastnavigation`）保持独立
> `-m` 仓库，不改变其 `kind` 与来源。
> 标注约定：未标注的条目为确定设计；标【待验证】的是依赖 mcpp 引擎、mcpp-index lint 或 gitany 行为、
> 需在实施时实测的项。统计时点为 2026-12-17。

## 1. 判据与目标形态

### 1.1 内置库判据

低复杂度、可内置的封装满足全部条件：

- 实现由 `compat.<lib>` 描述符表达：上游 release 归档、`sources` globs、`include_dirs`、
  `cxxflags`/`defines`、必要的 `generated_files`；不含外部构建系统、构建期工具/插件
  （无 protoc、slint-compiler、NASM、Configure/CMake 流水线）。
- wrapper 只有模块单元、宏映射和少量适配代码；无总包 `build.mcpp`，无 `build-dependencies`，
  无按平台切换的大量源文件矩阵。
- 补丁不进入 compat 的 `install()`，而用 mcpp 的依赖边 `patches` 机制，补丁文件放在模块库侧目录
  `modules/<lib>/patches/`（见 2.6）。
- 测试由 `compat.gtest` 改写为 `mcpplibs.mtest`，体量不主导集合 CI。

B 档与 C 档均保持独立 `-m`：

- B 档：封装薄或中等，但有编译量/平台矩阵/构建脚本/复杂 compat 依赖等独立维护理由：
  `jolt`、`sdl3`、`libjpeg_turbo`、`onnxruntime`、`nanobind`。
- C 档：明显高复杂度：`opencv`、`ffmpeg`、`boost`、`grpc`、`protobuf`、`slint`、`llamacpp`、
  `openssl`、`recastnavigation`。

### 1.2 迁入后的统一形态

- 实现：新增或扩展现有 `compat.<lib>`，描述符写在 `mcpp/index/pkgs/compat/<lib>.lua`（mwrap 为源头，
  随 mwrap 版本同步到 mcpp-index 的 `pkgs/mwrap-compat/`）。
- 封装：`modules/<lib>/src/*.cppm`（按需加 `*.cpp` 适配 TU）、`include/mwrap/<lib>/`（仅需要的宏头）、
  `modules/<lib>/patches/`（仅需的依赖补丁）、`modules/<lib>/tests/`、`templates/<lib>/`、
  `upstreams/<lib>/upstream.toml`、`surface.toml`、`modules/<lib>/README.md`。
- 清单：`mcpp.toml` 增加 feature `sources` 与 `[feature-deps.<lib>]`；`catalog.toml` 的 `kind` 改为
  `builtin`，记录 `migrated-from = "mcpplibs/<lib>-m@<tag>"`、`upstream` 版本、
  maintainers/associate-maintainers。
- 旧独立仓库合入后归档；旧 `mcpplibs.mwrap.<lib>` 包描述符与已发布版本不变，仍可安装。程序不能同时
  链接旧独立包与集合的同名模块，需一步切换（沿用 design 6.6）。
- 普通迁移 PR 的 compat 描述符按现有贡献规则写 `url` 单个上游字符串，不写 `{ GLOBAL, CN }` 表；
  CN 镜像由维护者按第 4 节另行维护。

## 2. A 档逐库迁移设计

公共步骤（每个库一个 PR，见第 5 节）：

1. 在 `mcpp/index/pkgs/compat/` 写新描述符，或接管已有 compat（`tools/compat_index.py adopt` 与所有权转移）。
2. 迁移模块单元、`surface.toml`、测试（gtest → mtest）、模板与上游记录；运行导出审计与 CI。
3. CN 镜像覆盖不在本 PR 内作为门禁；由维护者在第 4 节的维护任务中上传归档并更新描述符。

### 2.1 cgltf

- 上游归档：`https://github.com/jkuhlmann/cgltf/archive/refs/tags/v1.15.tar.gz`
  sha256 `84e352092e5cd6aab7f66de62ddb66beb5e6f18d412ca9d12950d7a55bfef25a`。
- 新 `compat.cgltf@1.15`：
  - `include_dirs = { "*" }`，`c_standard = "c99"`。
  - `generated_files` 生成一个实现 TU `mcpp_generated/cgltf_impl.c`，内容为
    `#define CGLTF_IMPLEMENTATION`、`#define CGLTF_WRITE_IMPLEMENTATION`、`#include <cgltf_write.h>`；
    `sources = { "mcpp_generated/cgltf_impl.c" }`；`targets = { ["cgltf"] = { kind = "lib" } }`。
  - 实现只存在一份；README 写明消费者不得再定义 `CGLTF_IMPLEMENTATION`（同 `compat.stb` 约束）。
- 模块：`modules/cgltf/src/cgltf.cppm`、`write.cppm`（213 个上游名原样导出）；
  `modules/cgltf/surface.toml`；测试 `gltf_test.cpp`、`header_mix_test.cpp` 改 mtest；模板
  `templates/cgltf`；`upstreams/cgltf/upstream.toml`（`provider = "compat.cgltf@1.15"`、README/LICENCE）；
  许可证部署沿用 cgltf-m（cgltf MIT 与内嵌 jsmn 声明）。

### 2.2 meshoptimizer

- 上游归档：`https://github.com/zeux/meshoptimizer/archive/refs/tags/v1.3.tar.gz`
  sha256 `ca4f47d451201593904b9e3067fa54b65db94bc34ab5173864950862b748a145`。
- 新 `compat.meshoptimizer@1.3`：
  - `include_dirs = { "*/src" }`；`sources = { "*/src/*.cpp" }`（21 个 `.cpp`）；
    `cxxflags = { "-ffp-contract=off", "-fno-fast-math" }`；
    `targets = { ["meshoptimizer"] = { kind = "lib" } }`。
- 模块：`meshoptimizer.cppm`、`macros.cppm`；测试 `mesh_test.cpp`、`header_mix_test.cpp`、`macros.cpp`
  改 mtest；模板 `templates/meshoptimizer`；上游源码不进入 mwrap 仓库。

### 2.3 manifold

- 上游归档：`https://github.com/elalish/manifold/archive/refs/tags/v3.5.5.tar.gz`
  sha256 `e4542acaa8852e7151928a78f908711bf30f4da5132c0f735f1ba739997e19d1`。
- 新 `compat.manifold@3.5.5`：
  - `include_dirs = { "*/include" }`；`sources = { "*/src/*.cpp" }`（18 个 `.cpp`）；
    `cxxflags = { "-DMANIFOLD_PAR=-1", "-ffp-contract=off" }`（单线程可复现结果；不启用需要
    Clipper2 的 CrossSection，与现有 wrapper 一致）；`targets = { ["manifold"] = { kind = "lib" } }`。
- 模块：`manifold.cppm`；测试 `solid_test.cpp`、`header_mix_test.cpp` 改 mtest；模板
  `templates/manifold`；上游源码不进入 mwrap 仓库。

### 2.4 basis_universal

- 上游归档：`https://github.com/BinomialLLC/basis_universal/archive/refs/tags/v2_50.tar.gz`
  sha256 `216e49e1f4213d4bfa4afaa07527e16bac28533dddd444197d3aa19230ac130c`。
- 新 `compat.basis_universal@2.50`：
  - 混合 C/C++ 源：按现有 compat 描述符的先例用 `language = "c++23"` + `c_standard = "c99"`
    （如 `compat.eui-neo`、`compat.catch2`、`compat.sdl3`；以实际编译验证为准，【待验证】）。
  - `include_dirs = { "*" }`；`sources = { "*/transcoder/basisu_transcoder.cpp", "*/zstd/zstddeclib.c" }`；
    `cxxflags = { "-ffp-contract=off" }`；`defines`/feature 处理
    `BASISD_SUPPORT_ASTC_HIGHER_OPAQUE_QUALITY=1`；`targets = { ["basis_universal"] = { kind = "lib" } }`。
- 模块：`basis_universal.cppm`（约 39 KB 导出面）；测试 `ktx2_test.cpp`、`header_mix_test.cpp`
  与 `tests/data/*.ktx2` 测试数据迁入；模板 `templates/basis_universal`。

### 2.5 md4c

- 现状：独立仓库依赖既有 `compat.md4c@0.5.3`（核心 `md4c.c`），自己 vendor 了 `md4c-html.c`、
  `entity.c` 两个文件。`compat.md4c` 在 mcpp-index 的 `pkgs/compat/md4c.lua`，不在 mwrap 的 55 个
  compat 内。
- 方案：
  1. 把 `compat.md4c` 转给 mwrap：mcpp-index `pkgs/compat/md4c.lua` → `pkgs/mwrap-compat/md4c.lua`，
     去掉 `autoupdate`；`tools/compat_index.py adopt md4c --index <checkout>`，加入
     `mcpp/index/owned.toml`。
  2. 在 `compat.md4c@0.5.3` 中增加可选 feature `html`：
     `features.html.sources = { "*/src/md4c-html.c", "*/src/entity.c" }`；默认不开，保持基础包
     ABI/行为不变；`include_dirs` 仍为 `{ "*/src" }`。
  3. mwrap 根 feature `md4c` 的 `[feature-deps.md4c]` 写
     `compat.md4c = { version = "0.5.3", features = ["html"] }`（现有 `protobuf` 的 gzip/upb 写法为先例）。
  4. 修改已发布 0.5.3 的 recipe：按 mcpp-index update guard 的要求决定是否递增 `revision` 并写编号注释
     （以 mcpp-index lint 为准，【待验证】）。
- 模块：`md4c.cppm`、`html.cppm`、`macros.cppm`；测试 `parse_test.cpp`、`html_test.cpp`、
  `header_mix_test.cpp`、`macros.cpp` 改 mtest；模板 `templates/md4c`。

### 2.6 acl

- 上游两个归档：
  - ACL：`https://github.com/nfrechette/acl/archive/refs/tags/v2.1.0.tar.gz`
    sha256 `0ac8473cd30eb768bae1ef58558e3088242d6fef81f727ce7b5ff5af9be74fce`。
  - RTM：`https://github.com/nfrechette/rtm/archive/refs/tags/v2.2.0.tar.gz`
    sha256 `e627c46de1895b78eee63612ce4e5ade3af28e040edab6ec6f6521366b4e8b9b`。
- 两个 header-only（Form B）compat，一个描述符只对应一个归档：
  - `compat.rtm@2.2.0`：`include_dirs = { "*/includes" }`；`generated_files` 生成一个 trivial anchor
    `.c`，`sources = { "mcpp_generated/rtm_anchor.c" }`；`targets = { ["rtm"] = { kind = "lib" } }`。
  - `compat.acl@2.1.0`：`deps = { ["compat.rtm"] = "2.2.0" }`；`include_dirs = { "*/includes" }`；
    同样用 anchor `.c` + `kind = "lib"`。
- flags：`-DRTM_NO_INTRINSICS -DACL_NO_INTRINSICS -ffp-contract=off -fno-fast-math
  -Wno-missing-template-arg-list-after-template-kw -Wno-deprecated-declarations`。
  `RTM_NO_INTRINSICS` / `ACL_NO_INTRINSICS` 放进 compat 的接口 `defines`（作用到模块 TU 与包含裸头的
  消费者 TU）；浮点 flags 放进 mwrap feature 的 `flags`；头文件混合测试覆盖。【待验证】
- **唯一的 1 行补丁**（`variable_bit_rates.h` 中 `struct` 前的 `[[deprecated]]` 位置，clang 19+ 报错，
  上游 develop 已有 commit `0b06bd1cfec58592dabf6b08454fc59b0863ac71`）使用 mcpp 的依赖边
  `patches` 机制，不放进 compat 的 `install()`：
  - 补丁文件：`modules/acl/patches/0001-move-deprecated-attribute.patch`（保持上游 git format-patch
    的路径，相对上游仓库根，`a/includes/acl/core/variable_bit_rates.h`）。
  - 根 `mcpp.toml`：

    ```toml
    [features]
    acl = { sources = ["modules/acl/src/*.cppm"] }

    [feature-deps.acl]
    compat.acl = { version = "2.1.0",
                   patches = ["modules/acl/patches/0001-move-deprecated-attribute.patch"],
                   patch_root = "acl-2.1.0" }
    ```

  - `patch_root = "acl-2.1.0"` 指向 inline compat 版本目录内解压出的上游顶层目录；具体目录名以构建验证
    为准，若归档顶层不同则相应调整或按包根重写补丁路径。
  - mcpp 的 `patches` 是依赖边机制（mcpp 2026.11+）：补丁相对声明它的清单，作用于已校验的源码，
    结果为带独立身份和缓存的 variant；对已发布的 mwrap 包，补丁文件随 mwrap 发布归档分发，路径按清单
    所在包解析。实施时验证发布后的消费者构建路径【待验证】。
  - 补丁依赖（`compat.acl` 的 patched variant）在同一个程序内不能与未打补丁的 `compat.acl` 共存
    （mcpp 的 variant 规则）；`modules/acl/README.md` 说明通过 feature `acl` 使用时自动获得 patched
    variant。compat 头文件测试 `modules/acl/tests/compat/mcpp.toml` 在自身的 dependency edge 上声明
    同一补丁文件（相对路径指向 `modules/acl/patches/`，字节相同即同一 variant），以免测试未打补丁版本。
- 模块：`acl.cppm` 迁入；测试 `clip_test.cpp` 改 mtest；模板 `templates/acl`。

## 3. 规范、规则与工具同步

### 3.1 文档 / 规则

| 文件 | 修改 |
|---|---|
| `docs/collection.md`、`docs/zh/collection.md` | 用 1.1 的阈值式判据替换“出现即复杂”清单；说明内置库可带小适配 TU、`include/mwrap/<lib>/` 和依赖边补丁；加入 A 档迁入与“独立→内置”流程；B/C 保持独立。不改普通贡献者的 compat `url` 单字符串规则 |
| `docs/contributing.md`、`docs/zh/contributing.md` | 内置库流程补 `.cpp` 适配 TU、依赖边 `patches`/`patch_root`、`surface.toml` 对 compat 生成头的处理；已有封装迁移覆盖 vendor/port/补丁；测试统一 mtest |
| `docs/maintainers.md`、`docs/zh/maintainers.md` | 增加维护者 CN 镜像维护职责与 gitany 流程（第 4 节），与普通加库流程分开 |
| `.agents/skills/mwrap-add-library/SKILL.md`、`mwrap-new-wrapper/SKILL.md` | Kind 判定改为阈值判断；内置库 scaffold 支持适配源/补丁；加 A 档晋升步骤；明确 CN 镜像不是加库 PR 的门禁 |
| `docs/skill.md`、`README.md`、`README.zh.md` | 由 `tools/gen_readme.py` 刷新数量（预期 40 builtin / 14 standalone / 42 features，以最终 catalog 为准）与文案；`gen_readme.py` 的 “complex ones” 措辞相应调整 |
| `catalog.toml` | 6 个库 `kind = "builtin"`，补 `migrated-from`、`upstream`、maintainers/associate-maintainers |
| `.agents/docs/2026-12-06-mwrap-design.md` §4/§6.5、`.agents/docs/2026-12-12-mwrap-mcpp-index-compat-design.md` §2/§6.1 | 历史文档不重写；在相关处指向本文件作为判据修订；compat 规则明确为允许上游归档 + source globs + generated_files，禁止 build.mcpp/补丁流水线/再生成管线；补丁走依赖边机制 |
| `mcpp-index/docs/cn-mirror.md`（mcpp-index 仓库，单独 PR） | 补充 gitany 的 gitcode 流程（repo create、mirror plan、verify、dry-run、重试与幂等），保留无权限时的纯字符串 fallback |
| `spec/mwrap.md`、`spec/zh/mwrap.md` | 不改（集合判据不在规范；如后续需要修改，必须与 mcpp-index `docs/mwrap.md` 逐字节同步并通过 `tools/check_spec_sync.py`） |

### 3.2 工具与 CI

- `tools/migrate_repo.py`：增加 A 档晋升路径：读取旧仓库 `mcpp.toml`、`upstream/documents.json`、
  `patches/`、`port/`、测试与模板；生成 `compat.<lib>` 描述符草案（归档 URL/sha256、source globs、
  flags）；迁移 `.cppm`/适配 `.cpp` 到 `modules/<lib>/src/`，头文件到 `include/mwrap/<lib>/`，
  补丁到 `modules/<lib>/patches/` 并在 feature-deps 写入 `patches`/`patch_root`；把旧
  `surface.json`/自定义审计工具转为 `surface.toml`；报告需人工处理的 gtest→mtest。
- `tools/new_lib.py`：builtin scaffold 支持 `--source-file`（`.cpp`）、`--include-header`、
  `--patch`（生成 feature-deps 的 `patches` 字段与目录）；帮助文本中 standalone 描述改为 B/C 档保持独立。
- `tools/check_repo.py`：允许 feature-deps 依赖条目带 `patches`/`patch_root`，校验补丁文件在
  `modules/<lib>/patches/` 且相对路径可解析；内置 feature 的 `.cpp` sources 合法；拒绝总包
  `build.mcpp`；检查 `migrated-from` 库的 `upstreams/<lib>/upstream.toml` provider、`surface.toml`。
- `tools/compat_index.py`：`adopt md4c`；`check` 覆盖新 compat（含 `compat.rtm` 依赖闭包和头文件测试）；
  `sync` 把 A 档 compat 与后续 CN 表镜像到 mcpp-index `pkgs/mwrap-compat/`；解析 manifest 时兼容带
  `patches`/`patch_root` 的 feature-deps 条目。
- `tools/surface.py` / `tools/check_exports.py`：配置 6 个库的 `surface.toml`；核对 compat 生成的
  include/defines（basis 的 ASTC define、acl 的接口 defines）能被审计读到。
- `tools/cn_mirror.py` + `tools/tests/`：第 4 节的维护者工具与单测。
- `tools/select_modules.py`、`.github/workflows/ci.yml`、`tests/all-features/mcpp.toml`：
  6 个 feature 加入后由选择规则自动触发；确认 `tests/all-features` 最坏构建时间可接受（A 档全部保留，
  不排除）。

## 4. CN 镜像覆盖（维护者资源维护）

CN 镜像是维护者的资源维护工作，独立于普通加库/迁移 PR，不作为普通贡献者提交库的条件。描述符的常规
贡献写法保持 `url` 单字符串；维护者按本节上传镜像后单独更新描述符（已发布版本递增 `revision` 并写编号
注释，sha256 不变）。

### 4.1 账号与前置

- 使用 gitany 的 gitcode 平台；维护者已配置的 gitcode 账号对 `mcpp-res` 有写权限，可配置为 account 或
  pool 分摊 gitcode 的速率限制（约 25 calls/min）。
- 所有写操作先 `--dry-run`；仓库内容为公开上游归档，不上传修改过的包。
- 新仓库：`mcpp-res/md4c` 已存在；`cgltf`、`meshoptimizer`、`manifold`、`basis_universal`、`acl`、
  `rtm` 目前不存在，需要创建。slug 按包名去掉 `compat.` 前缀：`basis_universal`（下划线，遵循
  `dr_libs` 先例）。新仓库无分支，发布前需先推一个初始化提交（README）到 `main`，否则 release 的
  `--target main` 失败；具体创建/初始化用 gitany 的 repo/file 或 git 推送完成【待验证】。

### 4.2 需要覆盖的归档

A 档 compat 必要归档（7 个）：

| compat / 版本 | slug / tag | 资产名 | GLOBAL 归档 |
|---|---|---|---|
| `compat.cgltf@1.15` | `cgltf` / `1.15` | `cgltf-1.15.tar.gz` | `github.com/jkuhlmann/cgltf/archive/refs/tags/v1.15.tar.gz` |
| `compat.meshoptimizer@1.3` | `meshoptimizer` / `1.3` | `meshoptimizer-1.3.tar.gz` | `github.com/zeux/meshoptimizer/archive/refs/tags/v1.3.tar.gz` |
| `compat.manifold@3.5.5` | `manifold` / `3.5.5` | `manifold-3.5.5.tar.gz` | `github.com/elalish/manifold/archive/refs/tags/v3.5.5.tar.gz` |
| `compat.basis_universal@2.50` | `basis_universal` / `2.50` | `basis_universal-2.50.tar.gz` | `github.com/BinomialLLC/basis_universal/archive/refs/tags/v2_50.tar.gz` |
| `compat.md4c@0.5.3`（既有版本补 CN） | `md4c` / `0.5.3` | `md4c-0.5.3.tar.gz` | `github.com/mity/md4c/archive/refs/tags/release-0.5.3.tar.gz` |
| `compat.acl@2.1.0` | `acl` / `2.1.0` | `acl-2.1.0.tar.gz` | `github.com/nfrechette/acl/archive/refs/tags/v2.1.0.tar.gz` |
| `compat.rtm@2.2.0` | `rtm` / `2.2.0` | `rtm-2.2.0.tar.gz` | `github.com/nfrechette/rtm/archive/refs/tags/v2.2.0.tar.gz` |

同时补齐 mwrap 既有 compat 当前 pin 的 CN 缺口（4 个）：

- `compat.stb@2026.12.11`
- `compat.freetype@2.13.3`（`freetype`、`harfbuzz` 两个 feature 锁定）
- `compat.libpng@1.6.43`
- `compat.quickjs-ng@0.17.0`

一并覆盖非当前 pin 的 `compat.imgui@1.93.0`，使 mwrap 全部 compat 版本条目均有 CN。
（mcpp-index 自有 compat 的缺口、独立包的 `boost@1.92.0`/`nanobind@3.1.0` 不在本次范围。）

CN URL 统一为
`https://gitcode.com/mcpp-res/<slug>/releases/download/<tag>/<slug>-<ver>.<ext>`。

### 4.3 gitany 操作流程

1. 下载 GLOBAL 归档两次确认 sha256 稳定，与描述符 sha256 一致。
2. 确保 `mcpp-res/<slug>` 仓库与初始化分支存在（见 4.1）。
3. 生成 gitany mirror plan JSON：

   ```json
   [
     {"platform": "gitcode", "org": "mcpp-res", "repo": "cgltf", "tag": "1.15"},
     {"platform": "gitcode", "org": "mcpp-res", "repo": "cgltf", "tag": "1.15", "after": 0,
      "assets": [{"file": "cgltf-1.15.tar.gz", "path": "target/cn/cgltf-1.15.tar.gz",
                  "sha256": "84e352092e5cd6aab7f66de62ddb66beb5e6f18d412ca9d12950d7a55bfef25a"}]}
   ]
   ```

   - 无 `assets` 的条目确保 release 存在（`after` 指向它）；
   - 资产条目上传并读回校验 digest；`file` 与 `path` 文件名一致；`sha256` 等于 GLOBAL 归档。
4. `gitany mirror --plan <plan.json> --dry-run` 检查；再执行
   `gitany mirror --plan <plan.json> --account <gitcode-account> --parallel 2`。
   gitcode 一次运行上传 5–9 个后可能返回 401（已知现象）：重跑同一 plan，已完成步骤为
   `unchanged`，直到全部为 `uploaded`/`unchanged`/`verified`。
5. `gitany mirror --plan <plan.json> --verify --anonymous`，并直接下载 CN 资产比对 sha256
   （xlings 按 sha256 去重，在工程内切换镜像不能证明访问了 gitcode）。
6. 更新描述符：
   - 新版本条目改为 `url = { GLOBAL = "<upstream>", CN = "<gitcode url>" }`，sha256 不变；
   - 已发布版本（`md4c@0.5.3`、`stb@2026.12.11`、`freetype@2.13.3`、`libpng@1.6.43`、
     `quickjs-ng@0.17.0`、`imgui@1.93.0`）条目加/递增 `revision` 并写编号注释
     `-- N: added CN mirror (gitcode mcpp-res); payload byte-identical, sha256 unchanged.`
   - 描述符由 mwrap `mcpp/index/pkgs/compat/` 修改，随下一次 `compat_index.py sync` 进入
     mcpp-index `pkgs/mwrap-compat/`；校验 `mcpp xpkg parse`、`compat_index.py check`，提交时经
     mcpp-index 的 `check_mirror_urls.lua` 与 `mirror-cn-reachable` 验证。

### 4.4 `tools/cn_mirror.py`

只用 Python 标准库 + 调用 `gitany`：

- `python3 tools/cn_mirror.py plan <lib> [<lib> ...] --out target/cn/plan.json`
  - 从 `mcpp/index/pkgs/compat/<lib>.lua` 读取 GLOBAL 归档 URL、版本、sha256、slug、资产名，下载 GLOBAL
    到 `target/cn/` 并校验 sha（下载两次比对），输出 gitany plan JSON 与检查清单；已有 `{GLOBAL, CN}`
    的条目只生成 verify 步骤或跳过上传。
- `python3 tools/cn_mirror.py verify <lib> [<lib> ...]`
  - 解析 CN URL，调用 `gitany mirror --plan ... --verify --anonymous`（或直接下载比对 sha），输出每个
    URL 的状态与 sha 结果；只读，不写。
- 不自动执行写操作：上传由维护者执行 `gitany mirror --plan ...`（先 `--dry-run`）。
- 单测放在 `tools/tests/`，覆盖 plan 形状、slug/资产名、sha 不符拒绝、已有/缺失 CN 分支；不联网。

## 5. 实施顺序与验证

### 5.1 PR 拆分

1. **PR 0（规则与工具）**：本文件落库；更新 collection/contributing/maintainers/SKILL/docs 与
   `tools/cn_mirror.py`、`migrate_repo.py`、`new_lib.py`、`check_repo.py`、`compat_index.py` 的改动及
   单测；同步 mcpp-index 的 `docs/cn-mirror.md`（单独 PR）。
2. **PR 1 cgltf**（最小样板；含 `compat.cgltf@1.15`）。
3. **PR 2 meshoptimizer**、**PR 3 manifold**、**PR 4 basis_universal**（每个一库一 PR）。
4. **PR 5 md4c**（compat.md4c 所有权转移与 `html` feature）。
5. **PR 6 acl**（compat.acl + compat.rtm；依赖边补丁与补丁文件）。
6. 每个 PR 合入后归档对应旧独立仓库；提交 mwrap 版本到 mcpp-index 时 `compat_index.py sync` 带入所有
   compat。
7. **CN 维护任务（独立于上述 PR）**：维护者按 4.2–4.4 上传归档并更新描述符（可分批），随 mwrap 新版本
   或计划外同步进入 mcpp-index 镜像，跑 mcpp-index lint 与 `mirror-cn-reachable`。

每个库迁移 PR 固定包含：compat 描述符 + `modules/<lib>/tests/compat/` 头文件测试；`modules/<lib>/src`
模块与宏；需要的 `include/mwrap/<lib>/`、`modules/<lib>/patches/`；`surface.toml`；mtest 测试；
`templates/<lib>`；`upstreams/<lib>/`；`mcpp.toml` feature/deps；`catalog.toml`；生成的 umbrella/README。

### 5.2 验证清单

- 每个库：`mcpp xpkg parse` 新 compat；`python3 tools/compat_index.py check`；
  `python3 tools/surface.py check <lib>`；`python3 tools/test_module.py <lib>`（GCC 与
  `--toolchain llvm@23.1.3`）；`python3 tools/test_template.py <lib>`；`python3 tools/check_repo.py`；
  `python3 tools/gen_umbrella.py`；`python3 tools/gen_readme.py`；
  `python3 -m unittest discover -s tools/tests`；`python3 tools/test_all_features.py`（A 档全部 feature 一起）。
- ACL 专项：补丁文件通过 feature-deps 应用到 compat.acl variant；干净消费者工程（路径依赖与已发布包
  形态各一）构建成功；`modules/acl/tests/compat/` 头文件测试覆盖 patched variant；确认 clang 19+ 编译
  `variable_bit_rates.h` 不再报错；确认未打补丁的 `compat.acl` 与该 variant 不能在同一程序共存的行为按
  预期报错并写进 README。
- CN：`gitany mirror --dry-run` 无异常；`gitany mirror --verify --anonymous`；直接下载 CN 与 GLOBAL
  sha256 相同；mcpp-index `check_mirror_urls.lua`、`mirror-cn-reachable` 通过。
- 兼容性：旧 `mcpplibs.mwrap.<lib>` 已发布版本字节不变；旧仓库归档；文档说明旧包与集合 feature
  同名模块不能在同一程序同时链接，需一步切换。
- 实施前技术验证项：mcpp 的 feature-deps `patches`/`patch_root` 经 mwrap 发布包（非 path 依赖）在消费者
  侧可用且补丁随包分发；`compat.md4c@0.5.3` 修改 recipe 的 `revision`/lint 要求；gitany 创建并初始化
  gitcode 仓库的可用命令序列；`compat.basis_universal` 混合 C/C++ 编译设置；ACL 归档顶层目录名与
  `patch_root` 一致。
