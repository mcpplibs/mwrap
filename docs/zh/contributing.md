# 贡献：加一个库

[English](../contributing.md)

先对照[收录条件](collection.md#收录条件)确认库合格，再确定类别：mcpp-index 里已有 `compat.<lib>`、封装只是模块单元
和宏映射的，**内置**；`mcpplibs/<lib>-m` 发布了 `mcpplibs.mwrap.<lib>` 的，**官方独立**；封装是作者仓库里的
`<owner>.mwrap.<lib>` 的，**第三方**。

工具需要 Python 3.13 和 mcpp，都锁定在 `.xlings.json` 里（在仓库里运行 `xlings install` 安装，CI 也这样做），
以及 C 预处理器（`$CC`，或 `cc`）。

## 内置库

1. 建骨架。归档和它的 SHA-256 取自 mcpp-index 中 `compat.<lib>` 的描述符；路径是归档内的路径。

   ```sh
   python3 tools/new_lib.py builtin yyjson --title yyjson --category rpc \
     --compat-version 0.13.0 --license MIT \
     --source https://github.com/ibireme/yyjson/archive/refs/tags/0.13.0.tar.gz \
     --sha256 34e0f62a2bc11ab20d601e8ca1cc2b2079503aa45119a19133d89d19b94a0fae \
     --header yyjson-0.13.0/src/yyjson.h --prefix yyjson --prefix YYJSON \
     --document yyjson-0.13.0/LICENSE --document yyjson-0.13.0/README.md --maintainer <you>
   ```

   它写出 `upstreams/<lib>/`（每份文档的 `source` URL 需手填）、`modules/<lib>/surface.toml`、测试工程、
   带 `compat.<lib>` 依赖的 feature、名单记录（文档由根清单的 glob `upstreams/*/**` 部署），以及 `src/<lib>.cppm`、`src/macros.cppm` 的草稿。
2. 审草稿。`python3 tools/surface.py check <lib>` 列出剩下的名字：
   - 不是常量表达式的对象式宏，改为对应类型的 `inline const`；
   - 做计算的函数式宏，改为宏命名空间里的函数，每个参数只求值一次（如 `cJSON_SetNumberValue`）；
   - 必须保持为宏的（循环、记号拼接、字符串化、条件编译），放进 `include/mwrap/<lib>/macros.hpp`，用上游原定义；
   - 声明辅助宏（`LZ4LIB_API`）、构建开关、内部名字，写进 `surface.toml` 的 `[skip]` 并注明原因。
3. 在 `modules/<lib>/tests/tests/` 写测试：经模块使用库的真实功能（往返、解析、查询），用 `static_assert`
   检查宏常量，有宏头文件时测它。用 GCC 和 Clang 各跑一次：

   ```sh
   python3 tools/test_module.py <lib>
   python3 tools/test_module.py <lib> -- --toolchain llvm@23.1.3
   ```

4. 写 `modules/<lib>/README.md`（feature、模块、宏、一个例子）。
5. 运行 `python3 tools/check_repo.py` 和 `python3 tools/gen_readme.py`，然后提 PR。CI 只跑记录检查、导出审计
   和这个库在 Linux（GCC、Clang）、macOS、Windows 上的测试。

## 官方独立库

名单列出了全部官方封装；把其中一个变成 feature 只要一条命令：

```sh
python3 tools/new_lib.py official xz
```

它写出测试工程和 feature，feature 依赖名单所列版本的包；版本不是数字的（如 llama.cpp 的 `b10069.2`）改用 git 锁定发布 tag，
因为 mcpp 在 `--strict` 下拒绝不是版本范围的版本字符串。把占位测试换成一段简短的使用代码，证明 feature
带来了这个库（参考 `modules/zlib/tests`），然后运行。名单里还没有的封装，另加 `--title`、`--category`、
`--version`、`--upstream`。

## 第三方库

封装必须已有发布 tag `mwrap-<version>`，并通过它自己的 CI。

```sh
python3 tools/new_lib.py third-party sqlite3 --title SQLite --category database \
  --package sunrisepeak.mwrap.sqlite3 --version 3.45.3 --upstream 3.45.3 \
  --repo Sunrisepeak/sqlite3-m \
  --source https://sqlite.org/2024/sqlite-amalgamation-3450300.zip \
  --sha256 ea170e73e447703e8359308ca2e4366a3ae0c4304a8665896f068c736781c651 \
  --header sqlite-amalgamation-3450300/sqlite3.h --prefix sqlite3 --prefix SQLITE_ --maintainer <you>
```

它写出 `surface.toml`、`layer.toml`，以 git 依赖锁定发布 tag 的 feature，名单记录（`--candidate` 标为候选，即先测试再决定），
并渲染命名层（`tools/layer.py`）：模块 `mcpplibs.mwrap.<lib>` 导入第三方模块、逐个导出头文件声明的名字，
`mcpplibs.mwrap.<lib>.macros` 提供第三方的宏常量。`surface.toml` 的 `[skip]` 与第三方保持一致，写测试
（参考 `modules/sqlite3/tests`），确认审计通过。评审后合入即为收录；候选去掉 `status` 即转为已收录。

升级锁定：改 `mcpp.toml` 里的 tag 和名单里的 `version`，用 `python3 tools/layer.py <lib>` 重新渲染；
`src/` 的差异就是评审对象。

## CI 检查的规则

- `tools/check_repo.py`：目录、feature、名单记录、上游记录一致；官方库锁定的是名单所列版本；第三方锁定的是
  名单版本的 tag；每份上游文档都部署。
- `tools/surface.py check --all`：每个库头文件中的每个公共名字都已导出、映射、保留为宏或带理由跳过；
  不导出头文件没有声明的名字。
- `tools/layer.py --check`：命名层就是其记录渲染出的结果。
- `tools/gen_readme.py --check`：README 表格就是名单的内容。
- `tools/test_module.py <lib>` 跑四个平台；`tools/test_template.py` 测模板。
