#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

import mcpplibs.mwrap.silk_codec;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace macros = mcpplibs::mwrap::silk_codec::macros;

static_assert(macros::SILK_MAX_FRAMES_PER_PACKET == 5);
static_assert(macros::SKP_SILK_NO_ERROR == 0);
static_assert(macros::SKP_SILK_DEC_PAYLOAD_ERROR == -12);
static_assert(macros::SKP_TRUE == 1 && macros::SKP_FALSE == 0);

UTest silk_codec_smoke_test{"silk_codec version and encoder/decoder init", tag{"smoke"}, [] {
    const char* version = SKP_Silk_SDK_get_version();
    expect(ne(version, nullptr));
    expect(gt(std::strlen(version), std::size_t{0}));

    macros::SKP_int32 enc_size = 0;
    expect(eq(SKP_Silk_SDK_Get_Encoder_Size(&enc_size), macros::SKP_SILK_NO_ERROR));
    expect(gt(enc_size, 0));

    std::vector<unsigned char> enc_state(static_cast<std::size_t>(enc_size));
    SKP_SILK_SDK_EncControlStruct enc_ctrl{};
    expect(eq(SKP_Silk_SDK_InitEncoder(enc_state.data(), &enc_ctrl), macros::SKP_SILK_NO_ERROR));

    macros::SKP_int32 dec_size = 0;
    expect(eq(SKP_Silk_SDK_Get_Decoder_Size(&dec_size), macros::SKP_SILK_NO_ERROR));
    expect(gt(dec_size, 0));

    std::vector<unsigned char> dec_state(static_cast<std::size_t>(dec_size));
    expect(eq(SKP_Silk_SDK_InitDecoder(dec_state.data()), macros::SKP_SILK_NO_ERROR));
}};
