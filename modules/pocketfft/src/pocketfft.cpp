// The transforms of float and double, instantiated once for every importer of mcpplibs.mwrap.pocketfft (whose
// interface declares them extern): this unit is built with -ffp-contract=off and -fno-fast-math (the feature's flags),
// so a transform's arithmetic is the same whatever the importer's flags.
module;
#include <pocketfft_hdronly.h>

module mcpplibs.mwrap.pocketfft;

namespace pocketfft::detail {
template void c2c<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const std::complex<float>*, std::complex<float>*, float, std::size_t);
template void dct<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, int, const float*, float*, float, bool, std::size_t);
template void dst<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, int, const float*, float*, float, bool, std::size_t);
template void r2c<float>(const shape_t&, const stride_t&, const stride_t&, std::size_t, bool, const float*, std::complex<float>*, float, std::size_t);
template void r2c<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const float*, std::complex<float>*, float, std::size_t);
template void c2r<float>(const shape_t&, const stride_t&, const stride_t&, std::size_t, bool, const std::complex<float>*, float*, float, std::size_t);
template void c2r<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const std::complex<float>*, float*, float, std::size_t);
template void r2r_fftpack<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, bool, const float*, float*, float, std::size_t);
template void r2r_separable_hartley<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const float*, float*, float, std::size_t);
template void r2r_genuine_hartley<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const float*, float*, float, std::size_t);
template void r2r_separable_fht<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const float*, float*, float, std::size_t);
template void r2r_genuine_fht<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const float*, float*, float, std::size_t);
template void c2c<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const std::complex<double>*, std::complex<double>*, double, std::size_t);
template void dct<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, int, const double*, double*, double, bool, std::size_t);
template void dst<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, int, const double*, double*, double, bool, std::size_t);
template void r2c<double>(const shape_t&, const stride_t&, const stride_t&, std::size_t, bool, const double*, std::complex<double>*, double, std::size_t);
template void r2c<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const double*, std::complex<double>*, double, std::size_t);
template void c2r<double>(const shape_t&, const stride_t&, const stride_t&, std::size_t, bool, const std::complex<double>*, double*, double, std::size_t);
template void c2r<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const std::complex<double>*, double*, double, std::size_t);
template void r2r_fftpack<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, bool, const double*, double*, double, std::size_t);
template void r2r_separable_hartley<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const double*, double*, double, std::size_t);
template void r2r_genuine_hartley<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const double*, double*, double, std::size_t);
template void r2r_separable_fht<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const double*, double*, double, std::size_t);
template void r2r_genuine_fht<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const double*, double*, double, std::size_t);
}  // namespace pocketfft::detail
