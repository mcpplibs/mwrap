# Glaze

[Glaze](https://github.com/stephenberry/glaze) 9.1.0, built in: a fast, in-memory C++23 serialization, reflection and RPC library (JSON, BEVE, BSON, CBOR, CSV, JSONB, MessagePack, TOML, YAML).
The headers come from `compat.glaze@9.1.0`; this unit exposes them as a C++23 module with upstream names unchanged.
Upstream record: [upstreams/glaze](../../upstreams/glaze/upstream.toml).

| Feature | What it adds |
|---|---|
| `glaze` | the module below |

Modules:

- [`import mcpplibs.mwrap.glaze;`](src/glaze.cppm)

Macros (`GLZ_*`) are internal compiler, feature-test and float-formatting helpers and are not mapped in this wrapper; optional headers requiring external dependencies (`glaze/ext/eigen.hpp`, `glaze/ext/glaze_asio.hpp`, `glaze/net/http_client.hpp`, `glaze/net/http_server.hpp`, `glaze/net/ssl.hpp`, `glaze/net/websocket_*.hpp`, `glaze/eetf.hpp`) are excluded.

Templates: [`glaze`](../../templates/glaze) (`mcpp new app --template mcpplibs.mwrap@<version>:glaze`).

Tests: [tests/](tests) (`python3 tools/test_module.py glaze`); `tests/compat/` tests `compat.glaze` directly through its headers.

The upstream names and API are unchanged, and the module is `mcpplibs.mwrap.glaze`. The export audit (`tools/surface.py check glaze`) reads the headers' C++ declarations through Clang's AST; internal `GLZ_*` macros and Clang AST deduction-guide / out-of-line `operator=` entries are recorded under `[skip]` in [`surface.toml`](surface.toml).
