// mcpplibs.mwrap.kissfft.macros — type, free-alias, and helper macros of kissfft, under their
// original names in mcpplibs::mwrap::kissfft::macros (no macros.hpp needed).
module;
#include <kiss_fft.h>
#include <kiss_fftr.h>
#include <kiss_fftnd.h>
#include <kiss_fftndr.h>
#include <kfc.h>

namespace mwrap_kissfft_capture {
using scalar_type = kiss_fft_scalar;
}  // namespace mwrap_kissfft_capture

#undef KISS_FFT_ALIGN_SIZE_UP
#undef kiss_fft_free
#undef kiss_fft_scalar
#undef kiss_fftndr_free
#undef kiss_fftr_free
#undef kiss_fftr_next_fast_size_real

export module mcpplibs.mwrap.kissfft.macros;

export namespace mcpplibs::mwrap::kissfft::macros {
using kiss_fft_scalar = mwrap_kissfft_capture::scalar_type;

inline constexpr ::size_t KISS_FFT_ALIGN_SIZE_UP(::size_t size) noexcept {
    return size;
}

inline void kiss_fft_free(void *ptr) {
    ::free(ptr);
}

inline void kiss_fftndr_free(void *ptr) {
    ::free(ptr);
}

inline void kiss_fftr_free(void *ptr) {
    ::free(ptr);
}

inline int kiss_fftr_next_fast_size_real(int n) {
    return ::kiss_fft_next_fast_size(((n) + 1) >> 1) << 1;
}
}  // namespace mcpplibs::mwrap::kissfft::macros
