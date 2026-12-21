# llhttp

[llhttp](https://github.com/nodejs/llhttp) 9.5.0, built in: the HTTP/1.1 parser of Node.js, generated from a grammar
(llparse) into C. `compat.llhttp` builds the generated sources of the release tag (`src/llhttp.c`, `http.c`, `api.c`,
MIT), and these units make it a module. Upstream record: [upstreams/llhttp](../../upstreams/llhttp/upstream.toml).

| Feature | Modules |
|---|---|
| `llhttp` | `import mcpplibs.mwrap.llhttp;`: `llhttp.h`, re-exporting `mcpplibs.mwrap.llhttp.macros` |

The macros are in `mcpplibs::mwrap::llhttp::macros`: the version and `HTTP_ALL_METHOD_COUNT`. The five X-macro tables
(`HTTP_ERRNO_MAP`, `HTTP_METHOD_MAP`, `RTSP_METHOD_MAP`, `HTTP_ALL_METHOD_MAP`, `HTTP_STATUS_MAP`) stay macros:
`<mwrap/llhttp/macros.hpp>` includes `<llhttp.h>` for them; include it before the first import.

```cpp
import mcpplibs.mwrap.llhttp;

llhttp_settings_t settings;
llhttp_settings_init(&settings);
settings.on_url = [](llhttp_t*, const char* at, std::size_t length) { /* the URL, maybe in pieces */ return 0; };
llhttp_t parser;
llhttp_init(&parser, HTTP_REQUEST, &settings);
const llhttp_errno_t error = llhttp_execute(&parser, bytes.data(), bytes.size());
// HPE_OK, HPE_PAUSED_UPGRADE (llhttp_get_error_pos: where the new protocol starts), or an error
```

## What to know

- **A parser, not a client or a server.** It reads bytes it is given and calls back; sockets, TLS and buffering are
  the caller's. A data callback may be called more than once for one value when the bytes arrive in pieces.
- **The portable build.** On x86-64 upstream's CMake build also compiles `llhttp_sse42.c` with `-msse4.2` and picks it at
  run time; a package cannot give one file flags of its own, so `compat.llhttp` builds the parser upstream builds on
  every other target (MSVC, arm64, Wasm): the same results, without the SSE4.2 span scanners.
- **Pausing.** A callback returns `HPE_PAUSED` to stop after it; `llhttp_get_error_pos()` is where to go on from after
  `llhttp_resume()`.

Tests: [tests/](tests) (`python3 tools/test_module.py llhttp`): a request, a chunked response fed a byte at a time, an
error with its position, pause and resume, an upgrade, the macros and tables, a header mix, and a compat header test.
They open no socket. Export audit: [surface.toml](surface.toml). Template: [templates/llhttp](../../templates/llhttp).
