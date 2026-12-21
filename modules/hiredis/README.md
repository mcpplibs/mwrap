# hiredis

[hiredis](https://github.com/redis/hiredis) 1.5.1, built in: a minimalistic C client for Redis with a standalone
RESP2/RESP3 stream reply parser (`redisReader`), SDS dynamic strings, and an asynchronous core. `compat.hiredis` builds
the seven upstream core C translation units (BSD-3-Clause, without OpenSSL/`ssl.c`) from the release archive, and these
units make it a module. Upstream record: [upstreams/hiredis](../../upstreams/hiredis/upstream.toml).

| Feature | Modules |
|---|---|
| `hiredis` | `import mcpplibs.mwrap.hiredis;`: `hiredis.h`, `async.h`, `read.h`, `sds.h`, `alloc.h`, re-exporting `mcpplibs.mwrap.hiredis.macros` |

The constant macros (`HIREDIS_MAJOR`, `HIREDIS_MINOR`, `HIREDIS_PATCH`, `REDIS_OK`, `REDIS_ERR`, `REDIS_REPLY_*`,
`REDIS_OPT_*`, `SDS_TYPE_*`, …) and the helper functions (`REDIS_OPTIONS_SET_TCP`, `REDIS_OPTIONS_SET_UNIX`,
`REDIS_OPTIONS_SET_PRIVDATA`, `SDS_TYPE_5_LEN`, `redisIsPushReply`, `redisReaderGetObject`, `redisReaderGetError`,
`redisReaderSetPrivdata`) live in `mcpplibs::mwrap::hiredis::macros`.
The 11 `static inline` helpers (`hi_malloc`, `hi_calloc`, `hi_realloc`, `hi_strdup`, `hi_free`, `sdslen`, `sdsavail`,
`sdssetlen`, `sdsinclen`, `sdsalloc`, `sdssetalloc`) cannot be exported via `export using` and live in
`mcpplibs::mwrap::hiredis` with their original names and signatures.
Only `SDS_HDR` and `SDS_HDR_VAR` (token pasting / caller-scope local variable `sh`) stay macros in
`<mwrap/hiredis/macros.hpp>` (without including any upstream header); include it before the first `import` only if you
call them.

```cpp
import std;
import mcpplibs.mwrap.hiredis;

using namespace mcpplibs::mwrap::hiredis;
using namespace mcpplibs::mwrap::hiredis::macros;

int main() {
    char *cmd = nullptr;
    int len = redisFormatCommand(&cmd, "SET %s %s", "hello", "world");
    redisReader *reader = redisReaderCreate();
    redisReaderFeed(reader, "$5\r\nworld\r\n", 11);
    void *reply = nullptr;
    if (redisReaderGetReply(reader, &reply) == REDIS_OK && reply != nullptr) {
        auto *r = static_cast<redisReply *>(reply);
        std::println("{} -> {}", std::string_view{cmd, static_cast<std::size_t>(len)}, std::string_view{r->str, r->len});
        freeReplyObject(reply);
    }
    redisReaderFree(reader);
    redisFreeCommand(cmd);
}
```

## What to know

- **No TLS wrapper.** `compat.hiredis` compiles the seven core C files and leaves out `ssl.c` / `hiredis_ssl.h` (which
  depend on OpenSSL).
- **`HIREDIS_SONAME` is skipped.** Upstream defines it as the bare token `1.5.0`, which is not a C++ constant
  expression; use `HIREDIS_MAJOR`, `HIREDIS_MINOR` and `HIREDIS_PATCH`.
- **`redisReaderSetPrivdata` returns `void`.** Upstream's macro casts a `void *` assignment directly to `int`, which is
  ill-formed in C++ on 64-bit targets.
- **`hiredisAllocFns` is POSIX-only.** Upstream declares the global variable under `#ifndef _WIN32`, so the module
  re-exports it under the same guard; use `hiredisSetAllocators` / `hiredisResetAllocators` portably.
- **Every `#include` before the first `import`.** Including `<hiredis.h>`, `<async.h>`, `<read.h>`, `<sds.h>` or
  `<alloc.h>` alongside the module names the same entities ([the header-mix test](tests/header_mix_test.cpp)).
- **Version 1.5.1.** `compat.hiredis` also retains `1.2.0` and `1.5.0` from `mcpp-index`; the collection pins `1.5.1`
  (latest release, and avoids `v1.5.0.tar.gz` colliding with `compat.libwebp` under `openxlings/xlings#769`).

Tests: [tests/](tests) (`python3 tools/test_module.py hiredis`): command formatting, RESP2/RESP3 streaming reply
parsing and errors, SDS strings, custom allocator hooks, macros, header mix, and a compat header test. Export audit:
[surface.toml](surface.toml). Template: [templates/hiredis](../../templates/hiredis).
