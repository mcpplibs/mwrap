// mcpplibs.mwrap.simdjson.macros — portable value macros and SIMDJSON_ROUNDUP_N from
// <simdjson.h>, under mcpplibs::mwrap::simdjson::macros (a named module cannot export macros).
module;
#include <simdjson.h>

namespace mwrap_simdjson_capture {
inline constexpr auto value_SIMDJSON_ALLOW_TRAILING_COMMAS = (SIMDJSON_ALLOW_TRAILING_COMMAS);
inline constexpr auto value_SIMDJSON_ENABLE_NAN_INF = (SIMDJSON_ENABLE_NAN_INF);
inline constexpr auto value_SIMDJSON_EXCEPTIONS = (SIMDJSON_EXCEPTIONS);
inline constexpr auto value_SIMDJSON_UTF8VALIDATION = (SIMDJSON_UTF8VALIDATION);
inline constexpr auto value_SIMDJSON_VERSION = (SIMDJSON_VERSION);
}  // namespace mwrap_simdjson_capture

#undef SIMDJSON_ALLOW_TRAILING_COMMAS
#undef SIMDJSON_ENABLE_NAN_INF
#undef SIMDJSON_EXCEPTIONS
#undef SIMDJSON_UTF8VALIDATION
#undef SIMDJSON_VERSION
#undef SIMDJSON_ROUNDUP_N

export module mcpplibs.mwrap.simdjson.macros;

export namespace mcpplibs::mwrap::simdjson::macros {
inline constexpr auto SIMDJSON_ALLOW_TRAILING_COMMAS = mwrap_simdjson_capture::value_SIMDJSON_ALLOW_TRAILING_COMMAS;
inline constexpr auto SIMDJSON_ENABLE_NAN_INF = mwrap_simdjson_capture::value_SIMDJSON_ENABLE_NAN_INF;
inline constexpr auto SIMDJSON_EXCEPTIONS = mwrap_simdjson_capture::value_SIMDJSON_EXCEPTIONS;
inline constexpr auto SIMDJSON_UTF8VALIDATION = mwrap_simdjson_capture::value_SIMDJSON_UTF8VALIDATION;
inline constexpr auto SIMDJSON_VERSION = mwrap_simdjson_capture::value_SIMDJSON_VERSION;

constexpr auto SIMDJSON_ROUNDUP_N(auto a, auto n) noexcept {
    return (a + (n - 1)) & ~(n - 1);
}
}  // namespace mcpplibs::mwrap::simdjson::macros
