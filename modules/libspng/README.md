# libspng

[libspng](https://github.com/randy408/libspng) 0.7.4, built in: simple, modern C library for decoding and encoding
PNG images using `compat.zlib` (BSD-2-Clause). Upstream record:
[upstreams/libspng](../../upstreams/libspng/upstream.toml).

| Feature | Modules |
|---|---|
| `libspng` | `import mcpplibs.mwrap.libspng;`: `<spng.h>`, re-exporting `mcpplibs.mwrap.libspng.macros` |

The 3 version macros (`SPNG_VERSION_MAJOR`, `SPNG_VERSION_MINOR`, `SPNG_VERSION_PATCH`) live in
`mcpplibs::mwrap::libspng::macros` (no `macros.hpp` is needed).

```cpp
import std;
import mcpplibs.mwrap.libspng;

int main() {
    std::println("libspng {}", spng_version_string());
}
```

## What to know

- **GCC 16 `extern "C"` patch.** [patches/0001-std-headers-outside-extern-c.patch](patches/0001-std-headers-outside-extern-c.patch)
  moves `<stdlib.h>`, `<stdint.h>`, and `<stdio.h>` above `extern "C" {` in `spng.h` so GCC 16 libstdc++ keeps C++
  language linkage when mixed with `import std;`.
- **Not with `qpdf` or `libjpeg_turbo` in one program.** `mcpplibs.mwrap.libjpeg_turbo`, which `qpdf` uses too,
  compiles its own copy of libspng, so the two define the same `spng_*` symbols and the link fails.
- **Compat header test.** `compat.libspng` is authored in this repository (plain upstream URL, not yet in
  `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<spng.h>` before `import mcpplibs.mwrap.libspng;`
  names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py libspng`): encode/decode 2x2 RGBA PNG round-trip, `IHDR`
metadata, error strings, `tests/compat/`, macros, header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/libspng](../../templates/libspng).
