// Transforms through the module, held to a DFT summed in double-double: complex transforms of lengths with every kind of
// factor (2, 3, 5, 7, 11, a large prime through Bluestein's algorithm), real ones both ways, a DCT and a DST of each
// type, two dimensions as one dimension twice; round trips; and the same bits from every run, any thread count and
// every compiler and platform (a hash of the results, the same constant everywhere).
import std;
import mcpplibs.mwrap.pocketfft;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

// Inputs from a fixed sequence: integers over 2^31, exact in float and double.
template <class T>
std::vector<T> numbers(std::size_t count, std::uint32_t seed) {
    std::vector<T> out(count);
    std::uint32_t state = seed;
    for (auto& value : out) {
        state = state * 1664525u + 1013904223u;
        value = static_cast<T>(static_cast<double>(static_cast<std::int32_t>(state >> 8) - (1 << 23)) / (1 << 23));
    }
    return out;
}

template <class T>
std::vector<std::complex<T>> complexes(std::size_t count, std::uint32_t seed) {
    const auto parts = numbers<T>(2 * count, seed);
    std::vector<std::complex<T>> out(count);
    for (std::size_t at = 0; at < count; ++at) out[at] = {parts[2 * at], parts[2 * at + 1]};
    return out;
}

// Double-double arithmetic (a value as an unevaluated sum of two doubles, about 106 bits): the reference's precision
// on every platform. long double is not: it has 64 bits of precision on x86 Linux and 53 (it is double) on macOS
// and Windows, where a long double sum's own error is that of the transforms it judges.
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
    const double error = std::fma(one.high, other.high, -product);  // exact: fma rounds once
    return two_sum(product, error + one.high * other.low + one.low * other.high);
}
Wide over(Wide one, double divisor) {
    const double quotient = one.high / divisor;
    const Wide back = times({quotient, 0}, {divisor, 0});
    return two_sum(quotient, ((one.high - back.high) - back.low + one.low) / divisor);
}
Wide negative(Wide one) { return {-one.high, -one.low}; }

// cos and sin of 2π m/n: m/n reduced to an angle in [0, π/4] by the octant it is in (exact, in integers), the
// series summed in double-double.
std::pair<Wide, Wide> turn(std::size_t m, std::size_t n) {
    m %= n;
    const std::size_t octant = 8 * m / n, rest = 8 * m - octant * n;
    const std::size_t part = octant % 2 == 0 ? rest : n - rest;  // θ = π/4 · part / n
    const Wide quarter_pi{0.78539816339744827900, 3.0616169978683830e-17};
    const Wide angle = over(times(quarter_pi, {static_cast<double>(part), 0}), static_cast<double>(n));
    const Wide square = times(angle, angle);
    Wide sine{0, 0}, cosine{0, 0};
    for (int k = 15; k >= 1; --k) {  // nested: sin θ = θ (1 − θ²/(2·3) (1 − θ²/(4·5) (…)))
        sine = plus({1, 0}, negative(times(over(square, static_cast<double>((2 * k) * (2 * k + 1))), sine)));
        cosine = plus({1, 0}, negative(times(over(square, static_cast<double>((2 * k - 1) * (2 * k))), cosine)));
    }
    sine = times(angle, sine);
    switch (octant) {
        case 0: return {cosine, sine};
        case 1: return {sine, cosine};
        case 2: return {negative(sine), cosine};
        case 3: return {negative(cosine), sine};
        case 4: return {negative(cosine), negative(sine)};
        case 5: return {negative(sine), negative(cosine)};
        case 6: return {sine, negative(cosine)};
        default: return {cosine, negative(sine)};
    }
}

// The DFT by its definition, in double-double: out[k] = sum x[j] e^(∓2πi jk/n).
template <class T>
std::vector<std::pair<Wide, Wide>> dft(const std::vector<std::complex<T>>& in, bool forward) {
    const std::size_t n = in.size();
    std::vector<std::pair<Wide, Wide>> out(n), turns(n);
    for (std::size_t m = 0; m < n; ++m) turns[m] = turn(m, n);
    for (std::size_t k = 0; k < n; ++k) {
        Wide real{0, 0}, imaginary{0, 0};
        for (std::size_t j = 0; j < n; ++j) {
            auto [cosine, sine] = turns[j * k % n];
            if (forward) sine = negative(sine);
            const Wide x{static_cast<double>(in[j].real()), 0}, y{static_cast<double>(in[j].imag()), 0};
            real = plus(real, plus(times(x, cosine), negative(times(y, sine))));
            imaginary = plus(imaginary, plus(times(x, sine), times(y, cosine)));
        }
        out[k] = {real, imaginary};
    }
    return out;
}

// How far a double is from a double-double, in double.
double distance(double got, Wide want) { return (got - want.high) - want.low; }

