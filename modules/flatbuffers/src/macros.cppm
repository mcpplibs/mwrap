// mcpplibs.mwrap.flatbuffers.macros — portable value macros from <flatbuffers/flatbuffers.h>,
// under their original names in mcpplibs::mwrap::flatbuffers::macros (a named module cannot export
// a macro). Compiler/keyword/internal macros and codegen-only macros are listed under [skip] in
// surface.toml.
module;
#include <flatbuffers/flatbuffers.h>

namespace mwrap_flatbuffers_capture {
inline constexpr auto value_FLATBUFFERS_GENERAL_HEAP_ALLOC_OK = (FLATBUFFERS_GENERAL_HEAP_ALLOC_OK);
inline constexpr auto value_FLATBUFFERS_LITTLEENDIAN = (FLATBUFFERS_LITTLEENDIAN);
inline constexpr auto value_FLATBUFFERS_LOCALE_INDEPENDENT = (FLATBUFFERS_LOCALE_INDEPENDENT);
inline constexpr auto value_FLATBUFFERS_MAX_64_BUFFER_SIZE = (FLATBUFFERS_MAX_64_BUFFER_SIZE);
inline constexpr auto value_FLATBUFFERS_MAX_ALIGNMENT = (FLATBUFFERS_MAX_ALIGNMENT);
inline constexpr auto value_FLATBUFFERS_MAX_BUFFER_SIZE = (FLATBUFFERS_MAX_BUFFER_SIZE);
inline constexpr auto value_FLATBUFFERS_MIN_BUFFER_SIZE = (FLATBUFFERS_MIN_BUFFER_SIZE);
inline constexpr auto value_FLATBUFFERS_USE_STD_OPTIONAL = (FLATBUFFERS_USE_STD_OPTIONAL);
inline constexpr auto value_FLATBUFFERS_VERSION_MAJOR = (FLATBUFFERS_VERSION_MAJOR);
inline constexpr auto value_FLATBUFFERS_VERSION_MINOR = (FLATBUFFERS_VERSION_MINOR);
inline constexpr auto value_FLATBUFFERS_VERSION_REVISION = (FLATBUFFERS_VERSION_REVISION);
#ifdef FLATBUFFERS_HAS_NEW_STRTOD
#define MWRAP_HAS_FLATBUFFERS_HAS_NEW_STRTOD 1
inline constexpr auto value_FLATBUFFERS_HAS_NEW_STRTOD = (FLATBUFFERS_HAS_NEW_STRTOD);
#endif
#ifdef FLATBUFFERS_HAS_STRING_VIEW
#define MWRAP_HAS_FLATBUFFERS_HAS_STRING_VIEW 1
inline constexpr auto value_FLATBUFFERS_HAS_STRING_VIEW = (FLATBUFFERS_HAS_STRING_VIEW);
#endif
#ifdef FLATBUFFERS_USE_STD_SPAN
#define MWRAP_HAS_FLATBUFFERS_USE_STD_SPAN 1
inline constexpr auto value_FLATBUFFERS_USE_STD_SPAN = (FLATBUFFERS_USE_STD_SPAN);
#endif
}  // namespace mwrap_flatbuffers_capture

#undef FLATBUFFERS_GENERAL_HEAP_ALLOC_OK
#undef FLATBUFFERS_HAS_NEW_STRTOD
#undef FLATBUFFERS_HAS_STRING_VIEW
#undef FLATBUFFERS_LITTLEENDIAN
#undef FLATBUFFERS_LOCALE_INDEPENDENT
#undef FLATBUFFERS_MAX_64_BUFFER_SIZE
#undef FLATBUFFERS_MAX_ALIGNMENT
#undef FLATBUFFERS_MAX_BUFFER_SIZE
#undef FLATBUFFERS_MIN_BUFFER_SIZE
#undef FLATBUFFERS_USE_STD_OPTIONAL
#undef FLATBUFFERS_USE_STD_SPAN
#undef FLATBUFFERS_VERSION_MAJOR
#undef FLATBUFFERS_VERSION_MINOR
#undef FLATBUFFERS_VERSION_REVISION

export module mcpplibs.mwrap.flatbuffers.macros;

export namespace mcpplibs::mwrap::flatbuffers::macros {
inline constexpr auto FLATBUFFERS_GENERAL_HEAP_ALLOC_OK = mwrap_flatbuffers_capture::value_FLATBUFFERS_GENERAL_HEAP_ALLOC_OK;
inline constexpr auto FLATBUFFERS_LITTLEENDIAN = mwrap_flatbuffers_capture::value_FLATBUFFERS_LITTLEENDIAN;
inline constexpr auto FLATBUFFERS_LOCALE_INDEPENDENT = mwrap_flatbuffers_capture::value_FLATBUFFERS_LOCALE_INDEPENDENT;
inline constexpr auto FLATBUFFERS_MAX_64_BUFFER_SIZE = mwrap_flatbuffers_capture::value_FLATBUFFERS_MAX_64_BUFFER_SIZE;
inline constexpr auto FLATBUFFERS_MAX_ALIGNMENT = mwrap_flatbuffers_capture::value_FLATBUFFERS_MAX_ALIGNMENT;
inline constexpr auto FLATBUFFERS_MAX_BUFFER_SIZE = mwrap_flatbuffers_capture::value_FLATBUFFERS_MAX_BUFFER_SIZE;
inline constexpr auto FLATBUFFERS_MIN_BUFFER_SIZE = mwrap_flatbuffers_capture::value_FLATBUFFERS_MIN_BUFFER_SIZE;
inline constexpr auto FLATBUFFERS_USE_STD_OPTIONAL = mwrap_flatbuffers_capture::value_FLATBUFFERS_USE_STD_OPTIONAL;
inline constexpr auto FLATBUFFERS_VERSION_MAJOR = mwrap_flatbuffers_capture::value_FLATBUFFERS_VERSION_MAJOR;
inline constexpr auto FLATBUFFERS_VERSION_MINOR = mwrap_flatbuffers_capture::value_FLATBUFFERS_VERSION_MINOR;
inline constexpr auto FLATBUFFERS_VERSION_REVISION = mwrap_flatbuffers_capture::value_FLATBUFFERS_VERSION_REVISION;
#ifdef MWRAP_HAS_FLATBUFFERS_HAS_NEW_STRTOD
inline constexpr auto FLATBUFFERS_HAS_NEW_STRTOD = mwrap_flatbuffers_capture::value_FLATBUFFERS_HAS_NEW_STRTOD;
#undef MWRAP_HAS_FLATBUFFERS_HAS_NEW_STRTOD
#endif
#ifdef MWRAP_HAS_FLATBUFFERS_HAS_STRING_VIEW
inline constexpr auto FLATBUFFERS_HAS_STRING_VIEW = mwrap_flatbuffers_capture::value_FLATBUFFERS_HAS_STRING_VIEW;
#undef MWRAP_HAS_FLATBUFFERS_HAS_STRING_VIEW
#endif
#ifdef MWRAP_HAS_FLATBUFFERS_USE_STD_SPAN
inline constexpr auto FLATBUFFERS_USE_STD_SPAN = mwrap_flatbuffers_capture::value_FLATBUFFERS_USE_STD_SPAN;
#undef MWRAP_HAS_FLATBUFFERS_USE_STD_SPAN
#endif
}  // namespace mcpplibs::mwrap::flatbuffers::macros
