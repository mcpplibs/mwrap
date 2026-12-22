# lodepng

[LodePNG](https://github.com/lvandeve/lodepng) (`0.0.0-95678a9`, 2026-12-09), built in: zero-dependency PNG image
encoder and decoder with both C and C++ (`namespace lodepng`) APIs (Zlib). Upstream record:
[upstreams/lodepng](../../upstreams/lodepng/upstream.toml).

| Feature | Modules |
|---|---|
| `lodepng` | `import mcpplibs.mwrap.lodepng;`: `<lodepng.h>` (C globals + `namespace lodepng`) |

Zero public macros and zero `macros.hpp` are needed.

```cpp
import std;
import mcpplibs.mwrap.lodepng;

int main() {
    std::vector<unsigned char> rgba = {255, 0, 0, 255};
    std::vector<unsigned char> png;
    unsigned err = lodepng::encode(png, rgba, 1, 1);
    std::println("err={} png_bytes={}", err, png.size());
}
```

## What to know

- **Dual C/C++ surface.** Both the C API (`lodepng_*`, `LodePNG*`, `LCT_*`) and the C++ `namespace lodepng` API
  are exported from `mcpplibs.mwrap.lodepng`.
- **Compat header test.** `compat.lodepng` is authored in this repository (plain upstream URL, not yet in
  `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<lodepng.h>` before `import mcpplibs.mwrap.lodepng;`
  names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py lodepng`): C++ `lodepng::encode`/`decode` round-trip, C
`lodepng_encode32`/`decode32` round-trip, `lodepng::State` inspection, error strings, `tests/compat/`, macros,
header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/lodepng](../../templates/lodepng).
