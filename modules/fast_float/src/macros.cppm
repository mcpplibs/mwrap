// mcpplibs.mwrap.fast_float.macros — portable version and SIMD feature macros of
// <fast_float/fast_float.h>, under their original names in mcpplibs::mwrap::fast_float::macros.
module;
#include <fast_float/fast_float.h>

namespace mwrap_fast_float_capture {
#ifdef FASTFLOAT_NEON
#define MWRAP_HAS_FASTFLOAT_NEON 1
inline constexpr auto value_FASTFLOAT_NEON = (FASTFLOAT_NEON);
#endif
#ifdef FASTFLOAT_SSE2
#define MWRAP_HAS_FASTFLOAT_SSE2 1
inline constexpr auto value_FASTFLOAT_SSE2 = (FASTFLOAT_SSE2);
#endif
inline constexpr auto value_FASTFLOAT_VERSION = (FASTFLOAT_VERSION);
inline constexpr auto value_FASTFLOAT_VERSION_MAJOR = (FASTFLOAT_VERSION_MAJOR);
inline constexpr auto value_FASTFLOAT_VERSION_MINOR = (FASTFLOAT_VERSION_MINOR);
inline constexpr auto value_FASTFLOAT_VERSION_PATCH = (FASTFLOAT_VERSION_PATCH);
inline constexpr auto value_FASTFLOAT_VERSION_STR = (FASTFLOAT_VERSION_STR);
}  // namespace mwrap_fast_float_capture

#undef FASTFLOAT_NEON
#undef FASTFLOAT_SSE2
#undef FASTFLOAT_VERSION
#undef FASTFLOAT_VERSION_MAJOR
#undef FASTFLOAT_VERSION_MINOR
#undef FASTFLOAT_VERSION_PATCH
#undef FASTFLOAT_VERSION_STR

export module mcpplibs.mwrap.fast_float.macros;

export namespace mcpplibs::mwrap::fast_float::macros {
#ifdef MWRAP_HAS_FASTFLOAT_NEON
inline constexpr auto FASTFLOAT_NEON = mwrap_fast_float_capture::value_FASTFLOAT_NEON;
#undef MWRAP_HAS_FASTFLOAT_NEON
#endif
#ifdef MWRAP_HAS_FASTFLOAT_SSE2
inline constexpr auto FASTFLOAT_SSE2 = mwrap_fast_float_capture::value_FASTFLOAT_SSE2;
#undef MWRAP_HAS_FASTFLOAT_SSE2
#endif
inline constexpr auto FASTFLOAT_VERSION = mwrap_fast_float_capture::value_FASTFLOAT_VERSION;
inline constexpr auto FASTFLOAT_VERSION_MAJOR = mwrap_fast_float_capture::value_FASTFLOAT_VERSION_MAJOR;
inline constexpr auto FASTFLOAT_VERSION_MINOR = mwrap_fast_float_capture::value_FASTFLOAT_VERSION_MINOR;
inline constexpr auto FASTFLOAT_VERSION_PATCH = mwrap_fast_float_capture::value_FASTFLOAT_VERSION_PATCH;
inline constexpr auto FASTFLOAT_VERSION_STR = mwrap_fast_float_capture::value_FASTFLOAT_VERSION_STR;
}  // namespace mcpplibs::mwrap::fast_float::macros
