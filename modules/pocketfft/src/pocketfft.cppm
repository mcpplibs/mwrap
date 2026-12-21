// mcpplibs.mwrap.pocketfft — pocketfft's C++ version (FFTs, DCTs, DSTs and Hartley transforms of any length in any
// number of dimensions, header only), as a C++ module. Every exported name is the upstream entity of namespace
// pocketfft (the header's own using-declarations of pocketfft::detail's entities), as tools/surface.py derives it; the
// macros are in the .macros module, re-exported here.
//
// The transforms of float and double are instantiated once, in this library's own unit (pocketfft.cpp), built without
// contracted floating point: the explicit instantiation declarations below keep an importer from instantiating them
// with its own flags, so a transform gives the same bits whatever the importer's -ffp-contract (with the twiddle
// factors of patches/0001, the same bits on every platform). Another type is instantiated where it is used.
module;
#include <pocketfft_hdronly.h>

export module mcpplibs.mwrap.pocketfft;

export import mcpplibs.mwrap.pocketfft.macros;

export namespace pocketfft {
using ::pocketfft::detail::BACKWARD;
using ::pocketfft::detail::FORWARD;
using ::pocketfft::detail::c2c;
using ::pocketfft::detail::c2r;
using ::pocketfft::detail::dct;
using ::pocketfft::detail::dst;
using ::pocketfft::detail::r2c;
using ::pocketfft::detail::r2r_fftpack;
using ::pocketfft::detail::r2r_genuine_fht;
using ::pocketfft::detail::r2r_genuine_hartley;
using ::pocketfft::detail::r2r_separable_fht;
using ::pocketfft::detail::r2r_separable_hartley;
using ::pocketfft::detail::shape_t;
using ::pocketfft::detail::stride_t;
}  // namespace pocketfft

namespace pocketfft::detail {
extern template void c2c<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const std::complex<float>*, std::complex<float>*, float, std::size_t);
extern template void dct<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, int, const float*, float*, float, bool, std::size_t);
extern template void dst<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, int, const float*, float*, float, bool, std::size_t);
extern template void r2c<float>(const shape_t&, const stride_t&, const stride_t&, std::size_t, bool, const float*, std::complex<float>*, float, std::size_t);
extern template void r2c<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const float*, std::complex<float>*, float, std::size_t);
extern template void c2r<float>(const shape_t&, const stride_t&, const stride_t&, std::size_t, bool, const std::complex<float>*, float*, float, std::size_t);
extern template void c2r<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const std::complex<float>*, float*, float, std::size_t);
extern template void r2r_fftpack<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, bool, const float*, float*, float, std::size_t);
extern template void r2r_separable_hartley<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const float*, float*, float, std::size_t);
extern template void r2r_genuine_hartley<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const float*, float*, float, std::size_t);
extern template void r2r_separable_fht<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const float*, float*, float, std::size_t);
extern template void r2r_genuine_fht<float>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const float*, float*, float, std::size_t);
extern template void c2c<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const std::complex<double>*, std::complex<double>*, double, std::size_t);
extern template void dct<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, int, const double*, double*, double, bool, std::size_t);
extern template void dst<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, int, const double*, double*, double, bool, std::size_t);
extern template void r2c<double>(const shape_t&, const stride_t&, const stride_t&, std::size_t, bool, const double*, std::complex<double>*, double, std::size_t);
extern template void r2c<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const double*, std::complex<double>*, double, std::size_t);
extern template void c2r<double>(const shape_t&, const stride_t&, const stride_t&, std::size_t, bool, const std::complex<double>*, double*, double, std::size_t);
extern template void c2r<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, const std::complex<double>*, double*, double, std::size_t);
extern template void r2r_fftpack<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, bool, bool, const double*, double*, double, std::size_t);
extern template void r2r_separable_hartley<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const double*, double*, double, std::size_t);
extern template void r2r_genuine_hartley<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const double*, double*, double, std::size_t);
extern template void r2r_separable_fht<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const double*, double*, double, std::size_t);
extern template void r2r_genuine_fht<double>(const shape_t&, const stride_t&, const stride_t&, const shape_t&, const double*, double*, double, std::size_t);
}  // namespace pocketfft::detail
