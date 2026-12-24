// mcpplibs.mwrap.silk_codec --- SKP_Silk_SDK (foyoux/silk-codec 2022.1.23) as a C++ module.
// Every exported name is the upstream entity of SKP_Silk_SDK_API.h, unchanged, in the global
// namespace where upstream declares it; the root also re-exports the macro mapping.
// The implementation is compat.silk-codec 2022.1.23.
module;
#include <SKP_Silk_SDK_API.h>

export module mcpplibs.mwrap.silk_codec;

export import mcpplibs.mwrap.silk_codec.macros;

export using ::SKP_SILK_SDK_DecControlStruct;
export using ::SKP_SILK_SDK_EncControlStruct;
export using ::SKP_Silk_SDK_Decode;
export using ::SKP_Silk_SDK_Encode;
export using ::SKP_Silk_SDK_Get_Decoder_Size;
export using ::SKP_Silk_SDK_Get_Encoder_Size;
export using ::SKP_Silk_SDK_InitDecoder;
export using ::SKP_Silk_SDK_InitEncoder;
export using ::SKP_Silk_SDK_QueryEncoder;
export using ::SKP_Silk_SDK_get_TOC;
export using ::SKP_Silk_SDK_get_version;
export using ::SKP_Silk_SDK_search_for_LBRR;
export using ::SKP_Silk_TOC_struct;
