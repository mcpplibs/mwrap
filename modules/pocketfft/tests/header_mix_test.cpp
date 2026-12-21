// A unit that includes <pocketfft_hdronly.h> and imports the module: every #include before the first import. The
// header's names and the module's are the same entities.
#include <pocketfft_hdronly.h>

#include <complex>
#include <vector>

import mcpplibs.mwrap.pocketfft;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_header_mix{"the header and the module name the same entities", tag{"header-mix"}, [] {
    const std::vector<std::complex<double>> in{{1, 0}, {0, 0}, {0, 0}, {0, 0}};
    std::vector<std::complex<double>> out(4);
    const pocketfft::stride_t stride{sizeof(std::complex<double>)};
    pocketfft::c2c<double>({4}, stride, stride, {0}, pocketfft::FORWARD, in.data(), out.data(), 1.0);
    expect(out[2] == std::complex<double>{1, 0}) << "an impulse is flat";
    expect(eq(POCKETFFT_CACHE_SIZE, 0));
}};
