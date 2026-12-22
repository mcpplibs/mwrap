// mcpplibs.mwrap.yyjson.macros — the value and computation macros of <yyjson.h>, under their
// original names in mcpplibs::mwrap::yyjson::macros (a named module cannot export a macro).
module;
#include <yyjson.h>

namespace mwrap_yyjson_capture {
inline constexpr auto value_YYJSON_PADDING_SIZE = (YYJSON_PADDING_SIZE);
inline constexpr auto value_YYJSON_READER_DEPTH_LIMIT = (YYJSON_READER_DEPTH_LIMIT);
inline constexpr auto value_YYJSON_RESERVED_BIT = (YYJSON_RESERVED_BIT);
inline constexpr auto value_YYJSON_RESERVED_MASK = (YYJSON_RESERVED_MASK);
inline constexpr auto value_YYJSON_SUBTYPE_BIT = (YYJSON_SUBTYPE_BIT);
inline constexpr auto value_YYJSON_SUBTYPE_FALSE = (YYJSON_SUBTYPE_FALSE);
inline constexpr auto value_YYJSON_SUBTYPE_MASK = (YYJSON_SUBTYPE_MASK);
inline constexpr auto value_YYJSON_SUBTYPE_NOESC = (YYJSON_SUBTYPE_NOESC);
inline constexpr auto value_YYJSON_SUBTYPE_NONE = (YYJSON_SUBTYPE_NONE);
inline constexpr auto value_YYJSON_SUBTYPE_REAL = (YYJSON_SUBTYPE_REAL);
inline constexpr auto value_YYJSON_SUBTYPE_SINT = (YYJSON_SUBTYPE_SINT);
inline constexpr auto value_YYJSON_SUBTYPE_TRUE = (YYJSON_SUBTYPE_TRUE);
inline constexpr auto value_YYJSON_SUBTYPE_UINT = (YYJSON_SUBTYPE_UINT);
inline constexpr auto value_YYJSON_TAG_BIT = (YYJSON_TAG_BIT);
inline constexpr auto value_YYJSON_TAG_MASK = (YYJSON_TAG_MASK);
inline constexpr auto value_YYJSON_TYPE_ARR = (YYJSON_TYPE_ARR);
inline constexpr auto value_YYJSON_TYPE_BIT = (YYJSON_TYPE_BIT);
inline constexpr auto value_YYJSON_TYPE_BOOL = (YYJSON_TYPE_BOOL);
inline constexpr auto value_YYJSON_TYPE_MASK = (YYJSON_TYPE_MASK);
inline constexpr auto value_YYJSON_TYPE_NONE = (YYJSON_TYPE_NONE);
inline constexpr auto value_YYJSON_TYPE_NULL = (YYJSON_TYPE_NULL);
inline constexpr auto value_YYJSON_TYPE_NUM = (YYJSON_TYPE_NUM);
inline constexpr auto value_YYJSON_TYPE_OBJ = (YYJSON_TYPE_OBJ);
inline constexpr auto value_YYJSON_TYPE_RAW = (YYJSON_TYPE_RAW);
inline constexpr auto value_YYJSON_TYPE_STR = (YYJSON_TYPE_STR);
inline constexpr auto value_YYJSON_VERSION_HEX = (YYJSON_VERSION_HEX);
inline constexpr auto value_YYJSON_VERSION_MAJOR = (YYJSON_VERSION_MAJOR);
inline constexpr auto value_YYJSON_VERSION_MINOR = (YYJSON_VERSION_MINOR);
inline constexpr auto value_YYJSON_VERSION_PATCH = (YYJSON_VERSION_PATCH);
inline constexpr auto value_YYJSON_VERSION_STRING = (YYJSON_VERSION_STRING);
inline constexpr auto value_YYJSON_WRITER_DEPTH_LIMIT = (YYJSON_WRITER_DEPTH_LIMIT);
inline constexpr auto value_YYJSON_WRITE_FP_FLAG_BITS = (YYJSON_WRITE_FP_FLAG_BITS);
inline constexpr auto value_YYJSON_WRITE_FP_PREC_BITS = (YYJSON_WRITE_FP_PREC_BITS);
inline constexpr auto value_YYJSON_WRITE_FP_TO_FLOAT = (YYJSON_WRITE_FP_TO_FLOAT);
}  // namespace mwrap_yyjson_capture

#undef YYJSON_PADDING_SIZE
#undef YYJSON_READER_DEPTH_LIMIT
#undef YYJSON_RESERVED_BIT
#undef YYJSON_RESERVED_MASK
#undef YYJSON_SUBTYPE_BIT
#undef YYJSON_SUBTYPE_FALSE
#undef YYJSON_SUBTYPE_MASK
#undef YYJSON_SUBTYPE_NOESC
#undef YYJSON_SUBTYPE_NONE
#undef YYJSON_SUBTYPE_REAL
#undef YYJSON_SUBTYPE_SINT
#undef YYJSON_SUBTYPE_TRUE
#undef YYJSON_SUBTYPE_UINT
#undef YYJSON_TAG_BIT
#undef YYJSON_TAG_MASK
#undef YYJSON_TYPE_ARR
#undef YYJSON_TYPE_BIT
#undef YYJSON_TYPE_BOOL
#undef YYJSON_TYPE_MASK
#undef YYJSON_TYPE_NONE
#undef YYJSON_TYPE_NULL
#undef YYJSON_TYPE_NUM
#undef YYJSON_TYPE_OBJ
#undef YYJSON_TYPE_RAW
#undef YYJSON_TYPE_STR
#undef YYJSON_VERSION_HEX
#undef YYJSON_VERSION_MAJOR
#undef YYJSON_VERSION_MINOR
#undef YYJSON_VERSION_PATCH
#undef YYJSON_VERSION_STRING
#undef YYJSON_WRITER_DEPTH_LIMIT
#undef YYJSON_WRITE_FP_FLAG_BITS
#undef YYJSON_WRITE_FP_PREC_BITS
#undef YYJSON_WRITE_FP_TO_FLOAT
#undef YYJSON_WRITE_FP_TO_FIXED

