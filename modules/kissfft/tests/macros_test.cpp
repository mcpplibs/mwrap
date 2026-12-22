import std;
import mcpplibs.mwrap.kissfft;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::kissfft::macros;

UTest kissfft_macros{"kissfft helper functions and scalar alias are exported by macros", tag{"macros"}, [] {
    static_assert(std::is_same_v<kiss_fft_scalar, float>);
    expect(eq(KISS_FFT_ALIGN_SIZE_UP(17), std::size_t{17}));
    expect(eq(kiss_fftr_next_fast_size_real(7), 8));
}};
