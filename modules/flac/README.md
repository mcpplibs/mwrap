# flac

[libFLAC](https://github.com/xiph/flac) 1.5.0, built in: Free Lossless Audio Codec C library
(without Ogg container support, BSD-3-Clause). Upstream record:
[upstreams/flac](../../upstreams/flac/upstream.toml).

| Feature | Modules |
|---|---|
| `flac` | `import mcpplibs.mwrap.flac;`: `<FLAC/all.h>`, re-exporting `mcpplibs.mwrap.flac.macros` |

`FLAC_API_VERSION_*` and `FLAC__*` constants live in `mcpplibs::mwrap::flac::macros` (no
`macros.hpp` is needed).

```cpp
import std;
import mcpplibs.mwrap.flac;

int main() {
    std::println("libFLAC {} (API {}.{}.{})", FLAC__VERSION_STRING,
                 mcpplibs::mwrap::flac::macros::FLAC_API_VERSION_CURRENT,
                 mcpplibs::mwrap::flac::macros::FLAC_API_VERSION_REVISION,
                 mcpplibs::mwrap::flac::macros::FLAC_API_VERSION_AGE);
}
```

## What to know

- **Portable C build, no Ogg.** `compat.flac` generates inline `mcpp_generated/config.h` with
  `FLAC__HAS_OGG=0`, `FLAC__NO_DLL`, `FLAC__NO_ASM`, and zero SIMD intrinsic flags so the same C
  sources compile cleanly across Linux, macOS, and Windows (with `win_utf8_io.c` on Windows).
- **Compat header test.** `compat.flac` is authored in this repository (plain upstream URL, not yet
  in `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<FLAC/all.h>` (with `FLAC__NO_DLL`)
  before `import mcpplibs.mwrap.flac;` names the same entities
  ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py flac`): in-memory stream encode + decode
round-trip verifying lossless PCM samples, version/macro checks, `tests/compat/`, header mix, and
`quickstart` template. Export audit: [surface.toml](surface.toml). Template:
[templates/flac](../../templates/flac).
