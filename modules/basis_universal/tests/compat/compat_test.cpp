// compat.basis_universal through <transcoder/basisu_transcoder.h>: built from the upstream sources and linked.
#include <transcoder/basisu_transcoder.h>

#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"the header's transcoder is linked", tag{"compat"}, [] {
    basist::basisu_transcoder_init();
    expect(basist::basisu_transcoder_supports_ktx2());
    expect(basist::basisu_transcoder_supports_ktx2_zstd());
    expect(eq(basist::basis_get_bytes_per_block_or_pixel(basist::transcoder_texture_format::cTFRGBA32), 4u));
    expect(eq(std::string_view{basist::basis_get_format_name(basist::transcoder_texture_format::cTFBC7_RGBA)}, "BC7_RGBA"));
}};
