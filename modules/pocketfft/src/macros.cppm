// mcpplibs.mwrap.pocketfft.macros — the macros of <pocketfft_hdronly.h> that are values, under their original names in
// mcpplibs::mwrap::pocketfft::macros (a named module cannot export a macro): the size of the plan cache the module was
// built with. The rest are the header's own code (its butterflies, its attribute spellings, its error path) or build
// switches, skipped with their reasons in surface.toml.
module;
#include <pocketfft_hdronly.h>

namespace mwrap_pocketfft_capture {
inline constexpr auto value_POCKETFFT_CACHE_SIZE = (POCKETFFT_CACHE_SIZE);
}  // namespace mwrap_pocketfft_capture

#undef POCKETFFT_CACHE_SIZE

export module mcpplibs.mwrap.pocketfft.macros;

export namespace mcpplibs::mwrap::pocketfft::macros {
inline constexpr auto POCKETFFT_CACHE_SIZE = mwrap_pocketfft_capture::value_POCKETFFT_CACHE_SIZE;
}  // namespace mcpplibs::mwrap::pocketfft::macros
