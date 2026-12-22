// mcpplibs.mwrap.usearch.macros — version and feature macros of <usearch/index_dense.hpp>, under
// their original names in mcpplibs::mwrap::usearch::macros (no macros.hpp needed).
module;
#include <usearch/index_dense.hpp>

namespace mwrap_usearch_capture {
inline constexpr auto value_USEARCH_USE_NUMKONG = (USEARCH_USE_NUMKONG);
inline constexpr auto value_USEARCH_USE_OPENMP = (USEARCH_USE_OPENMP);
inline constexpr auto value_USEARCH_VERSION_MAJOR = (USEARCH_VERSION_MAJOR);
inline constexpr auto value_USEARCH_VERSION_MINOR = (USEARCH_VERSION_MINOR);
inline constexpr auto value_USEARCH_VERSION_PATCH = (USEARCH_VERSION_PATCH);
}  // namespace mwrap_usearch_capture

#undef USEARCH_USE_NUMKONG
#undef USEARCH_USE_OPENMP
#undef USEARCH_VERSION_MAJOR
#undef USEARCH_VERSION_MINOR
#undef USEARCH_VERSION_PATCH

export module mcpplibs.mwrap.usearch.macros;

export namespace mcpplibs::mwrap::usearch::macros {
inline constexpr auto USEARCH_USE_NUMKONG = mwrap_usearch_capture::value_USEARCH_USE_NUMKONG;
inline constexpr auto USEARCH_USE_OPENMP = mwrap_usearch_capture::value_USEARCH_USE_OPENMP;
inline constexpr auto USEARCH_VERSION_MAJOR = mwrap_usearch_capture::value_USEARCH_VERSION_MAJOR;
inline constexpr auto USEARCH_VERSION_MINOR = mwrap_usearch_capture::value_USEARCH_VERSION_MINOR;
inline constexpr auto USEARCH_VERSION_PATCH = mwrap_usearch_capture::value_USEARCH_VERSION_PATCH;
}  // namespace mcpplibs::mwrap::usearch::macros
