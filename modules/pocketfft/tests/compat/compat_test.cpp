// compat.pocketfft through its header: an impulse's transform is flat, a constant's is an impulse.
#include <pocketfft_hdronly.h>

#include <complex>
#include <vector>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_compat_header{"the header transforms", tag{"compat"}, [] {
    const std::vector<std::complex<double>> impulse{{1, 0}, {0, 0}, {0, 0}};
    std::vector<std::complex<double>> out(3);
    const pocketfft::stride_t stride{sizeof(std::complex<double>)};
    pocketfft::c2c<double>({3}, stride, stride, {0}, pocketfft::FORWARD, impulse.data(), out.data(), 1.0);
    expect(std::abs(out[1] - std::complex<double>{1, 0}) < 1e-15 && std::abs(out[2] - std::complex<double>{1, 0}) < 1e-15);
    const std::vector<double> constant(8, 1.0);
    std::vector<std::complex<double>> half(5);
    pocketfft::r2c<double>({8}, {sizeof(double)}, {sizeof(std::complex<double>)}, 0, pocketfft::FORWARD, constant.data(), half.data(), 1.0);
    expect(std::abs(half[0] - std::complex<double>{8, 0}) < 1e-14 && std::abs(half[1]) < 1e-14);
}};
