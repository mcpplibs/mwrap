# stb

[stb](https://github.com/nothings/stb) 2026.12.11, built in: Sean Barrett's single-file libraries, public domain or MIT.
The implementation is `compat.stb@2026.12.11`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/stb](../../upstreams/stb/upstream.toml).

| Feature | What it adds |
|---|---|
| `stb` | the modules below |

Seven of the repository's headers are wrapped, the ones with a compiled interface:

| Header | Version | What it does |
|---|---|---|
| `stb_image.h` | 2.34 | image decoding: JPEG, PNG, TGA, BMP, PSD, GIF, HDR, PIC, PNM (`stbi_load_from_memory`, `stbi_load`, ...) |
| `stb_image_write.h` | 1.19 | image writing: PNG, JPEG, BMP, TGA, HDR (`stbi_write_png`, `stbi_write_png_to_func`, ...) |
| `stb_truetype.h` | 1.28 | TrueType / OpenType parsing, glyph rasterisation and atlas baking (`stbtt_InitFont`, `stbtt_GetCodepointBitmap`, ...) |
| `stb_rect_pack.h` | 1.02 | 2D rectangle packing for atlases (`stbrp_pack_rects`) |
| `stb_vorbis.c` | 1.25 | Ogg Vorbis decoding (`stb_vorbis_open_memory`, `stb_vorbis_decode_filename`, ...) |
| `stb_dxt.h` | 1.13 | DXT1 / DXT5 / BC4 / BC5 block compression (`stb_compress_dxt_block`) |
| `stb_perlin.h` | 0.6 | Perlin noise (`stb_perlin_noise3`, `stb_perlin_fbm_noise3`, ...) |

Not wrapped: `stb_ds.h`, `stb_textedit.h`, `stb_c_lexer.h`, `stb_easy_font.h` and the rest, which are driven by macros or by
macros the user defines; `stb_image_resize` and `stb_sprintf`, which upstream moved to repositories of their own.

Modules:

- [`import mcpplibs.mwrap.stb;`](src/stb.cppm)
- [`import mcpplibs.mwrap.stb.macros;`](src/macros.cppm)

One module holds all seven headers; every name is upstream's own (`stbi_load_from_memory`, `stbtt_fontinfo`, `STBI_rgb_alpha`).
The constants (`STBI_VERSION`, `STB_DXT_HIGHQUAL`, `STBTT_MACSTYLE_BOLD`, ...) and `STBTT_POINT_SIZE` are in
`mcpplibs::mwrap::stb::macros`. No macro had to stay a macro, so there is no `<mwrap/stb/macros.hpp>`.

```cpp
import std;
import mcpplibs.mwrap.stb;

int main() {
    int w = 0, h = 0, comp = 0;
    stbi_uc* pixels = stbi_load("photo.png", &w, &h, &comp, STBI_rgb_alpha);   // STBI_rgb_alpha: an enumerator
    if (pixels) { std::println("{}x{}", w, h); stbi_image_free(pixels); }
}
```

Things that differ from using the headers by hand:

- **Never define `STB_*_IMPLEMENTATION`.** The implementations are compiled into `compat.stb`, once; defining one again in your own
  file duplicates every symbol. Every format and every stdio entry point is on (upstream's defaults); the selection macros
  (`STBI_NO_PNG`, `STBI_ONLY_JPEG`, `STBI_MALLOC`, ...) are not available.
- `stb_vorbis.c` is read as a header (`STB_VORBIS_HEADER_ONLY`); if you include it yourself beside the import, define that first.
- **Hostile input.** Upstream says so itself: stb libraries are not hardened against it (`stb_truetype` does not validate a font's
  tables, `stb_image` and `stb_vorbis` have a long history of fuzzer findings). Decode only data you trust, or sandbox it.
- `stb` upstream has no tags or releases; the version here is the date of the pinned commit.

Templates: [`stb`](../../templates/stb) (`mcpp new app --template mcpplibs.mwrap@<version>:stb`).

Tests: [tests/](tests) (`python3 tools/test_module.py stb`); [tests/compat](tests/compat) is the descriptor's own header test.
The TrueType test builds a two-glyph font in memory, so no third-party font file is shipped; the Vorbis test decodes
[tests/data/tone.ogg](tests/data/README.md).

Upstream's [CONTRIBUTING.md](https://github.com/nothings/stb/blob/master/CONTRIBUTING.md) does not accept code, issues or pull
requests made with the help of AI. This wrapper is downstream of stb and sends nothing to it; do not report problems to
nothings/stb on the strength of an AI's analysis.
