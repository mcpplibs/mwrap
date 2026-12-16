// A translation unit that includes the header and imports the module sees one
// set of entities: a transcoder made through the header is a transcoder to the
// module's names, and what the module cannot export (a table of internal
// linkage) is there through the header beside it.
#include <transcoder/basisu_transcoder.h>

import mcpplibs.mwrap.basis_universal;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest the_same_entities{"the header's declarations and the module's are one", tag{"header mix"}, [] {
    static_assert(std::is_same_v<basist::ktx2_transcoder, ::basist::ktx2_transcoder>);
    static_assert(mcpplibs::mwrap::basis_universal::basist::COLOR5_PAL0_PREV_HI == ::basist::COLOR5_PAL0_PREV_HI);
    expect(eq(sizeof(::basisu::g_huffman_sorted_codelength_codes), std::size_t{::basisu::cHuffmanTotalSortedCodelengthCodes}));
    expect(eq(basist::basis_get_bytes_per_block_or_pixel(basist::transcoder_texture_format::cTFRGBA32), 4u));
    expect(eq(std::string_view{basist::basis_get_format_name(basist::transcoder_texture_format::cTFBC7_RGBA)},
              std::string_view{::basist::basis_get_format_name(::basist::transcoder_texture_format::cTFBC7_RGBA)}));
}};
