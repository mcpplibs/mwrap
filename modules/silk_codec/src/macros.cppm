// mcpplibs.mwrap.silk_codec.macros --- the macros of SKP_Silk_SDK headers that are
// constants or types, under their original names in mcpplibs::mwrap::silk_codec::macros,
// each equal to the macro where the module is built (a named module cannot export a macro).
module;
#include <SKP_Silk_SDK_API.h>

namespace mwrap_silk_codec_capture {
inline constexpr auto value_SILK_MAX_FRAMES_PER_PACKET = (SILK_MAX_FRAMES_PER_PACKET);
inline constexpr auto value_SKP_SILK_NO_ERROR = (SKP_SILK_NO_ERROR);
inline constexpr auto value_SKP_SILK_ENC_INPUT_INVALID_NO_OF_SAMPLES = (SKP_SILK_ENC_INPUT_INVALID_NO_OF_SAMPLES);
inline constexpr auto value_SKP_SILK_ENC_FS_NOT_SUPPORTED = (SKP_SILK_ENC_FS_NOT_SUPPORTED);
inline constexpr auto value_SKP_SILK_ENC_PACKET_SIZE_NOT_SUPPORTED = (SKP_SILK_ENC_PACKET_SIZE_NOT_SUPPORTED);
inline constexpr auto value_SKP_SILK_ENC_PAYLOAD_BUF_TOO_SHORT = (SKP_SILK_ENC_PAYLOAD_BUF_TOO_SHORT);
inline constexpr auto value_SKP_SILK_ENC_INVALID_LOSS_RATE = (SKP_SILK_ENC_INVALID_LOSS_RATE);
inline constexpr auto value_SKP_SILK_ENC_INVALID_COMPLEXITY_SETTING = (SKP_SILK_ENC_INVALID_COMPLEXITY_SETTING);
inline constexpr auto value_SKP_SILK_ENC_INVALID_INBAND_FEC_SETTING = (SKP_SILK_ENC_INVALID_INBAND_FEC_SETTING);
inline constexpr auto value_SKP_SILK_ENC_INVALID_DTX_SETTING = (SKP_SILK_ENC_INVALID_DTX_SETTING);
inline constexpr auto value_SKP_SILK_ENC_INTERNAL_ERROR = (SKP_SILK_ENC_INTERNAL_ERROR);
inline constexpr auto value_SKP_SILK_DEC_INVALID_SAMPLING_FREQUENCY = (SKP_SILK_DEC_INVALID_SAMPLING_FREQUENCY);
inline constexpr auto value_SKP_SILK_DEC_PAYLOAD_TOO_LARGE = (SKP_SILK_DEC_PAYLOAD_TOO_LARGE);
inline constexpr auto value_SKP_SILK_DEC_PAYLOAD_ERROR = (SKP_SILK_DEC_PAYLOAD_ERROR);
inline constexpr auto value_SKP_USE_DOUBLE_PRECISION_FLOATS = (SKP_USE_DOUBLE_PRECISION_FLOATS);
inline constexpr auto value_SKP_TRUE = (SKP_TRUE);
inline constexpr auto value_SKP_FALSE = (SKP_FALSE);
inline constexpr auto value_SKP_float_MAX = (SKP_float_MAX);
inline constexpr auto value_SKP_int64_MAX = (SKP_int64_MAX);
inline constexpr auto value_SKP_int64_MIN = (SKP_int64_MIN);
inline constexpr auto value_SKP_int32_MAX = (SKP_int32_MAX);
inline constexpr auto value_SKP_int32_MIN = (SKP_int32_MIN);
inline constexpr auto value_SKP_int16_MAX = (SKP_int16_MAX);
inline constexpr auto value_SKP_int16_MIN = (SKP_int16_MIN);
inline constexpr auto value_SKP_int8_MAX = (SKP_int8_MAX);
inline constexpr auto value_SKP_int8_MIN = (SKP_int8_MIN);
inline constexpr auto value_SKP_uint32_MAX = (SKP_uint32_MAX);
inline constexpr auto value_SKP_uint32_MIN = (SKP_uint32_MIN);
inline constexpr auto value_SKP_uint16_MAX = (SKP_uint16_MAX);
inline constexpr auto value_SKP_uint16_MIN = (SKP_uint16_MIN);
inline constexpr auto value_SKP_uint8_MAX = (SKP_uint8_MAX);
inline constexpr auto value_SKP_uint8_MIN = (SKP_uint8_MIN);

using type_SKP_int = SKP_int;
using type_SKP_int64 = SKP_int64;
using type_SKP_int32 = SKP_int32;
using type_SKP_int16 = SKP_int16;
using type_SKP_int8 = SKP_int8;
using type_SKP_uint = SKP_uint;
using type_SKP_uint64 = SKP_uint64;
using type_SKP_uint32 = SKP_uint32;
using type_SKP_uint16 = SKP_uint16;
using type_SKP_uint8 = SKP_uint8;
using type_SKP_int_ptr_size = SKP_int_ptr_size;
using type_SKP_float = SKP_float;
} // namespace mwrap_silk_codec_capture

