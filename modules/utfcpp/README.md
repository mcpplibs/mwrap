# utfcpp

[UTF8-CPP](https://github.com/nemtrif/utfcpp) 5.0.0, built in: header-only portable UTF-8, UTF-16 and UTF-32
validation, iteration, replacement and conversion (BSL-1.0). `compat.utfcpp` exposes `source/utf8.h` and its `utf8/*`
sub-headers with an anchor TU and zero external dependencies. Upstream record:
[upstreams/utfcpp](../../upstreams/utfcpp/upstream.toml).

| Feature | Modules |
|---|---|
| `utfcpp` | `import mcpplibs.mwrap.utfcpp;`: `source/utf8.h` (`utf8` and `utf8::unchecked`, excluding `utf8::internal`) |

No macros are part of the public interface (the five `UTF_*` / `UTF8_*` macros are pre-C++11 compatibility wrappers or
an internal `validate_next` helper, skipped in [surface.toml](surface.toml)); no `macros.hpp` or `.macros` module is
needed.

```cpp
import std;
import mcpplibs.mwrap.utfcpp;

int main() {
    std::string text = "hi \xE2\x9C\x93"; // "hi ✓"
    if (utf8::is_valid(text)) {
        auto u32 = utf8::utf8to32(text);
        std::println("code points: {}", u32.size());
    }
}
```

## What to know

- **Two patches** on the feature's dependency edge. The first
  ([patches/0001-inline-constants-for-modules.patch](patches/0001-inline-constants-for-modules.patch)) marks `utf8::bom` and the seven `utf8::internal::*` Unicode constants
  `inline const`. Non-`inline` `const` variables at namespace scope have internal linkage, so `utf8::bom` could not
  be exported by `using` and `utf8::starts_with_bom` would expose a TU-local entity on GCC 16. Types and values are
  unchanged.
  The second ([patches/0002-order-iterators-by-difference.patch](patches/0002-order-iterators-by-difference.patch))
  writes the iterator ordering tests with differences (`end - start > 0` for `start < end`, the same for the
  random-access iterators `<` needs). Without it GCC 16 refuses ("mangling of ... `operator<=>` conflicts") a
  program that uses `import std` and decodes into a `std::vector`.
- **Internal namespace excluded.** `utf8::internal` is not exported.
- **Every `#include` before the first `import`.** Including `<utf8.h>` alongside the module names the same entities
  ([the header-mix test](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py utfcpp`): checked and unchecked UTF-8/UTF-16/UTF-32 conversions,
C++17/C++20 string/view helpers, validation and `bom`/`starts_with_bom`, iteration/distance/advance/prior/peek,
`replace_invalid`, `iterator`/`iterator16`, all four exception types, and header mix.
Export audit: [surface.toml](surface.toml). Template: [templates/utfcpp](../../templates/utfcpp).
