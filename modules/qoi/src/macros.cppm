// mcpplibs.mwrap.qoi.macros — QOI colorspace constants, under their original names in
// mcpplibs::mwrap::qoi::macros (no macros.hpp needed).
module;
#include <qoi.h>

namespace mwrap_qoi_capture {
inline constexpr auto value_QOI_LINEAR = (QOI_LINEAR);
inline constexpr auto value_QOI_SRGB = (QOI_SRGB);
}  // namespace mwrap_qoi_capture

#undef QOI_LINEAR
#undef QOI_SRGB

export module mcpplibs.mwrap.qoi.macros;

export namespace mcpplibs::mwrap::qoi::macros {
inline constexpr auto QOI_LINEAR = mwrap_qoi_capture::value_QOI_LINEAR;
inline constexpr auto QOI_SRGB = mwrap_qoi_capture::value_QOI_SRGB;
}  // namespace mcpplibs::mwrap::qoi::macros
