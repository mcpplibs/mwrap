# spdlog

[spdlog](https://github.com/gabime/spdlog) 1.17.0, built in: a fast C++ logging library with synchronous and asynchronous loggers, pattern formatting and portable sinks.
The implementation is `compat.spdlog@1.17.0`; this unit makes it a module, the upstream names unchanged.
Upstream record: [upstreams/spdlog](../../upstreams/spdlog/upstream.toml).

| Feature | What it adds |
|---|---|
| `spdlog` | the module below |
| `spdlog-std-format` | `SPDLOG_USE_STD_FORMAT`: the `std::format`-flavoured public types |

Modules:

- [`import mcpplibs.mwrap.spdlog;`](src/spdlog.cppm)

Macros (`SPDLOG_INFO`, `SPDLOG_LOGGER_*`, …) cannot cross a named module and are intentionally not mapped in this wrapper. Use the exported function/class API; a later revision can add `mcpplibs::mwrap::spdlog::macros` and `<mwrap/spdlog/macros.hpp>`.

Templates: [`spdlog`](../../templates/spdlog) (`mcpp new app --template mcpplibs.mwrap@<version>:spdlog`).

Tests: [tests/](tests) (`python3 tools/test_module.py spdlog`); `tests/std-format/` is the feature's own project.

The upstream names and API are unchanged, and the module is `mcpplibs.mwrap.spdlog`. The export audit (`tools/surface.py check spdlog`) reads the headers' C++ declarations through Clang's AST; every `SPDLOG_*` macro is recorded under `[skip]` in [`surface.toml`](surface.toml) with its reason, because this revision exports no macros.
