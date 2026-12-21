// The patch (patches/0001-portable-twiddles.patch): the twiddle factors' sines and cosines from the fixed series,
// within two units in the last place of the true values (long double's) over [0, pi/4], where the header calls them.
#include <pocketfft_hdronly.h>

#include <cmath>
#include <cstdint>
#include <format>
#include <limits>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

// How far `got` is from `want`, in units in the last place of a double at `want`.
double ulps(double got, long double want) {
    const double nearest = static_cast<double>(want);
    const double unit = std::nextafter(nearest, std::numeric_limits<double>::infinity()) - nearest;
    return static_cast<double>(std::abs(static_cast<long double>(got) - want) / unit);
}

}  // namespace

UTest test_twiddles{"the twiddle factors' sines and cosines within two units in the last place", tag{"patch"}, [] {
    const long double quarter = 3.141592653589793238462643383279502884L / 4;
    double worst_sine = 0, worst_cosine = 0;
    constexpr int steps = 200000;
    for (int step = 0; step <= steps; ++step) {
        const double x = static_cast<double>(quarter * step / steps);
        worst_sine = std::max(worst_sine, ulps(pocketfft::detail::portable_sin(x), std::sin(static_cast<long double>(x))));
        worst_cosine = std::max(worst_cosine, ulps(pocketfft::detail::portable_cos(x), std::cos(static_cast<long double>(x))));
    }
    expect(worst_sine <= 2 && worst_cosine <= 2) << std::format("sine {:.3f}, cosine {:.3f} ulp", worst_sine, worst_cosine);
    expect(eq(pocketfft::detail::portable_sin(0.0), 0.0) && eq(pocketfft::detail::portable_cos(0.0), 1.0));
}};
