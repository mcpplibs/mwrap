# mwrap

为成熟的 C 和 C++ 基础设施库提供 C++ 模块封装，同时是 mwrap 规范的归属仓库。

[English](README.md)

> 状态：设计阶段，目前没有可安装的内容。设计方案见
> [.agents/docs/2026-12-06-mwrap-design.md](.agents/docs/2026-12-06-mwrap-design.md)。

## 仓库用途

- **规范**：模块封装遵循的规则（命名、版本、宏、feature、许可）。
- **认证集合**：包 `mcpplibs.mwrap`，每个库一个 feature，每个版本附带锁定的模块版本和上游版本名单。
- **共享设施**：导出审计、模板测试、发布检查、可复用 CI，以及加库流程。

库有三类来源：本仓库内置的封装、官方独立仓库（`mcpplibs/<lib>-m`）、认证的第三方封装
（`<owner>.mwrap.<lib>`）。

## 目录

| 路径 | 用途 |
|---|---|
| `spec/` | 规范文档 |
| `libs/` | 内置封装，一库一目录 |
| `tools/` | 共享工具 |
| `tests/` | 跨库测试 |
| `docs/` | 贡献与维护指南 |
| `.github/workflows/` | CI 与可复用 workflow |
| `.agents/` | 设计记录与 skill |

以上目录目前都是占位。

## 许可

封装部分使用 [Apache-2.0](LICENSE)，上游库保留各自的许可。
