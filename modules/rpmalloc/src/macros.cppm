// mcpplibs.mwrap.rpmalloc.macros — value constants of <rpmalloc.h>, under their original names in
// mcpplibs::mwrap::rpmalloc::macros (no macros.hpp needed).
module;
#include <rpmalloc.h>

namespace mwrap_rpmalloc_capture {
inline constexpr auto value_RPMALLOC_CACHE_LINE_SIZE = (RPMALLOC_CACHE_LINE_SIZE);
inline constexpr auto value_RPMALLOC_FIRST_CLASS_HEAPS = (RPMALLOC_FIRST_CLASS_HEAPS);
inline constexpr auto value_RPMALLOC_GROW_OR_FAIL = (RPMALLOC_GROW_OR_FAIL);
inline constexpr auto value_RPMALLOC_HEAP_STATISTICS = (RPMALLOC_HEAP_STATISTICS);
inline constexpr auto value_RPMALLOC_MAX_ALIGNMENT = (RPMALLOC_MAX_ALIGNMENT);
inline constexpr auto value_RPMALLOC_NO_PRESERVE = (RPMALLOC_NO_PRESERVE);
inline constexpr auto value_RPMALLOC_VERSION = (RPMALLOC_VERSION);
inline constexpr auto value_RPMALLOC_VERSION_MAJOR = (RPMALLOC_VERSION_MAJOR);
inline constexpr auto value_RPMALLOC_VERSION_MINOR = (RPMALLOC_VERSION_MINOR);
inline constexpr auto value_RPMALLOC_VERSION_NUMBER = (RPMALLOC_VERSION_NUMBER);
inline constexpr auto value_RPMALLOC_VERSION_PATCH = (RPMALLOC_VERSION_PATCH);
}  // namespace mwrap_rpmalloc_capture

#undef RPMALLOC_CACHE_LINE_SIZE
#undef RPMALLOC_FIRST_CLASS_HEAPS
#undef RPMALLOC_GROW_OR_FAIL
#undef RPMALLOC_HEAP_STATISTICS
#undef RPMALLOC_MAX_ALIGNMENT
#undef RPMALLOC_NO_PRESERVE
#undef RPMALLOC_VERSION
#undef RPMALLOC_VERSION_MAJOR
#undef RPMALLOC_VERSION_MINOR
#undef RPMALLOC_VERSION_NUMBER
#undef RPMALLOC_VERSION_PATCH

export module mcpplibs.mwrap.rpmalloc.macros;

export namespace mcpplibs::mwrap::rpmalloc::macros {
inline constexpr auto RPMALLOC_CACHE_LINE_SIZE = mwrap_rpmalloc_capture::value_RPMALLOC_CACHE_LINE_SIZE;
inline constexpr auto RPMALLOC_FIRST_CLASS_HEAPS = mwrap_rpmalloc_capture::value_RPMALLOC_FIRST_CLASS_HEAPS;
inline constexpr auto RPMALLOC_GROW_OR_FAIL = mwrap_rpmalloc_capture::value_RPMALLOC_GROW_OR_FAIL;
inline constexpr auto RPMALLOC_HEAP_STATISTICS = mwrap_rpmalloc_capture::value_RPMALLOC_HEAP_STATISTICS;
inline constexpr auto RPMALLOC_MAX_ALIGNMENT = mwrap_rpmalloc_capture::value_RPMALLOC_MAX_ALIGNMENT;
inline constexpr auto RPMALLOC_NO_PRESERVE = mwrap_rpmalloc_capture::value_RPMALLOC_NO_PRESERVE;
inline constexpr auto RPMALLOC_VERSION = mwrap_rpmalloc_capture::value_RPMALLOC_VERSION;
inline constexpr auto RPMALLOC_VERSION_MAJOR = mwrap_rpmalloc_capture::value_RPMALLOC_VERSION_MAJOR;
inline constexpr auto RPMALLOC_VERSION_MINOR = mwrap_rpmalloc_capture::value_RPMALLOC_VERSION_MINOR;
inline constexpr auto RPMALLOC_VERSION_NUMBER = mwrap_rpmalloc_capture::value_RPMALLOC_VERSION_NUMBER;
inline constexpr auto RPMALLOC_VERSION_PATCH = mwrap_rpmalloc_capture::value_RPMALLOC_VERSION_PATCH;
}  // namespace mcpplibs::mwrap::rpmalloc::macros
