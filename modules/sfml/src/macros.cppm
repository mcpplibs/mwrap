// mcpplibs.mwrap.sfml.macros — the value macros of SFML's headers, under their original names in
// mcpplibs::mwrap::sfml::macros (a named module cannot export a macro).
// SFML_DEFINE_DISCRETE_GPU_PREFERENCE declares global exported symbols and stays a macro in
// <mwrap/sfml/macros.hpp>.
module;
#ifndef SFML_STATIC
#define SFML_STATIC
#endif
#include <SFML/Config.hpp>

export module mcpplibs.mwrap.sfml.macros;

namespace mwrap_sfml_capture {
inline constexpr auto value_SFML_VERSION_IS_RELEASE = (SFML_VERSION_IS_RELEASE);
inline constexpr auto value_SFML_VERSION_MAJOR = (SFML_VERSION_MAJOR);
inline constexpr auto value_SFML_VERSION_MINOR = (SFML_VERSION_MINOR);
inline constexpr auto value_SFML_VERSION_PATCH = (SFML_VERSION_PATCH);
}  // namespace mwrap_sfml_capture

#undef SFML_VERSION_IS_RELEASE
#undef SFML_VERSION_MAJOR
#undef SFML_VERSION_MINOR
#undef SFML_VERSION_PATCH

export namespace mcpplibs::mwrap::sfml::macros {
inline constexpr auto SFML_VERSION_IS_RELEASE = mwrap_sfml_capture::value_SFML_VERSION_IS_RELEASE;
inline constexpr auto SFML_VERSION_MAJOR = mwrap_sfml_capture::value_SFML_VERSION_MAJOR;
inline constexpr auto SFML_VERSION_MINOR = mwrap_sfml_capture::value_SFML_VERSION_MINOR;
inline constexpr auto SFML_VERSION_PATCH = mwrap_sfml_capture::value_SFML_VERSION_PATCH;
}  // namespace mcpplibs::mwrap::sfml::macros
