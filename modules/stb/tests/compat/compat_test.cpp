// compat.stb through its headers, as upstream's README spells them: the implementations are in the package's
// library (no *_IMPLEMENTATION here), a picture is written and read, a rectangle packed, a font refused, a stream decoded.
#include <stb_image.h>
#include <stb_image_write.h>
#include <stb_rect_pack.h>
#include <stb_truetype.h>
#define STB_VORBIS_HEADER_ONLY
#include <stb_vorbis.c>
#include <stb_dxt.h>
#include <stb_perlin.h>

#include <vector>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest image_round_trip{"a picture is written and read back", tag{"compat"}, [] {
    const unsigned char px[4 * 4 * 3] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24,
                                         25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48};
    std::vector<unsigned char> file;
    expect(fatal(ne(stbi_write_png_to_func(
        [](void* ctx, void* data, int n) {
            auto& f = *static_cast<std::vector<unsigned char>*>(ctx);
            f.insert(f.end(), static_cast<unsigned char*>(data), static_cast<unsigned char*>(data) + n);
        },
        &file, 4, 4, 3, px, 12), 0)));
    int w = 0, h = 0, c = 0;
    stbi_uc* data = stbi_load_from_memory(file.data(), static_cast<int>(file.size()), &w, &h, &c, 0);
    expect(fatal(ne(data, nullptr)));
    expect(eq(w, 4));
    expect(eq(h, 4));
    expect(eq(c, 3));
    for (int i = 0; i < 48; ++i) expect(eq(data[i], px[i]));
    stbi_image_free(data);
}};

UTest rect_pack{"a rectangle is packed", tag{"compat"}, [] {
    stbrp_node nodes[32];
    stbrp_context context;
    stbrp_init_target(&context, 32, 32, nodes, 32);
    stbrp_rect rect{};
    rect.w = 10;
    rect.h = 12;
    expect(ne(stbrp_pack_rects(&context, &rect, 1), 0));
    expect(ne(rect.was_packed, 0));
}};

UTest font_refused{"bytes that are no font are refused", tag{"compat"}, [] {
    const unsigned char junk[64] = {};
    stbtt_fontinfo info;
    expect(eq(stbtt_InitFont(&info, junk, 0), 0));
}};

UTest vorbis_refused{"bytes that are no stream are refused", tag{"compat"}, [] {
    const unsigned char junk[64] = {};
    int error = 0;
    expect(eq(stb_vorbis_open_memory(junk, 64, &error, nullptr), nullptr));
    expect(eq(error, VORBIS_missing_capture_pattern));
}};

UTest dxt_and_perlin{"a block is compressed and noise is zero on the lattice", tag{"compat"}, [] {
    unsigned char px[64], block[8];
    for (int i = 0; i < 64; ++i) px[i] = 255;
    stb_compress_dxt_block(block, px, 0, STB_DXT_NORMAL);
    expect(eq(block[0], static_cast<unsigned char>(0xFF)));  // white is 0xFFFF in 5:6:5
    expect(eq(block[1], static_cast<unsigned char>(0xFF)));
    expect(near(stb_perlin_noise3(3, 4, 5, 0, 0, 0), 0.0f, 1e-6f));
}};
