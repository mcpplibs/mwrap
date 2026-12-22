# RE2

[RE2](https://github.com/google/re2) 2022-04-01, built in: fast, safe, thread-friendly linear-time regular expression
C++ library (BSD-3-Clause). This is the pre-Abseil release line (using `re2::StringPiece`) with zero external
dependencies across Linux, macOS and Windows. Upstream record: [upstreams/re2](../../upstreams/re2/upstream.toml).

| Feature | Modules |
|---|---|
| `re2` | `import mcpplibs.mwrap.re2;`: `<re2/re2.h>`, `<re2/set.h>`, `<re2/filtered_re2.h>`, `<re2/stringpiece.h>` (`re2`, `re2::hooks`, `re2::re2_internal`) |

Zero `macros.hpp` and zero `.macros` module: the public headers define only header guards, the internal
`RE2_HAVE_THREAD_LOCAL` platform macro, and the undef'd `DECLARE_HOOK` helper.

```cpp
import std;
import mcpplibs.mwrap.re2;

int main() {
    std::string word;
    int num = 0;
    if (re2::RE2::FullMatch("mwrap-2026", R"((\w+)-(\d+))", &word, &num)) {
        std::println("{} -> {}", word, num);
    }
}
```

## What to know

- **Pre-Abseil version (`2022-04-01`).** Uses `re2::StringPiece` rather than `absl::string_view`, so `compat.re2` builds
  with no Abseil dependency.
- **Namespace exports.** `RE2` and `LazyRE2` are exported in `namespace re2` (not re-injected into the global
  namespace). Nested `RE2::Arg`, `RE2::Set` and static member templates `RE2::CRadix`, `RE2::Hex`, `RE2::Octal` are
  exported via `re2::RE2` and skipped individually in [surface.toml](surface.toml).
- **Platform guard.** `re2::hooks::context` is guarded by `#ifdef RE2_HAVE_THREAD_LOCAL`.
- **Every `#include` before the first `import`.** Including `<re2/re2.h>` before `import mcpplibs.mwrap.re2;` names the
  same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py re2`): `FullMatch`/`PartialMatch`/`Consume`/`FindAndConsume`,
typed extraction (`int`, `long long`, `unsigned long long`, `double`, `float`, `std::string`, `re2::StringPiece`,
`RE2::Hex`/`Octal`/`CRadix`), `Replace`/`GlobalReplace`/`Extract`/`QuoteMeta`, invalid-pattern error path,
`re2::LazyRE2`, `RE2::Set`, `re2::FilteredRE2`, `re2::StringPiece` operators, `re2::hooks`, and header mix.
Export audit: [surface.toml](surface.toml). Template: [templates/re2](../../templates/re2).
