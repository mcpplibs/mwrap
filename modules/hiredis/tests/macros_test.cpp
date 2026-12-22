#include <mwrap/hiredis/macros.hpp>

import std;
import mcpplibs.mwrap.hiredis;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::hiredis::macros;

static_assert(HIREDIS_MAJOR == 1);
static_assert(HIREDIS_MINOR == 5);
static_assert(HIREDIS_PATCH == 1);
static_assert(REDIS_OK == 0);
static_assert(REDIS_ERR == -1);
static_assert(REDIS_REPLY_STRING == 1);
static_assert(REDIS_REPLY_ARRAY == 2);
static_assert(REDIS_REPLY_PUSH == 12);
static_assert(SDS_TYPE_5_LEN(static_cast<unsigned char>(5u << SDS_TYPE_BITS)) == 5u);

UTest sds_hdr_macros{"SDS_HDR and SDS_HDR_VAR macros", tag{"macros"}, [] {
    sds s5 = sdsnew("abcdefgh");
    expect(fatal(s5 != nullptr));
    expect(eq(static_cast<int>(static_cast<unsigned char>(s5[-1]) & SDS_TYPE_MASK), SDS_TYPE_5));
    expect(eq(static_cast<std::size_t>(SDS_TYPE_5_LEN(static_cast<unsigned char>(s5[-1]))), std::size_t{8}));
    sdsfree(s5);

    sds s8 = sdsnew("0123456789012345678901234567890123456789");
    expect(fatal(s8 != nullptr));
    expect(eq(static_cast<int>(static_cast<unsigned char>(s8[-1]) & SDS_TYPE_MASK), SDS_TYPE_8));
    auto *hdr = SDS_HDR(8, s8);
    expect(eq(static_cast<std::size_t>(hdr->len), std::size_t{40}));
    SDS_HDR_VAR(8, s8);
    expect(sh == hdr);
    sdsfree(s8);
}};
