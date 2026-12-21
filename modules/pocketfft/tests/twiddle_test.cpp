// The patch (patches/0001-portable-twiddles.patch): the twiddle factors' sines and cosines from the fixed series,
// within two units in the last place of the true values over [0, pi/4], where the header calls them; and the step
// angle pi/(4n) the nearest double to the true one. The true values in double-double (about 106 bits, the same on
// every platform: long double has 64 bits of precision on x86 Linux and 53 elsewhere).
#include <pocketfft_hdronly.h>

#include <cmath>
#include <cstdint>
#include <format>
#include <limits>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

struct Wide {
    double high = 0, low = 0;
};
Wide two_sum(double one, double other) {
    const double sum = one + other, back = sum - one;
    return {sum, (one - (sum - back)) + (other - back)};
}
Wide plus(Wide one, Wide other) {
    const Wide sum = two_sum(one.high, other.high);
    return two_sum(sum.high, sum.low + one.low + other.low);
}
Wide times(Wide one, Wide other) {
    const double product = one.high * other.high;
    return two_sum(product, std::fma(one.high, other.high, -product) + one.high * other.low + one.low * other.high);
}
Wide over(Wide one, double divisor) {
    const double quotient = one.high / divisor;
    const Wide back = times({quotient, 0}, {divisor, 0});
    return two_sum(quotient, ((one.high - back.high) - back.low + one.low) / divisor);
}

// sin x and cos x of a double x in [0, pi/4], by their series in double-double.
std::pair<Wide, Wide> sine_cosine(double x) {
    const Wide angle{x, 0}, square = times(angle, angle);
    Wide sine{0, 0}, cosine{0, 0};
    for (int k = 15; k >= 1; --k) {
        const Wide sine_term = times(over(square, static_cast<double>((2 * k) * (2 * k + 1))), sine);
        const Wide cosine_term = times(over(square, static_cast<double>((2 * k - 1) * (2 * k))), cosine);
        sine = plus({1, 0}, {-sine_term.high, -sine_term.low});
        cosine = plus({1, 0}, {-cosine_term.high, -cosine_term.low});
    }
    return {times(angle, sine), cosine};
}

// How far `got` is from `want`, in units in the last place of a double at `want`.
double ulps(double got, Wide want) {
    const double unit = std::nextafter(want.high, std::numeric_limits<double>::infinity()) - want.high;
    return std::abs((got - want.high) - want.low) / unit;
}

}  // namespace

UTest test_twiddles{"the twiddle factors' sines and cosines within two units in the last place", tag{"patch"}, [] {
    const double quarter = 0.78539816339744827900;
    double worst_sine = 0, worst_cosine = 0;
    constexpr int steps = 200000;
    for (int step = 0; step <= steps; ++step) {
        const double x = quarter * step / steps;
        const auto [sine, cosine] = sine_cosine(x);
        worst_sine = std::max(worst_sine, ulps(pocketfft::detail::portable_sin(x), sine));
        worst_cosine = std::max(worst_cosine, ulps(pocketfft::detail::portable_cos(x), cosine));
    }
    expect(worst_sine <= 2 && worst_cosine <= 2) << std::format("sine {:.3f}, cosine {:.3f} ulp", worst_sine, worst_cosine);
    expect(eq(pocketfft::detail::portable_sin(0.0), 0.0) && eq(pocketfft::detail::portable_cos(0.0), 1.0));
}};

UTest test_angle{"the step angle pi/(4n) is the nearest double to the true one", tag{"patch"}, [] {
    const Wide quarter_pi{0.78539816339744827900, 3.0616169978683830e-17};
    std::size_t wrong = 0, first_wrong = 0;
    for (std::size_t n = 1; n <= 1u << 20; n += n < 4096 ? 1 : 97) {
        const Wide want = over(quarter_pi, static_cast<double>(n));
        if (pocketfft::detail::portable_quarter_pi_by<double>(n) != want.high && ++wrong == 1) first_wrong = n;
    }
    expect(eq(wrong, std::size_t{0})) << "first at n = " << first_wrong;
}};
