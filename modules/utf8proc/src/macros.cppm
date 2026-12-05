// mcpplibs.mwrap.utf8proc.macros — the version and error-code macros of <utf8proc.h>, under
// their original names in mcpplibs::mwrap::utf8proc::macros (a named module cannot export a
// macro). The option flags and the property values are enumerators and are in the root module.
module;
#include <utf8proc.h>

namespace mwrap_utf8proc_capture {
inline constexpr auto value_UTF8PROC_ERROR_INVALIDOPTS = (UTF8PROC_ERROR_INVALIDOPTS);
inline constexpr auto value_UTF8PROC_ERROR_INVALIDUTF8 = (UTF8PROC_ERROR_INVALIDUTF8);
inline constexpr auto value_UTF8PROC_ERROR_NOMEM = (UTF8PROC_ERROR_NOMEM);
inline constexpr auto value_UTF8PROC_ERROR_NOTASSIGNED = (UTF8PROC_ERROR_NOTASSIGNED);
inline constexpr auto value_UTF8PROC_ERROR_OVERFLOW = (UTF8PROC_ERROR_OVERFLOW);
inline constexpr auto value_UTF8PROC_VERSION_MAJOR = (UTF8PROC_VERSION_MAJOR);
inline constexpr auto value_UTF8PROC_VERSION_MINOR = (UTF8PROC_VERSION_MINOR);
inline constexpr auto value_UTF8PROC_VERSION_PATCH = (UTF8PROC_VERSION_PATCH);
}  // namespace mwrap_utf8proc_capture

#undef UTF8PROC_ERROR_INVALIDOPTS
#undef UTF8PROC_ERROR_INVALIDUTF8
#undef UTF8PROC_ERROR_NOMEM
#undef UTF8PROC_ERROR_NOTASSIGNED
#undef UTF8PROC_ERROR_OVERFLOW
#undef UTF8PROC_VERSION_MAJOR
#undef UTF8PROC_VERSION_MINOR
#undef UTF8PROC_VERSION_PATCH

export module mcpplibs.mwrap.utf8proc.macros;

export namespace mcpplibs::mwrap::utf8proc::macros {
inline constexpr auto UTF8PROC_ERROR_INVALIDOPTS = mwrap_utf8proc_capture::value_UTF8PROC_ERROR_INVALIDOPTS;
inline constexpr auto UTF8PROC_ERROR_INVALIDUTF8 = mwrap_utf8proc_capture::value_UTF8PROC_ERROR_INVALIDUTF8;
inline constexpr auto UTF8PROC_ERROR_NOMEM = mwrap_utf8proc_capture::value_UTF8PROC_ERROR_NOMEM;
inline constexpr auto UTF8PROC_ERROR_NOTASSIGNED = mwrap_utf8proc_capture::value_UTF8PROC_ERROR_NOTASSIGNED;
inline constexpr auto UTF8PROC_ERROR_OVERFLOW = mwrap_utf8proc_capture::value_UTF8PROC_ERROR_OVERFLOW;
inline constexpr auto UTF8PROC_VERSION_MAJOR = mwrap_utf8proc_capture::value_UTF8PROC_VERSION_MAJOR;
inline constexpr auto UTF8PROC_VERSION_MINOR = mwrap_utf8proc_capture::value_UTF8PROC_VERSION_MINOR;
inline constexpr auto UTF8PROC_VERSION_PATCH = mwrap_utf8proc_capture::value_UTF8PROC_VERSION_PATCH;
}  // namespace mcpplibs::mwrap::utf8proc::macros
