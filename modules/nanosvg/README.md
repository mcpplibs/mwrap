# nanosvg

[NanoSVG](https://github.com/memononen/nanosvg) 2026.07.09 (`239e102e`), built in: simple C SVG parser that flattens
paths to cubic beziers, together with its scanline rasterizer (Zlib). `compat.nanosvg` compiles both
`NANOSVG_IMPLEMENTATION` and `NANOSVGRAST_IMPLEMENTATION` once into its library target, so consumers never define those
macros. Upstream record: [upstreams/nanosvg](../../upstreams/nanosvg/upstream.toml).

| Feature | Modules |
|---|---|
| `nanosvg` | `import mcpplibs.mwrap.nanosvg;`: `src/nanosvg.h` and `src/nanosvgrast.h` (`NSVG*` types/enumerators and `nsvg*` functions) |

No macros are part of the public headers; no `macros.hpp` or `.macros` module is needed.

```cpp
import std;
import mcpplibs.mwrap.nanosvg;

int main() {
    std::string svg = R"(<svg width="16" height="16"><rect x="2" y="2" width="12" height="12" fill="#ff0000"/></svg>)";
    NSVGimage* image = nsvgParse(svg.data(), "px", 96.0f);
    if (!image) {
        return 1;
    }
    NSVGrasterizer* rast = nsvgCreateRasterizer();
    std::vector<unsigned char> rgba(16 * 16 * 4, 0);
    nsvgRasterize(rast, image, 0.0f, 0.0f, 1.0f, rgba.data(), 16, 16, 16 * 4);
    std::println("size={}x{} center=({}, {}, {}, {})", image->width, image->height,
                 rgba[(8 * 16 + 8) * 4 + 0], rgba[(8 * 16 + 8) * 4 + 1],
                 rgba[(8 * 16 + 8) * 4 + 2], rgba[(8 * 16 + 8) * 4 + 3]);
    nsvgDeleteRasterizer(rast);
    nsvgDelete(image);
}
```

## What to know

- **Do not define `NANOSVG_IMPLEMENTATION` or `NANOSVGRAST_IMPLEMENTATION`.** `compat.nanosvg` already compiles both
  implementations into its static library; defining either macro again causes duplicate symbol link errors.
- **`nsvgParse` mutates its input buffer.** Pass a writable string buffer (such as `std::string::data()`), never a
  string literal.
- **No C++ classes in headers.** The `#ifdef __cplusplus` blocks only wrap `extern "C"`.
- **Every `#include` before the first `import`.** Including `<nanosvg.h>` and `<nanosvgrast.h>` alongside the module
  names the same entities ([the header-mix test](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py nanosvg`): `nsvgParse` (solid rect, stroke/cap/join/flags,
linear gradient), `nsvgDuplicatePath`, `nsvgCreateRasterizer` / `nsvgRasterize` (verifying RGBA pixels),
`nsvgParseFromFile`, `nsvgDelete` / `nsvgDeleteRasterizer`, and header mix.
Export audit: [surface.toml](surface.toml). Template: [templates/nanosvg](../../templates/nanosvg).
