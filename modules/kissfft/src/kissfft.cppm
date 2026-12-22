// mcpplibs.mwrap.kissfft — kissfft 131.2.0 Fast Fourier Transform library as a C++ module. Every
// exported name is the upstream global, unchanged; macros and aliases are in .macros, re-exported here.
module;
#include <kiss_fft.h>
#include <kiss_fftr.h>
#include <kiss_fftnd.h>
#include <kiss_fftndr.h>
#include <kfc.h>

export module mcpplibs.mwrap.kissfft;

export import mcpplibs.mwrap.kissfft.macros;

// types
export using ::kiss_fft_cfg;
export using ::kiss_fft_cpx;
export using ::kiss_fftnd_cfg;
export using ::kiss_fftndr_cfg;
export using ::kiss_fftr_cfg;

// functions
export using ::kfc_cleanup;
export using ::kfc_fft;
export using ::kfc_ifft;
export using ::kiss_fft;
export using ::kiss_fft_alloc;
export using ::kiss_fft_cleanup;
export using ::kiss_fft_next_fast_size;
export using ::kiss_fft_stride;
export using ::kiss_fftnd;
export using ::kiss_fftnd_alloc;
export using ::kiss_fftndr;
export using ::kiss_fftndr_alloc;
export using ::kiss_fftndri;
export using ::kiss_fftr;
export using ::kiss_fftr_alloc;
export using ::kiss_fftri;
