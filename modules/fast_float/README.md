# fast_float

[fast_float](https://github.com/fastfloat/fast_float) 9.0.1, built in: header-only C++ library implementing fast,
exact IEEE-754 `from_chars` parsing for `float`, `double`, and integers (Apache-2.0). Upstream record:
[upstreams/fast_float](../../upstreams/fast_float/upstream.toml).

| Feature | Modules |
|---|---|
| `fast_float` | `import mcpplibs.mwrap.fast_float;`: `<fast_float/fast_float.h>` (`namespace fast_float`), re-exporting `mcpplibs.mwrap.fast_float.macros` |

The 5 portable `FASTFLOAT_VERSION*` macros live in `mcpplibs::mwrap::fast_float::macros`. Zero `macros.hpp` is needed.

```cpp
import std;
import mcpplibs.mwrap.fast_float;

int main() {
    const std::string_view s = "3.141592653589793";
    double val = 0.0;
    auto r = fast_float::from_chars(s.data(), s.data() + s.size(), val);
    if (r.ec == std::errc{}) {
        std::println("{:.15f}", val);
    }
}
```

## What to know

- **Module compatibility patch.** [patches/0001-inline-constants-for-modules.patch](patches/0001-inline-constants-for-modules.patch)
  marks 11 namespace-scope `constexpr` / `constexpr static` variables across `bigint.h`, `digit_comparison.h`, and
  `float_common.h` as `inline constexpr`, and changes `int_cmp_zeros` / `int_cmp_len` from `static constexpr` to
  `inline constexpr`, so GCC 16, Clang and MSVC do not expose TU-local entities.
- **SIMD guards.** `simd_read8_to_u64` and `simd_parse_if_eight_digits_unrolled` are guarded by `#ifdef FASTFLOAT_HAS_SIMD`.
- **Internal macros skipped.** Feature-detection, pragma, and pre-C++17 macros (`FASTFLOAT_64BIT`, `FASTFLOAT_HAS_*`,
  `FASTFLOAT_CONSTEXPR*`, `FASTFLOAT_ASSERT`, `FASTFLOAT_TRY`, ...) are skipped in [surface.toml](surface.toml).
- **Compat header test.** `compat.fast_float` is authored in this repository (plain upstream URL, not yet in
  `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<fast_float/fast_float.h>` before
  `import mcpplibs.mwrap.fast_float;` names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py fast_float`): `double`/`float`/hex/`inf`/`nan`/subnormal/big-exponent
parsing, integer parsing across bases, `from_chars_advanced` (custom decimal separator / leading `+`),
`integer_times_pow10`, invalid/overflow error paths, `tests/compat/`, macros, header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/fast_float](../../templates/fast_float).
