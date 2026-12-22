// mcpplibs.mwrap.nghttp2.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::nghttp2::macros (a named module cannot export a macro).
// Review every line: a macro that is not a constant expression needs `inline const`, one
// that is not a value at all moves to [skip] in surface.toml with its reason.
module;
#include <nghttp2/nghttp2.h>

namespace mwrap_nghttp2_capture {
inline constexpr auto value_NGHTTP2_CLEARTEXT_PROTO_VERSION_ID = (NGHTTP2_CLEARTEXT_PROTO_VERSION_ID);
inline constexpr auto value_NGHTTP2_CLEARTEXT_PROTO_VERSION_ID_LEN = (NGHTTP2_CLEARTEXT_PROTO_VERSION_ID_LEN);
inline constexpr auto value_NGHTTP2_CLIENT_MAGIC = (NGHTTP2_CLIENT_MAGIC);
inline constexpr auto value_NGHTTP2_CLIENT_MAGIC_LEN = (NGHTTP2_CLIENT_MAGIC_LEN);
inline constexpr auto value_NGHTTP2_DEFAULT_HEADER_TABLE_SIZE = (NGHTTP2_DEFAULT_HEADER_TABLE_SIZE);
inline constexpr auto value_NGHTTP2_DEFAULT_MAX_SETTINGS = (NGHTTP2_DEFAULT_MAX_SETTINGS);
inline constexpr auto value_NGHTTP2_DEFAULT_WEIGHT = (NGHTTP2_DEFAULT_WEIGHT);
inline constexpr auto value_NGHTTP2_EXTPRI_DEFAULT_URGENCY = (NGHTTP2_EXTPRI_DEFAULT_URGENCY);
inline constexpr auto value_NGHTTP2_EXTPRI_URGENCY_HIGH = (NGHTTP2_EXTPRI_URGENCY_HIGH);
inline constexpr auto value_NGHTTP2_EXTPRI_URGENCY_LEVELS = (NGHTTP2_EXTPRI_URGENCY_LEVELS);
inline constexpr auto value_NGHTTP2_EXTPRI_URGENCY_LOW = (NGHTTP2_EXTPRI_URGENCY_LOW);
inline constexpr auto value_NGHTTP2_INITIAL_CONNECTION_WINDOW_SIZE = (NGHTTP2_INITIAL_CONNECTION_WINDOW_SIZE);
inline constexpr auto value_NGHTTP2_INITIAL_MAX_CONCURRENT_STREAMS = (NGHTTP2_INITIAL_MAX_CONCURRENT_STREAMS);
inline constexpr auto value_NGHTTP2_INITIAL_WINDOW_SIZE = (NGHTTP2_INITIAL_WINDOW_SIZE);
inline constexpr auto value_NGHTTP2_MAX_WEIGHT = (NGHTTP2_MAX_WEIGHT);
inline constexpr auto value_NGHTTP2_MAX_WINDOW_SIZE = (NGHTTP2_MAX_WINDOW_SIZE);
inline constexpr auto value_NGHTTP2_MIN_WEIGHT = (NGHTTP2_MIN_WEIGHT);
inline constexpr auto value_NGHTTP2_PROTO_ALPN = (NGHTTP2_PROTO_ALPN);
inline constexpr auto value_NGHTTP2_PROTO_ALPN_LEN = (NGHTTP2_PROTO_ALPN_LEN);
inline constexpr auto value_NGHTTP2_PROTO_VERSION_ID = (NGHTTP2_PROTO_VERSION_ID);
inline constexpr auto value_NGHTTP2_PROTO_VERSION_ID_LEN = (NGHTTP2_PROTO_VERSION_ID_LEN);
inline constexpr auto value_NGHTTP2_VERSION = (NGHTTP2_VERSION);
inline constexpr auto value_NGHTTP2_VERSION_AGE = (NGHTTP2_VERSION_AGE);
inline constexpr auto value_NGHTTP2_VERSION_NUM = (NGHTTP2_VERSION_NUM);
}  // namespace mwrap_nghttp2_capture

#undef NGHTTP2_CLEARTEXT_PROTO_VERSION_ID
#undef NGHTTP2_CLEARTEXT_PROTO_VERSION_ID_LEN
#undef NGHTTP2_CLIENT_MAGIC
#undef NGHTTP2_CLIENT_MAGIC_LEN
#undef NGHTTP2_DEFAULT_HEADER_TABLE_SIZE
#undef NGHTTP2_DEFAULT_MAX_SETTINGS
#undef NGHTTP2_DEFAULT_WEIGHT
#undef NGHTTP2_EXTPRI_DEFAULT_URGENCY
#undef NGHTTP2_EXTPRI_URGENCY_HIGH
#undef NGHTTP2_EXTPRI_URGENCY_LEVELS
#undef NGHTTP2_EXTPRI_URGENCY_LOW
#undef NGHTTP2_INITIAL_CONNECTION_WINDOW_SIZE
#undef NGHTTP2_INITIAL_MAX_CONCURRENT_STREAMS
#undef NGHTTP2_INITIAL_WINDOW_SIZE
#undef NGHTTP2_MAX_WEIGHT
#undef NGHTTP2_MAX_WINDOW_SIZE
#undef NGHTTP2_MIN_WEIGHT
#undef NGHTTP2_PROTO_ALPN
#undef NGHTTP2_PROTO_ALPN_LEN
#undef NGHTTP2_PROTO_VERSION_ID
#undef NGHTTP2_PROTO_VERSION_ID_LEN
#undef NGHTTP2_VERSION
#undef NGHTTP2_VERSION_AGE
#undef NGHTTP2_VERSION_NUM

