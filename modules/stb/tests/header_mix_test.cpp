// The raw headers and the import in one translation unit (the headers first): the module's names are the
// very same entities as the headers'. A consumer of compat.stb includes <stb_image.h> as upstream says; this
// is what it still gets when it also imports the module.
#include <stb_image.h>
#include <stb_image_write.h>
#include <stb_rect_pack.h>
#include <stb_truetype.h>
#define STB_VORBIS_HEADER_ONLY
#include <stb_vorbis.c>

import std;
import mcpplibs.mwrap.stb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest same_entities{"the header's declarations and the module's are one", tag{"header mix"}, [] {
    static_assert(std::is_same_v<decltype(&::stbi_load_from_memory), decltype(&stbi_load_from_memory)>);
    static_assert(std::is_same_v<::stbi_io_callbacks, stbi_io_callbacks>);
    static_assert(std::is_same_v<::stbtt_fontinfo, stbtt_fontinfo> && sizeof(::stbrp_context) == sizeof(stbrp_context));
    static_assert(std::is_same_v<::stb_vorbis_info, stb_vorbis_info>);
    expect(eq(&::stbi_write_png_to_func, &stbi_write_png_to_func));
    expect(eq(&::stb_vorbis_open_memory, &stb_vorbis_open_memory));
    // The enumerators are the headers' own.
    static_assert(::STBI_rgb == 3 && STBI_rgb == 3);
    // The macros a C++ entity cannot be work beside them.
    expect(eq(STBI_VERSION, 1));
    expect(eq(STBTT_POINT_SIZE(5), -5));
}};

UTest header_decode_module_agree{"a picture written through the header is read through the module", tag{"header mix"}, [] {
    std::vector<unsigned char> file;
    const unsigned char px[3] = {1, 2, 3};
    ::stbi_write_png_to_func(
        [](void* ctx, void* data, int n) {
            auto& f = *static_cast<std::vector<unsigned char>*>(ctx);
            f.insert(f.end(), static_cast<unsigned char*>(data), static_cast<unsigned char*>(data) + n);
        },
        &file, 1, 1, 3, px, 3);
    int w = 0, h = 0, c = 0;
    stbi_uc* data = stbi_load_from_memory(file.data(), static_cast<int>(file.size()), &w, &h, &c, 0);
    expect(fatal(ne(data, nullptr)));
    expect(eq(data[2], static_cast<unsigned char>(3)));
    ::stbi_image_free(data);
}};
