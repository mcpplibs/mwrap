# Oniguruma

[Oniguruma](https://github.com/kkos/oniguruma) 6.9.10, built in: regular expression C library supporting UTF-8,
UTF-16, UTF-32, CJK and legacy encodings (BSD-2-Clause). `compat.oniguruma` builds the static C library (`ONIG_STATIC`)
with `config.h` kept strictly private across Linux, macOS and Windows. Upstream record:
[upstreams/oniguruma](../../upstreams/oniguruma/upstream.toml).

| Feature | Modules |
|---|---|
| `oniguruma` | `import mcpplibs.mwrap.oniguruma;`: `<oniguruma.h>` (`onig*`, `Onig*`, `ONIG*`), re-exporting `mcpplibs.mwrap.oniguruma.macros` |

All portable value macros (`ONIGURUMA_VERSION_*`, `ONIG_OPTION_*`, `ONIG_SYN_*`, `ONIGERR_*`, `ONIG_ENCODING_*`,
`ONIG_SYNTAX_*`) and 47 function-like helper macros (`ONIGENC_*`, `ONIG_OPTION_ON`/`OFF`/`IS_OPTION_ON`,
`ONIG_IS_PATTERN_ERROR`, `onig_enc_len`) are exported from `mcpplibs::mwrap::oniguruma::macros` as constants,
references (`ONIGENC_CASE_FOLD_DEFAULT`, `ONIG_SYNTAX_DEFAULT`), or `inline` functions. No `macros.hpp` is needed.

```cpp
import std;
import mcpplibs.mwrap.oniguruma;

int main() {
    OnigEncoding encs[] = {mcpplibs::mwrap::oniguruma::macros::ONIG_ENCODING_UTF8};
    onig_initialize(encs, 1);
    std::println("Oniguruma {}", onig_version());
    onig_end();
}
```

## What to know

- **The upstream is archived.** kkos/oniguruma takes no more changes (last push 2025-04); 6.9.10 is its last release.
  The collection maintains the module wrapper only: it keeps no fork and makes no new upstream releases.
- **No `macros.hpp` required.** All usable object-like and function-like macros from `<oniguruma.h>` are converted to
  C++23 entities under `mcpplibs::mwrap::oniguruma::macros`.
- **Two macros skipped.** `ONIGENC_IS_MBC_WORD_ASCII` references `onigenc_is_mbc_word_ascii` (declared only in private
  `regenc.h`); `ONIG_IS_CAPTURE_HISTORY_GROUP` references the removed `OnigRegion::list` member.
- **GNU regex API excluded.** `compat.oniguruma`'s optional `gnu-api` feature (`reggnu.c`) is left off because its
  symbols collide with glibc.
- **Mutable default references.** `ONIGENC_CASE_FOLD_DEFAULT` and `ONIG_SYNTAX_DEFAULT` are references to
  `OnigDefaultCaseFoldFlag` and `OnigDefaultSyntax`, so updates via `onig_set_default_*` are immediately visible.
- **Every `#include` before the first `import`.** Including `<oniguruma.h>` before `import mcpplibs.mwrap.oniguruma;`
  names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py oniguruma`): version/copyright/error strings, UTF-8 named
capture search & match, Unicode property `\p{Han}+` matching, case-insensitive matching, `OnigRegSet` multi-pattern
search, pattern error path, macros/helpers, and header mix. Export audit: [surface.toml](surface.toml). Template:
[templates/oniguruma](../../templates/oniguruma).
