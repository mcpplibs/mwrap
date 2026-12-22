# pcre2

[PCRE2](https://github.com/PCRE2Project/pcre2) 10.44, built in: 8-bit Perl-compatible regular
expressions with Unicode properties (`libpcre2-8`, JIT off, BSD-3-Clause). Upstream record:
[upstreams/pcre2](../../upstreams/pcre2/upstream.toml).

| Feature | Modules |
|---|---|
| `pcre2` | `import mcpplibs.mwrap.pcre2;`: `<pcre2.h>` (8-bit API, `PCRE2_CODE_UNIT_WIDTH = 8`), re-exporting `mcpplibs.mwrap.pcre2.macros` |

Constants (`PCRE2_*`), type aliases (`PCRE2_SIZE`, `PCRE2_SPTR`, `PCRE2_UCHAR`, `pcre2_code`, ...),
and unsuffixed 8-bit function aliases (`pcre2_compile`, `pcre2_match`, ...) live in
`mcpplibs::mwrap::pcre2::macros` (no `macros.hpp` is needed).

```cpp
import std;
import mcpplibs.mwrap.pcre2;

int main() {
    using namespace mcpplibs::mwrap::pcre2::macros;
    int err = 0;
    PCRE2_SIZE eroff = 0;
    auto* re = pcre2_compile(reinterpret_cast<PCRE2_SPTR>(R"((\w+)=(\d+))"),
                             PCRE2_ZERO_TERMINATED, 0, &err, &eroff, nullptr);
    auto* md = pcre2_match_data_create_from_pattern(re, nullptr);
    int rc = pcre2_match(re, reinterpret_cast<PCRE2_SPTR>("port=8080"),
                         PCRE2_ZERO_TERMINATED, 0, 0, md, nullptr);
    std::println("pcre2 matched {} group(s)", rc);
    pcre2_match_data_free(md);
    pcre2_code_free(re);
}
```

## What to know

- **8-bit static library only.** `compat.pcre2` builds `libpcre2-8` (`PCRE2_CODE_UNIT_WIDTH=8`,
  `PCRE2_STATIC`) with Unicode properties (`SUPPORT_UNICODE`) and C-locale default character tables
  (`pcre2_chartables.c.dist`). 16-bit and 32-bit symbols are skipped in [surface.toml](surface.toml);
  JIT is disabled (`pcre2_config(PCRE2_CONFIG_JIT, ...)` reports 0).
- **Cross-platform compat descriptor.** Adopted from `mcpp-index` (`mcpp/index/owned.toml`) and
  extended from Linux-only to Linux, macOS, and Windows (guarding POSIX/Linux headers and compiler
  builtins in `config.h` and defining `PCRE2_STATIC` on `_WIN32`).
- **Every `#include` before the first `import`.** Including `<pcre2.h>` (with
  `PCRE2_CODE_UNIT_WIDTH 8`) before `import mcpplibs.mwrap.pcre2;` names the same `_8` entities
  ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py pcre2`): compile/match/capture, UTF-8 Unicode
property (`\p{L}+`), substitute, error message, `tests/compat/`, header mix, and `quickstart`
template. Export audit: [surface.toml](surface.toml). Template:
[templates/pcre2](../../templates/pcre2).