// The error of `got` against `want`, relative to want's L2 norm.
template <class T>
double relative_error(const std::vector<std::complex<T>>& got, const std::vector<std::pair<Wide, Wide>>& want) {
    double error = 0, norm = 0;
    for (std::size_t at = 0; at < got.size(); ++at) {
        const double real = distance(static_cast<double>(got[at].real()), want[at].first);
        const double imaginary = distance(static_cast<double>(got[at].imag()), want[at].second);
        error += real * real + imaginary * imaginary;
        norm += want[at].first.high * want[at].first.high + want[at].second.high * want[at].second.high;
    }
    return std::sqrt(error / (norm > 0 ? norm : 1));
}

template <class T>
std::vector<std::complex<T>> c2c(const std::vector<std::complex<T>>& in, bool forward, T factor = 1, std::size_t threads = 1) {
    std::vector<std::complex<T>> out(in.size());
    const pocketfft::stride_t stride{static_cast<std::ptrdiff_t>(sizeof(std::complex<T>))};
    pocketfft::c2c<T>({in.size()}, stride, stride, {0}, forward, in.data(), out.data(), factor, threads);
    return out;
}

// FNV-1a over the bytes of every value.
template <class Value>
void fold(std::uint64_t& hash, const std::vector<Value>& values) {
    for (const auto& value : values)
        for (const auto byte : std::bit_cast<std::array<std::uint8_t, sizeof(Value)>>(value)) {
            hash ^= byte;
            hash *= 0x100000001b3ull;
        }
}

constexpr std::array lengths{1uz, 2uz, 3uz, 4uz, 5uz, 6uz, 7uz, 8uz, 11uz, 12uz, 15uz, 16uz, 30uz, 49uz, 64uz, 77uz, 121uz, 128uz, 210uz, 1000uz, 1009uz, 1024uz};

// The results the hash covers: complex transforms of every length both ways, real transforms, a DCT-II and a 2D
// transform, in double and in float.
template <class T>
void fold_all(std::uint64_t& hash, std::size_t threads) {
    for (const std::size_t n : lengths) {
        const auto in = complexes<T>(n, static_cast<std::uint32_t>(n));
        fold(hash, c2c(in, true, T(1), threads));
        fold(hash, c2c(in, false, T(1) / static_cast<T>(n), threads));
        const auto real = numbers<T>(n, static_cast<std::uint32_t>(3 * n));
        std::vector<std::complex<T>> half(n / 2 + 1);
        pocketfft::r2c<T>({n}, {sizeof(T)}, {sizeof(std::complex<T>)}, 0, pocketfft::FORWARD, real.data(), half.data(), T(1), threads);
        fold(hash, half);
        std::vector<T> cosine(n);
        pocketfft::dct<T>({n}, {sizeof(T)}, {sizeof(T)}, {0}, 2, real.data(), cosine.data(), T(1), false, threads);
        fold(hash, cosine);
    }
    const auto plane = complexes<T>(48 * 35, 7);
    std::vector<std::complex<T>> out(plane.size());
    const std::ptrdiff_t item = sizeof(std::complex<T>);
    pocketfft::c2c<T>({48, 35}, {35 * item, item}, {35 * item, item}, {0, 1}, true, plane.data(), out.data(), T(1), threads);
    fold(hash, out);
}

std::uint64_t results_hash(std::size_t threads) {
    std::uint64_t hash = 0xcbf29ce484222325ull;
    fold_all<double>(hash, threads);
    fold_all<float>(hash, threads);
    return hash;
}

// The hash of every result above: the same on every platform and compiler (the twiddle factors from a fixed series,
// the transforms built without contracted floating point).
constexpr std::uint64_t expected_hash = 0x38c4ff32c1173958;

}  // namespace

UTest test_c2c{"complex transforms against the definition, every kind of factor", tag{"c2c"}, [] {
    double worst = 0, worst_float = 0;
    for (const std::size_t n : lengths) {
        for (const bool forward : {true, false}) {
            const auto in = complexes<double>(n, static_cast<std::uint32_t>(n + forward));
            worst = std::max(worst, relative_error(c2c(in, forward), dft(in, forward)));
            const auto single = complexes<float>(n, static_cast<std::uint32_t>(n + forward));
            worst_float = std::max(worst_float, relative_error(c2c(single, forward), dft(single, forward)));
        }
    }
    std::println("  the worst relative L2 error: double {:.3g}, float {:.3g}", worst, worst_float);
    // The unpatched header (libm's twiddle factors) on the same inputs, glibc: double 5.23e-16, float 2.43e-7, the
    // round trip 1.99e-15. The patched one is held to those.
    expect(worst < 6e-16) << worst;
    expect(worst_float < 2.5e-7) << worst_float;
    const auto in = complexes<double>(1009, 1);
    const auto back = c2c(c2c(in, true), false, 1.0 / 1009);
    double round_trip = 0;
    for (std::size_t at = 0; at < in.size(); ++at) round_trip = std::max(round_trip, std::abs(back[at] - in[at]));
    expect(round_trip < 2e-15) << "a prime length there and back: " << round_trip;
}};

