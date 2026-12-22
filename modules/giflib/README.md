# giflib

[GIFLIB](https://giflib.sourceforge.net/) 5.2.2, built in: reading and writing GIF images — a low-level record API
and a whole-file one (`DGifSlurp`, `EGifSpew`), animations through graphics control blocks, colour maps, from files,
descriptors or the caller's own read and write functions. `compat.giflib` builds the library's seven sources (MIT) from
the release archive, and these units make it a module. Upstream record: [upstreams/giflib](../../upstreams/giflib/upstream.toml).

| Feature | Modules |
|---|---|
| `giflib` | `import mcpplibs.mwrap.giflib;`: `gif_lib.h`, re-exporting `mcpplibs.mwrap.giflib.macros` |

The macros are in `mcpplibs::mwrap::giflib::macros`: the version, `GIF_OK` and `GIF_ERROR`, the `D_GIF_ERR_*` and
`E_GIF_ERR_*` codes, the stamps, the extension codes, the disposal modes, `NO_TRANSPARENT_COLOR`, the font size, and
`GIF_ASPECT_RATIO` as a `constexpr` function (upstream's expression, `n + 15/64`, unchanged). No macro has to stay one.

```cpp
import mcpplibs.mwrap.giflib;
using namespace mcpplibs::mwrap::giflib::macros;

int error = 0;
GifFileType* gif = EGifOpen(&out, write_bytes, &error);        // or EGifOpenFileName(path, false, &error)
gif->SWidth = w; gif->SHeight = h; gif->SColorMap = GifMakeMapObject(4, colours);
SavedImage* frame = GifMakeSavedImage(gif, nullptr);            // its RasterBits on the malloc heap
GraphicsControlBlock control{DISPOSE_BACKGROUND, false, 10, NO_TRANSPARENT_COLOR};
EGifGCBToSavedExtension(&control, gif, 0);
EGifSpew(gif);                                                  // writes, then closes and frees
```

## What to know

- **Memory is GIFLIB's.** `RasterBits` and colour maps are allocated with `malloc` and freed by `EGifSpew`,
  `EGifCloseFile` and `DGifCloseFile`; give them memory from `malloc`.
- **No quantizer.** A palette is the caller's: the utilities' `GifQuantizeBuffer` is not part of the library build.
- **Determinism.** The same frames and palette give the same bytes.

Tests: [tests/](tests) (`python3 tools/test_module.py giflib`): a two-frame animation written and read back in memory
(palette, pixels, delays, transparency, the same bytes twice), a stream that is not a GIF, colour maps, the macros, a
header mix, and a compat header test. Export audit: [surface.toml](surface.toml). Template: [templates/giflib](../../templates/giflib).
