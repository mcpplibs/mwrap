# mwrap specification

[简体中文](#简体中文)

| Document | Contents |
|---|---|
| [mwrap.md](mwrap.md) | Names and ownership, repository layout, versions, public interfaces and macros, features, agent sheet, templates, verification |
| [mwrap-readme.md](mwrap-readme.md) | README layout of a wrapper |
| [mwrap-licensing.md](mwrap-licensing.md) | Licensing of a wrapper and its upstream |

Chinese versions are in [zh/](zh/).

These documents and the ones in [mcpp-index](https://github.com/mcpplibs/mcpp-index)
(`docs/mwrap*.md`, `docs/zh/mwrap*.md`) are the same text, byte for byte: the index needs the
rules where descriptors are reviewed, and this repository is where wrappers are written.
A change is made in both repositories together. `python3 tools/check_spec_sync.py` compares
the two, and CI runs it whenever `spec/` changes and in every full run.

The collection's own rules (the three sources of a library, the collection version and its
locked list, what is admitted) are not written as specification yet; the proposal is
[the design document](../.agents/docs/2026-12-06-mwrap-design.md).

## 简体中文

| 文档 | 内容 |
|---|---|
| [zh/mwrap.md](zh/mwrap.md) | 命名与归属、仓库布局、版本、公共接口与宏、feature、agent sheet、模板、验证 |
| [zh/mwrap-readme.md](zh/mwrap-readme.md) | 封装仓库的 README 规范 |
| [zh/mwrap-licensing.md](zh/mwrap-licensing.md) | 封装与上游的许可规范 |

这些文档与 [mcpp-index](https://github.com/mcpplibs/mcpp-index) 中的
`docs/mwrap*.md`、`docs/zh/mwrap*.md` 逐字节相同：索引在评审描述符的地方需要这些规则，
本仓库是编写封装的地方。修改时两个仓库一起改。`python3 tools/check_spec_sync.py` 比较两边，
CI 在 `spec/` 有改动时以及每次全量运行时执行它。

集合自身的规则（库的三类来源、总版本与锁定名单、收录条件）尚未写成规范，目前的提案见
[设计方案](../.agents/docs/2026-12-06-mwrap-design.md)。
