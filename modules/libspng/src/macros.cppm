// mcpplibs.mwrap.libspng.macros — version macros of <spng.h>, under their original names in
// mcpplibs::mwrap::libspng::macros (a named module cannot export a macro).
module;
#include <spng.h>

namespace mwrap_libspng_capture {
inline constexpr auto value_SPNG_VERSION_MAJOR = (SPNG_VERSION_MAJOR);
inline constexpr auto value_SPNG_VERSION_MINOR = (SPNG_VERSION_MINOR);
inline constexpr auto value_SPNG_VERSION_PATCH = (SPNG_VERSION_PATCH);
}  // namespace mwrap_libspng_capture

#undef SPNG_VERSION_MAJOR
#undef SPNG_VERSION_MINOR
#undef SPNG_VERSION_PATCH

export module mcpplibs.mwrap.libspng.macros;

export namespace mcpplibs::mwrap::libspng::macros {
inline constexpr auto SPNG_VERSION_MAJOR = mwrap_libspng_capture::value_SPNG_VERSION_MAJOR;
inline constexpr auto SPNG_VERSION_MINOR = mwrap_libspng_capture::value_SPNG_VERSION_MINOR;
inline constexpr auto SPNG_VERSION_PATCH = mwrap_libspng_capture::value_SPNG_VERSION_PATCH;
}  // namespace mcpplibs::mwrap::libspng::macros
