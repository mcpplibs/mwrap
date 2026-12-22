# nghttp2

[nghttp2](https://github.com/nghttp2/nghttp2) 1.71.0, built in: HTTP/2 framing, session state machine, header/method/path
validation, and HPACK header compression in C (MIT). `compat.nghttp2` builds the static C library (`NGHTTP2_STATICLIB`)
with embedded `sfparse` symbols prefixed privately across Linux, macOS and Windows. Upstream record:
[upstreams/nghttp2](../../upstreams/nghttp2/upstream.toml).

| Feature | Modules |
|---|---|
| `nghttp2` | `import mcpplibs.mwrap.nghttp2;`: `nghttp2/nghttp2.h` and `nghttp2/nghttp2ver.h` (`nghttp2_*` and `NGHTTP2_*`), re-exporting `mcpplibs.mwrap.nghttp2.macros` |

All 24 `NGHTTP2_*` value macros (version, client magic, ALPN, default weights and window sizes, urgency constants) live
in `mcpplibs::mwrap::nghttp2::macros`. No `macros.hpp` is needed.

```cpp
import std;
import mcpplibs.mwrap.nghttp2;

int main() {
    const nghttp2_info* info = nghttp2_version(0);
    std::println("nghttp2 {} (proto {})", info->version_str, info->proto_str);
}
```

## What to know

- **Static library ABI.** `compat.nghttp2` implies `staticlib` (`NGHTTP2_STATICLIB`) and wraps `<nghttp2/nghttp2.h>` on
  Windows so `ssize_t` matches `SSIZE_T`.
- **No C++ classes or `static inline` functions.** The `#ifdef __cplusplus` blocks only wrap `extern "C"`.
- **Every `#include` before the first `import`.** Including `<nghttp2/nghttp2.h>` alongside the module names the same
  entities ([the header-mix test](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py nghttp2`): version/error/ALPN helpers, RFC 9113 header and
priority validation, HPACK deflate/inflate round-trip, full in-memory HTTP/2 client↔server request/response exchange,
macros, and header mix. Export audit: [surface.toml](surface.toml). Template: [templates/nghttp2](../../templates/nghttp2).
