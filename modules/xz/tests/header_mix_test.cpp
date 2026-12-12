// The header and the module in one translation unit: the same entities, so a
// stream set up through one spelling is ended through the other.
//
// A unit that includes the upstream header itself shares the configuration compat.xz
// is compiled with (<mwrap/xz/macros.hpp> states it too): the library is static.
#ifndef LZMA_API_STATIC
#define LZMA_API_STATIC
#endif
#include <lzma.h>
import std;
import mcpplibs.mwrap.xz;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest xz_header_mix_test{"the xz header mix", tag{"header mix"}, [] {
    lzma_stream s = LZMA_STREAM_INIT;                                 // the header's macro
    const bool init = ::lzma_easy_encoder(&s, LZMA_PRESET_DEFAULT, LZMA_CHECK_CRC64) == LZMA_OK;
    lzma_end(&s);                                                     // the module's
    const bool same = &::lzma_code == &lzma_code;
    std::println("{}", init && same ? "header and module agree" : "FAIL");
    expect(init && same);
}};