export module mcpplibs.mwrap.yyjson.macros;

export namespace mcpplibs::mwrap::yyjson::macros {
inline constexpr auto YYJSON_PADDING_SIZE = mwrap_yyjson_capture::value_YYJSON_PADDING_SIZE;
inline constexpr auto YYJSON_READER_DEPTH_LIMIT = mwrap_yyjson_capture::value_YYJSON_READER_DEPTH_LIMIT;
inline constexpr auto YYJSON_RESERVED_BIT = mwrap_yyjson_capture::value_YYJSON_RESERVED_BIT;
inline constexpr auto YYJSON_RESERVED_MASK = mwrap_yyjson_capture::value_YYJSON_RESERVED_MASK;
inline constexpr auto YYJSON_SUBTYPE_BIT = mwrap_yyjson_capture::value_YYJSON_SUBTYPE_BIT;
inline constexpr auto YYJSON_SUBTYPE_FALSE = mwrap_yyjson_capture::value_YYJSON_SUBTYPE_FALSE;
inline constexpr auto YYJSON_SUBTYPE_MASK = mwrap_yyjson_capture::value_YYJSON_SUBTYPE_MASK;
inline constexpr auto YYJSON_SUBTYPE_NOESC = mwrap_yyjson_capture::value_YYJSON_SUBTYPE_NOESC;
inline constexpr auto YYJSON_SUBTYPE_NONE = mwrap_yyjson_capture::value_YYJSON_SUBTYPE_NONE;
inline constexpr auto YYJSON_SUBTYPE_REAL = mwrap_yyjson_capture::value_YYJSON_SUBTYPE_REAL;
inline constexpr auto YYJSON_SUBTYPE_SINT = mwrap_yyjson_capture::value_YYJSON_SUBTYPE_SINT;
inline constexpr auto YYJSON_SUBTYPE_TRUE = mwrap_yyjson_capture::value_YYJSON_SUBTYPE_TRUE;
inline constexpr auto YYJSON_SUBTYPE_UINT = mwrap_yyjson_capture::value_YYJSON_SUBTYPE_UINT;
inline constexpr auto YYJSON_TAG_BIT = mwrap_yyjson_capture::value_YYJSON_TAG_BIT;
inline constexpr auto YYJSON_TAG_MASK = mwrap_yyjson_capture::value_YYJSON_TAG_MASK;
inline constexpr auto YYJSON_TYPE_ARR = mwrap_yyjson_capture::value_YYJSON_TYPE_ARR;
inline constexpr auto YYJSON_TYPE_BIT = mwrap_yyjson_capture::value_YYJSON_TYPE_BIT;
inline constexpr auto YYJSON_TYPE_BOOL = mwrap_yyjson_capture::value_YYJSON_TYPE_BOOL;
inline constexpr auto YYJSON_TYPE_MASK = mwrap_yyjson_capture::value_YYJSON_TYPE_MASK;
inline constexpr auto YYJSON_TYPE_NONE = mwrap_yyjson_capture::value_YYJSON_TYPE_NONE;
inline constexpr auto YYJSON_TYPE_NULL = mwrap_yyjson_capture::value_YYJSON_TYPE_NULL;
inline constexpr auto YYJSON_TYPE_NUM = mwrap_yyjson_capture::value_YYJSON_TYPE_NUM;
inline constexpr auto YYJSON_TYPE_OBJ = mwrap_yyjson_capture::value_YYJSON_TYPE_OBJ;
inline constexpr auto YYJSON_TYPE_RAW = mwrap_yyjson_capture::value_YYJSON_TYPE_RAW;
inline constexpr auto YYJSON_TYPE_STR = mwrap_yyjson_capture::value_YYJSON_TYPE_STR;
inline constexpr auto YYJSON_VERSION_HEX = mwrap_yyjson_capture::value_YYJSON_VERSION_HEX;
inline constexpr auto YYJSON_VERSION_MAJOR = mwrap_yyjson_capture::value_YYJSON_VERSION_MAJOR;
inline constexpr auto YYJSON_VERSION_MINOR = mwrap_yyjson_capture::value_YYJSON_VERSION_MINOR;
inline constexpr auto YYJSON_VERSION_PATCH = mwrap_yyjson_capture::value_YYJSON_VERSION_PATCH;
inline constexpr auto YYJSON_VERSION_STRING = mwrap_yyjson_capture::value_YYJSON_VERSION_STRING;
inline constexpr auto YYJSON_WRITER_DEPTH_LIMIT = mwrap_yyjson_capture::value_YYJSON_WRITER_DEPTH_LIMIT;
inline constexpr auto YYJSON_WRITE_FP_FLAG_BITS = mwrap_yyjson_capture::value_YYJSON_WRITE_FP_FLAG_BITS;
inline constexpr auto YYJSON_WRITE_FP_PREC_BITS = mwrap_yyjson_capture::value_YYJSON_WRITE_FP_PREC_BITS;
inline constexpr auto YYJSON_WRITE_FP_TO_FLOAT = mwrap_yyjson_capture::value_YYJSON_WRITE_FP_TO_FLOAT;

constexpr ::yyjson_write_flag YYJSON_WRITE_FP_TO_FIXED(uint32_t prec) noexcept {
    return static_cast<::yyjson_write_flag>(prec << (32 - 4));
}
}  // namespace mcpplibs::mwrap::yyjson::macros
