// mcpplibs.mwrap.nanoflann.macros — the macros of <nanoflann.hpp> that are values, under their original names in
// mcpplibs::mwrap::nanoflann::macros (a named module cannot export a macro): the version, the node alignment the module
// was built with, and whether the product-manifold metrics are in. The attribute spellings are skipped in surface.toml.
module;
#include <nanoflann.hpp>

namespace mwrap_nanoflann_capture {
inline constexpr auto value_NANOFLANN_HAS_MANIFOLDS = (NANOFLANN_HAS_MANIFOLDS);
inline constexpr auto value_NANOFLANN_NODE_ALIGNMENT = (NANOFLANN_NODE_ALIGNMENT);
inline constexpr auto value_NANOFLANN_VERSION = (NANOFLANN_VERSION);
inline constexpr auto value_NANOFLANN_VERSION_STRING = (NANOFLANN_VERSION_STRING);
}  // namespace mwrap_nanoflann_capture

#undef NANOFLANN_HAS_MANIFOLDS
#undef NANOFLANN_NODE_ALIGNMENT
#undef NANOFLANN_VERSION
#undef NANOFLANN_VERSION_STRING

export module mcpplibs.mwrap.nanoflann.macros;

export namespace mcpplibs::mwrap::nanoflann::macros {
inline constexpr auto NANOFLANN_HAS_MANIFOLDS = mwrap_nanoflann_capture::value_NANOFLANN_HAS_MANIFOLDS;
inline constexpr auto NANOFLANN_NODE_ALIGNMENT = mwrap_nanoflann_capture::value_NANOFLANN_NODE_ALIGNMENT;
inline constexpr auto NANOFLANN_VERSION = mwrap_nanoflann_capture::value_NANOFLANN_VERSION;
inline constexpr auto NANOFLANN_VERSION_STRING = mwrap_nanoflann_capture::value_NANOFLANN_VERSION_STRING;
}  // namespace mcpplibs::mwrap::nanoflann::macros