export module mcpplibs.mwrap.nghttp2.macros;

export namespace mcpplibs::mwrap::nghttp2::macros {
inline constexpr auto NGHTTP2_CLEARTEXT_PROTO_VERSION_ID = mwrap_nghttp2_capture::value_NGHTTP2_CLEARTEXT_PROTO_VERSION_ID;
inline constexpr auto NGHTTP2_CLEARTEXT_PROTO_VERSION_ID_LEN = mwrap_nghttp2_capture::value_NGHTTP2_CLEARTEXT_PROTO_VERSION_ID_LEN;
inline constexpr auto NGHTTP2_CLIENT_MAGIC = mwrap_nghttp2_capture::value_NGHTTP2_CLIENT_MAGIC;
inline constexpr auto NGHTTP2_CLIENT_MAGIC_LEN = mwrap_nghttp2_capture::value_NGHTTP2_CLIENT_MAGIC_LEN;
inline constexpr auto NGHTTP2_DEFAULT_HEADER_TABLE_SIZE = mwrap_nghttp2_capture::value_NGHTTP2_DEFAULT_HEADER_TABLE_SIZE;
inline constexpr auto NGHTTP2_DEFAULT_MAX_SETTINGS = mwrap_nghttp2_capture::value_NGHTTP2_DEFAULT_MAX_SETTINGS;
inline constexpr auto NGHTTP2_DEFAULT_WEIGHT = mwrap_nghttp2_capture::value_NGHTTP2_DEFAULT_WEIGHT;
inline constexpr auto NGHTTP2_EXTPRI_DEFAULT_URGENCY = mwrap_nghttp2_capture::value_NGHTTP2_EXTPRI_DEFAULT_URGENCY;
inline constexpr auto NGHTTP2_EXTPRI_URGENCY_HIGH = mwrap_nghttp2_capture::value_NGHTTP2_EXTPRI_URGENCY_HIGH;
inline constexpr auto NGHTTP2_EXTPRI_URGENCY_LEVELS = mwrap_nghttp2_capture::value_NGHTTP2_EXTPRI_URGENCY_LEVELS;
inline constexpr auto NGHTTP2_EXTPRI_URGENCY_LOW = mwrap_nghttp2_capture::value_NGHTTP2_EXTPRI_URGENCY_LOW;
inline constexpr auto NGHTTP2_INITIAL_CONNECTION_WINDOW_SIZE = mwrap_nghttp2_capture::value_NGHTTP2_INITIAL_CONNECTION_WINDOW_SIZE;
inline constexpr auto NGHTTP2_INITIAL_MAX_CONCURRENT_STREAMS = mwrap_nghttp2_capture::value_NGHTTP2_INITIAL_MAX_CONCURRENT_STREAMS;
inline constexpr auto NGHTTP2_INITIAL_WINDOW_SIZE = mwrap_nghttp2_capture::value_NGHTTP2_INITIAL_WINDOW_SIZE;
inline constexpr auto NGHTTP2_MAX_WEIGHT = mwrap_nghttp2_capture::value_NGHTTP2_MAX_WEIGHT;
inline constexpr auto NGHTTP2_MAX_WINDOW_SIZE = mwrap_nghttp2_capture::value_NGHTTP2_MAX_WINDOW_SIZE;
inline constexpr auto NGHTTP2_MIN_WEIGHT = mwrap_nghttp2_capture::value_NGHTTP2_MIN_WEIGHT;
inline constexpr auto NGHTTP2_PROTO_ALPN = mwrap_nghttp2_capture::value_NGHTTP2_PROTO_ALPN;
inline constexpr auto NGHTTP2_PROTO_ALPN_LEN = mwrap_nghttp2_capture::value_NGHTTP2_PROTO_ALPN_LEN;
inline constexpr auto NGHTTP2_PROTO_VERSION_ID = mwrap_nghttp2_capture::value_NGHTTP2_PROTO_VERSION_ID;
inline constexpr auto NGHTTP2_PROTO_VERSION_ID_LEN = mwrap_nghttp2_capture::value_NGHTTP2_PROTO_VERSION_ID_LEN;
inline constexpr auto NGHTTP2_VERSION = mwrap_nghttp2_capture::value_NGHTTP2_VERSION;
inline constexpr auto NGHTTP2_VERSION_AGE = mwrap_nghttp2_capture::value_NGHTTP2_VERSION_AGE;
inline constexpr auto NGHTTP2_VERSION_NUM = mwrap_nghttp2_capture::value_NGHTTP2_VERSION_NUM;
}  // namespace mcpplibs::mwrap::nghttp2::macros