UTest test_real{"real transforms both ways, DCTs and DSTs of the four types, two dimensions", tag{"real"}, [] {
    for (const std::size_t n : {16uz, 21uz, 1000uz}) {
        const auto real = numbers<double>(n, 5);
        std::vector<std::complex<double>> as_complex(n);
        for (std::size_t at = 0; at < n; ++at) as_complex[at] = real[at];
        const auto want = dft(as_complex, true);
        std::vector<std::complex<double>> half(n / 2 + 1);
        pocketfft::r2c<double>({n}, {sizeof(double)}, {sizeof(std::complex<double>)}, 0, pocketfft::FORWARD, real.data(), half.data(), 1.0);
        double error = 0;
        for (std::size_t k = 0; k < half.size(); ++k)
            error = std::max(error, std::hypot(distance(half[k].real(), want[k].first), distance(half[k].imag(), want[k].second)));
        expect(error < 1e-12) << "r2c, n = " << n << ": " << error;
        std::vector<double> back(n);
        pocketfft::c2r<double>({n}, {sizeof(std::complex<double>)}, {sizeof(double)}, 0, pocketfft::BACKWARD, half.data(), back.data(),
                               1.0 / static_cast<double>(n));
        double round_trip = 0;
        for (std::size_t at = 0; at < n; ++at) round_trip = std::max(round_trip, std::abs(back[at] - real[at]));
        expect(round_trip < 1e-14) << "c2r back, n = " << n;
    }
    // Orthonormal transforms: `ortho` weighs the first and last terms, the factor is the caller's, 1 / sqrt(2n) (DCT-I:
    // 1 / sqrt(2 (n - 1))). DCT-II by its definition: X[k] = 2 sum x[j] cos(π k (2j + 1) / 2n), times that factor.
    const std::size_t n = 24;
    const auto real = numbers<double>(n, 11);
    const long double pi = 3.141592653589793238462643383279502884L;
    for (const int type : {1, 2, 3, 4}) {
        std::vector<double> cosine(n), sine(n), back(n);
        const double factor = 1 / std::sqrt(2.0 * static_cast<double>(type == 1 ? n - 1 : n));
        const double sine_factor = 1 / std::sqrt(2.0 * static_cast<double>(type == 1 ? n + 1 : n));
        pocketfft::dct<double>({n}, {sizeof(double)}, {sizeof(double)}, {0}, type, real.data(), cosine.data(), factor, true);
        pocketfft::dst<double>({n}, {sizeof(double)}, {sizeof(double)}, {0}, type, real.data(), sine.data(), sine_factor, true);
        // Orthonormal: the inverse of type 2 is type 3 and the others are their own; the norms are kept.
        const int inverse = type == 2 ? 3 : type == 3 ? 2 : type;
        pocketfft::dct<double>({n}, {sizeof(double)}, {sizeof(double)}, {0}, inverse, cosine.data(), back.data(), factor, true);
        double error = 0;
        for (std::size_t at = 0; at < n; ++at) error = std::max(error, std::abs(back[at] - real[at]));
        expect(error < 1e-14) << "DCT-" << type << " there and back: " << error;
        const auto energy = [](const std::vector<double>& values) {
            return std::accumulate(values.begin(), values.end(), 0.0, [](double sum, double value) { return sum + value * value; });
        };
        expect(std::abs(energy(sine) - energy(real)) < 1e-12) << "DST-" << type << " keeps the norm";
        expect(std::abs(energy(cosine) - energy(real)) < 1e-12) << "DCT-" << type << " keeps the norm";
        if (type == 2) {
            long double want = 0;
            for (std::size_t j = 0; j < n; ++j) want += 2 * real[j] * std::cos(pi * 3 * (2 * static_cast<long double>(j) + 1) / (2 * n));
            expect(std::abs(cosine[3] - static_cast<double>(want) * factor) < 1e-13) << "DCT-II's coefficient 3";
        }
    }
    // Two dimensions: rows then columns.
    const std::size_t rows = 6, columns = 10;
    const auto plane = complexes<double>(rows * columns, 3);
    std::vector<std::complex<double>> whole(plane.size()), by_rows(plane.size()), both(plane.size());
    const std::ptrdiff_t item = sizeof(std::complex<double>);
    const pocketfft::stride_t stride{static_cast<std::ptrdiff_t>(columns) * item, item};
    pocketfft::c2c<double>({rows, columns}, stride, stride, {0, 1}, true, plane.data(), whole.data(), 1.0);
    pocketfft::c2c<double>({rows, columns}, stride, stride, {1}, true, plane.data(), by_rows.data(), 1.0);
    pocketfft::c2c<double>({rows, columns}, stride, stride, {0}, true, by_rows.data(), both.data(), 1.0);
    double error = 0;
    for (std::size_t at = 0; at < whole.size(); ++at) error = std::max(error, std::abs(whole[at] - both[at]));
    expect(error < 1e-13) << "2D as 1D twice: " << error;
}};

UTest test_same_bits{"the same bits every run, with any thread count, on every platform", tag{"determinism"}, [] {
    const std::uint64_t once = results_hash(1);
    expect(eq(results_hash(1), once)) << "twice";
    expect(eq(results_hash(4), once)) << "four threads";
    std::println("  the results' hash: {:#018x}", once);
    expect(eq(once, expected_hash)) << std::format("{:#018x}", once);
}};
