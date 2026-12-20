// mcpplibs.mwrap.llhttp.macros — the macros of <llhttp.h> that are values, under their original names in
// mcpplibs::mwrap::llhttp::macros (a named module cannot export a macro): the version and the number of methods.
// The X-macro tables (HTTP_METHOD_MAP, ...) stay macros, in <mwrap/llhttp/macros.hpp>.
module;
#include <llhttp.h>

namespace mwrap_llhttp_capture {
inline constexpr auto value_HTTP_ALL_METHOD_COUNT = (HTTP_ALL_METHOD_COUNT);
inline constexpr auto value_LLHTTP_VERSION_MAJOR = (LLHTTP_VERSION_MAJOR);
inline constexpr auto value_LLHTTP_VERSION_MINOR = (LLHTTP_VERSION_MINOR);
inline constexpr auto value_LLHTTP_VERSION_PATCH = (LLHTTP_VERSION_PATCH);
}  // namespace mwrap_llhttp_capture

#undef HTTP_ALL_METHOD_COUNT
#undef LLHTTP_VERSION_MAJOR
#undef LLHTTP_VERSION_MINOR
#undef LLHTTP_VERSION_PATCH

export module mcpplibs.mwrap.llhttp.macros;

export namespace mcpplibs::mwrap::llhttp::macros {
inline constexpr auto HTTP_ALL_METHOD_COUNT = mwrap_llhttp_capture::value_HTTP_ALL_METHOD_COUNT;
inline constexpr auto LLHTTP_VERSION_MAJOR = mwrap_llhttp_capture::value_LLHTTP_VERSION_MAJOR;
inline constexpr auto LLHTTP_VERSION_MINOR = mwrap_llhttp_capture::value_LLHTTP_VERSION_MINOR;
inline constexpr auto LLHTTP_VERSION_PATCH = mwrap_llhttp_capture::value_LLHTTP_VERSION_PATCH;

}  // namespace mcpplibs::mwrap::llhttp::macros
