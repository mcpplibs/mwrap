// The header and the module in one translation unit: the same entities, so a
// context created through one spelling is freed through the other.
#include <zstd.h>
import std;
import mcpplibs.mwrap.zstd;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest zstd_header_mix_test{"the zstd header mix", tag{"header mix"}, [] {
    ZSTD_CCtx* c = ::ZSTD_createCCtx();                          // the header's declaration
    const bool set = !ZSTD_isError(ZSTD_CCtx_setParameter(c, ZSTD_c_compressionLevel, ZSTD_CLEVEL_DEFAULT));
    const bool freed = ZSTD_freeCCtx(c) == 0;                    // the module's
    const bool same = &::ZSTD_compress == &ZSTD_compress;
    std::println("{}", set && freed && same ? "header and module agree" : "FAIL");
    expect(set && freed && same);
}};
