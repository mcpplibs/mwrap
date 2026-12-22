# qoi

[QOI](https://github.com/phoboslab/qoi) (`0.0.0-ffb2d2c`, 2026-09-27), built in: Quite OK Image Format lossless
RGB/RGBA image encoder and decoder (MIT). Upstream record: [upstreams/qoi](../../upstreams/qoi/upstream.toml).

| Feature | Modules |
|---|---|
| `qoi` | `import mcpplibs.mwrap.qoi;`: `<qoi.h>`, re-exporting `mcpplibs.mwrap.qoi.macros` |

`QOI_SRGB` and `QOI_LINEAR` live in `mcpplibs::mwrap::qoi::macros` (no `macros.hpp` is needed).

```cpp
import std;
import mcpplibs.mwrap.qoi;

int main() {
    using mcpplibs::mwrap::qoi::macros::QOI_SRGB;
    const unsigned char px[4] = {255, 0, 128, 255};
    qoi_desc d{1, 1, 4, QOI_SRGB};
    int len = 0;
    void* buf = qoi_encode(px, &d, &len);
    std::println("encoded {} bytes", len);
    std::free(buf);
}
```

## What to know

- **Compat header test.** `compat.qoi` is authored in this repository (plain upstream URL, not yet in `mcpp-index`)
  and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<qoi.h>` before `import mcpplibs.mwrap.qoi;` names
  the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py qoi`): memory encode/decode RGBA & RGB round-trip,
`qoi_write`/`qoi_read` file round-trip, `tests/compat/`, macros, header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/qoi](../../templates/qoi).
