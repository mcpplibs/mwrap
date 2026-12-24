// compat.silk-codec through its headers: SKP_Silk_SDK is linked and called.
#include <SKP_Silk_SDK_API.h>

#include <cstddef>
#include <cstring>
#include <vector>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest silk_codec_compat_linked{"the library is linked", tag{"compat"}, [] {
    const char* version = SKP_Silk_SDK_get_version();
    expect(fatal(ne(version, nullptr)));
    expect(gt(std::strlen(version), std::size_t{0}));

    SKP_int32 enc_size = 0;
    expect(eq(SKP_Silk_SDK_Get_Encoder_Size(&enc_size), static_cast<int>(SKP_SILK_NO_ERROR)));
    expect(gt(enc_size, 0));

    std::vector<unsigned char> enc_state(static_cast<std::size_t>(enc_size));
    SKP_SILK_SDK_EncControlStruct enc_ctrl{};
    expect(eq(SKP_Silk_SDK_InitEncoder(enc_state.data(), &enc_ctrl), static_cast<int>(SKP_SILK_NO_ERROR)));

    SKP_int32 dec_size = 0;
    expect(eq(SKP_Silk_SDK_Get_Decoder_Size(&dec_size), static_cast<int>(SKP_SILK_NO_ERROR)));
    expect(gt(dec_size, 0));

    std::vector<unsigned char> dec_state(static_cast<std::size_t>(dec_size));
    expect(eq(SKP_Silk_SDK_InitDecoder(dec_state.data()), static_cast<int>(SKP_SILK_NO_ERROR)));
}};