#undef SILK_MAX_FRAMES_PER_PACKET
#undef SKP_SILK_NO_ERROR
#undef SKP_SILK_ENC_INPUT_INVALID_NO_OF_SAMPLES
#undef SKP_SILK_ENC_FS_NOT_SUPPORTED
#undef SKP_SILK_ENC_PACKET_SIZE_NOT_SUPPORTED
#undef SKP_SILK_ENC_PAYLOAD_BUF_TOO_SHORT
#undef SKP_SILK_ENC_INVALID_LOSS_RATE
#undef SKP_SILK_ENC_INVALID_COMPLEXITY_SETTING
#undef SKP_SILK_ENC_INVALID_INBAND_FEC_SETTING
#undef SKP_SILK_ENC_INVALID_DTX_SETTING
#undef SKP_SILK_ENC_INTERNAL_ERROR
#undef SKP_SILK_DEC_INVALID_SAMPLING_FREQUENCY
#undef SKP_SILK_DEC_PAYLOAD_TOO_LARGE
#undef SKP_SILK_DEC_PAYLOAD_ERROR
#undef SKP_USE_DOUBLE_PRECISION_FLOATS
#undef SKP_TRUE
#undef SKP_FALSE
#undef SKP_float_MAX
#undef SKP_int64_MAX
#undef SKP_int64_MIN
#undef SKP_int32_MAX
#undef SKP_int32_MIN
#undef SKP_int16_MAX
#undef SKP_int16_MIN
#undef SKP_int8_MAX
#undef SKP_int8_MIN
#undef SKP_uint32_MAX
#undef SKP_uint32_MIN
#undef SKP_uint16_MAX
#undef SKP_uint16_MIN
#undef SKP_uint8_MAX
#undef SKP_uint8_MIN
#undef SKP_int
#undef SKP_int64
#undef SKP_int32
#undef SKP_int16
#undef SKP_int8
#undef SKP_uint
#undef SKP_uint64
#undef SKP_uint32
#undef SKP_uint16
#undef SKP_uint8
#undef SKP_int_ptr_size
#undef SKP_float

export module mcpplibs.mwrap.silk_codec.macros;

export namespace mcpplibs::mwrap::silk_codec::macros {
inline constexpr auto SILK_MAX_FRAMES_PER_PACKET = mwrap_silk_codec_capture::value_SILK_MAX_FRAMES_PER_PACKET;
inline constexpr auto SKP_SILK_NO_ERROR = mwrap_silk_codec_capture::value_SKP_SILK_NO_ERROR;
inline constexpr auto SKP_SILK_ENC_INPUT_INVALID_NO_OF_SAMPLES = mwrap_silk_codec_capture::value_SKP_SILK_ENC_INPUT_INVALID_NO_OF_SAMPLES;
inline constexpr auto SKP_SILK_ENC_FS_NOT_SUPPORTED = mwrap_silk_codec_capture::value_SKP_SILK_ENC_FS_NOT_SUPPORTED;
inline constexpr auto SKP_SILK_ENC_PACKET_SIZE_NOT_SUPPORTED = mwrap_silk_codec_capture::value_SKP_SILK_ENC_PACKET_SIZE_NOT_SUPPORTED;
inline constexpr auto SKP_SILK_ENC_PAYLOAD_BUF_TOO_SHORT = mwrap_silk_codec_capture::value_SKP_SILK_ENC_PAYLOAD_BUF_TOO_SHORT;
inline constexpr auto SKP_SILK_ENC_INVALID_LOSS_RATE = mwrap_silk_codec_capture::value_SKP_SILK_ENC_INVALID_LOSS_RATE;
inline constexpr auto SKP_SILK_ENC_INVALID_COMPLEXITY_SETTING = mwrap_silk_codec_capture::value_SKP_SILK_ENC_INVALID_COMPLEXITY_SETTING;
inline constexpr auto SKP_SILK_ENC_INVALID_INBAND_FEC_SETTING = mwrap_silk_codec_capture::value_SKP_SILK_ENC_INVALID_INBAND_FEC_SETTING;
inline constexpr auto SKP_SILK_ENC_INVALID_DTX_SETTING = mwrap_silk_codec_capture::value_SKP_SILK_ENC_INVALID_DTX_SETTING;
inline constexpr auto SKP_SILK_ENC_INTERNAL_ERROR = mwrap_silk_codec_capture::value_SKP_SILK_ENC_INTERNAL_ERROR;
inline constexpr auto SKP_SILK_DEC_INVALID_SAMPLING_FREQUENCY = mwrap_silk_codec_capture::value_SKP_SILK_DEC_INVALID_SAMPLING_FREQUENCY;
inline constexpr auto SKP_SILK_DEC_PAYLOAD_TOO_LARGE = mwrap_silk_codec_capture::value_SKP_SILK_DEC_PAYLOAD_TOO_LARGE;
inline constexpr auto SKP_SILK_DEC_PAYLOAD_ERROR = mwrap_silk_codec_capture::value_SKP_SILK_DEC_PAYLOAD_ERROR;
inline constexpr auto SKP_USE_DOUBLE_PRECISION_FLOATS = mwrap_silk_codec_capture::value_SKP_USE_DOUBLE_PRECISION_FLOATS;
inline constexpr auto SKP_TRUE = mwrap_silk_codec_capture::value_SKP_TRUE;
inline constexpr auto SKP_FALSE = mwrap_silk_codec_capture::value_SKP_FALSE;
inline constexpr auto SKP_float_MAX = mwrap_silk_codec_capture::value_SKP_float_MAX;
inline constexpr auto SKP_int64_MAX = mwrap_silk_codec_capture::value_SKP_int64_MAX;
inline constexpr auto SKP_int64_MIN = mwrap_silk_codec_capture::value_SKP_int64_MIN;
inline constexpr auto SKP_int32_MAX = mwrap_silk_codec_capture::value_SKP_int32_MAX;
inline constexpr auto SKP_int32_MIN = mwrap_silk_codec_capture::value_SKP_int32_MIN;
inline constexpr auto SKP_int16_MAX = mwrap_silk_codec_capture::value_SKP_int16_MAX;
inline constexpr auto SKP_int16_MIN = mwrap_silk_codec_capture::value_SKP_int16_MIN;
inline constexpr auto SKP_int8_MAX = mwrap_silk_codec_capture::value_SKP_int8_MAX;
inline constexpr auto SKP_int8_MIN = mwrap_silk_codec_capture::value_SKP_int8_MIN;
inline constexpr auto SKP_uint32_MAX = mwrap_silk_codec_capture::value_SKP_uint32_MAX;
inline constexpr auto SKP_uint32_MIN = mwrap_silk_codec_capture::value_SKP_uint32_MIN;
inline constexpr auto SKP_uint16_MAX = mwrap_silk_codec_capture::value_SKP_uint16_MAX;
inline constexpr auto SKP_uint16_MIN = mwrap_silk_codec_capture::value_SKP_uint16_MIN;
inline constexpr auto SKP_uint8_MAX = mwrap_silk_codec_capture::value_SKP_uint8_MAX;
inline constexpr auto SKP_uint8_MIN = mwrap_silk_codec_capture::value_SKP_uint8_MIN;

using SKP_int = mwrap_silk_codec_capture::type_SKP_int;
using SKP_int64 = mwrap_silk_codec_capture::type_SKP_int64;
using SKP_int32 = mwrap_silk_codec_capture::type_SKP_int32;
using SKP_int16 = mwrap_silk_codec_capture::type_SKP_int16;
using SKP_int8 = mwrap_silk_codec_capture::type_SKP_int8;
using SKP_uint = mwrap_silk_codec_capture::type_SKP_uint;
using SKP_uint64 = mwrap_silk_codec_capture::type_SKP_uint64;
using SKP_uint32 = mwrap_silk_codec_capture::type_SKP_uint32;
using SKP_uint16 = mwrap_silk_codec_capture::type_SKP_uint16;
using SKP_uint8 = mwrap_silk_codec_capture::type_SKP_uint8;
using SKP_int_ptr_size = mwrap_silk_codec_capture::type_SKP_int_ptr_size;
using SKP_float = mwrap_silk_codec_capture::type_SKP_float;
} // namespace mcpplibs::mwrap::silk_codec::macros
