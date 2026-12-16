// mcpplibs.mwrap.manifold — Manifold, the library for solids that stay solid (booleans, hulls,
// level sets, slices and extrusions), as a C++ module. Every exported name is the upstream entity
// of <manifold/manifold.h> and <manifold/polygon.h>, in the namespace upstream declares it in:
// `manifold`, `manifold::math`, and `linalg` (the vectors, matrices and their operators).
// Written by tools/surface.py from the headers as the compiler reads them (tools/surface.json;
// tools/check_exports.py holds the three together).
module;
// <manifold/mesh.h> names std::istream and std::ostream without their header.
#include <istream>
#include <ostream>
#include <manifold/manifold.h>
#include <manifold/polygon.h>

export module mcpplibs.mwrap.manifold;

export namespace manifold {
// namespace aliases
namespace la = ::linalg;
// types
using ::manifold::Box;
using ::manifold::CsgLeafNode;
using ::manifold::CsgNode;
using ::manifold::ExecutionContext;
using ::manifold::ExecutionParams;
using ::manifold::Manifold;
using ::manifold::MeshGL;
using ::manifold::MeshGL64;
using ::manifold::MeshGLP;
using ::manifold::OpType;
using ::manifold::PolyVert;
using ::manifold::Polygons;
using ::manifold::PolygonsIdx;
using ::manifold::Quality;
using ::manifold::RayHit;
using ::manifold::Rect;
using ::manifold::SimplePolygon;
using ::manifold::SimplePolygonIdx;
using ::manifold::Smoothness;
using ::manifold::VecView;
using ::manifold::bvec4;
using ::manifold::ivec2;
using ::manifold::ivec3;
using ::manifold::ivec4;
using ::manifold::mat2;
using ::manifold::mat2x3;
using ::manifold::mat3;
using ::manifold::mat3x2;
using ::manifold::mat3x4;
using ::manifold::mat4;
using ::manifold::mat4x2;
using ::manifold::mat4x3;
using ::manifold::quat;
using ::manifold::vec2;
using ::manifold::vec3;
using ::manifold::vec4;
// functions and operators
using ::manifold::ManifoldParams;
using ::manifold::ReadOBJ;
using ::manifold::Triangulate;
using ::manifold::TriangulateIdx;
using ::manifold::WriteOBJ;
using ::manifold::cosd;
using ::manifold::degrees;
using ::manifold::radians;
using ::manifold::sind;
using ::manifold::smoothstep;
}  // namespace manifold

export namespace manifold::math {
// functions and operators
using ::manifold::math::AsUint64;
using ::manifold::math::CosKernel;
using ::manifold::math::FromUint64;
using ::manifold::math::HighWord;
using ::manifold::math::LowWord;
using ::manifold::math::RemPio2;
using ::manifold::math::SinKernel;
using ::manifold::math::TanKernel;
using ::manifold::math::WithLowWord;
using ::manifold::math::acos;
using ::manifold::math::asin;
using ::manifold::math::atan;
using ::manifold::math::atan2;
using ::manifold::math::cos;
using ::manifold::math::sin;
using ::manifold::math::tan;
}  // namespace manifold::math

export namespace linalg {
// types
using ::linalg::apply_t;
using ::linalg::converter;
using ::linalg::fwd_axis;
using ::linalg::identity_t;
using ::linalg::mat;
using ::linalg::mm_apply_t;
using ::linalg::no_mm_apply_t;
using ::linalg::scalar_t;
using ::linalg::vec;
using ::linalg::z_range;
// functions and operators
using ::linalg::abs;
using ::linalg::acos;
using ::linalg::adjugate;
using ::linalg::all;
using ::linalg::angle;
using ::linalg::any;
using ::linalg::apply;
using ::linalg::argmax;
using ::linalg::argmin;
using ::linalg::asin;
using ::linalg::atan;
using ::linalg::atan2;
using ::linalg::begin;
using ::linalg::clamp;
using ::linalg::cmul;
using ::linalg::comatrix;
using ::linalg::compare;
using ::linalg::copysign;
using ::linalg::cos;
using ::linalg::cross;
using ::linalg::determinant;
using ::linalg::diagonal;
using ::linalg::distance;
using ::linalg::distance2;
using ::linalg::dot;
using ::linalg::end;
using ::linalg::equal;
using ::linalg::fold;
using ::linalg::frustum_matrix;
using ::linalg::gequal;
using ::linalg::greater;
using ::linalg::inverse;
using ::linalg::isfinite;
using ::linalg::length;
using ::linalg::length2;
using ::linalg::lequal;
using ::linalg::lerp;
using ::linalg::less;
using ::linalg::lookat_matrix;
using ::linalg::map;
using ::linalg::max;
using ::linalg::maxelem;
using ::linalg::min;
using ::linalg::minelem;
using ::linalg::mul;
using ::linalg::nequal;
using ::linalg::nlerp;
using ::linalg::normalize;
using ::linalg::operator!;
using ::linalg::operator!=;
using ::linalg::operator%;
using ::linalg::operator%=;
using ::linalg::operator&;
using ::linalg::operator&=;
using ::linalg::operator*;
using ::linalg::operator*=;
using ::linalg::operator+;
using ::linalg::operator+=;
using ::linalg::operator-;
using ::linalg::operator-=;
using ::linalg::operator/;
using ::linalg::operator/=;
using ::linalg::operator<;
using ::linalg::operator<<;
using ::linalg::operator<<=;
using ::linalg::operator<=;
using ::linalg::operator==;
using ::linalg::operator>;
using ::linalg::operator>=;
using ::linalg::operator>>;
using ::linalg::operator>>=;
using ::linalg::operator^;
using ::linalg::operator^=;
using ::linalg::operator|;
using ::linalg::operator|=;
using ::linalg::operator~;
using ::linalg::outerprod;
using ::linalg::perspective_matrix;
using ::linalg::pose_matrix;
using ::linalg::product;
using ::linalg::qangle;
using ::linalg::qaxis;
using ::linalg::qconj;
using ::linalg::qexp;
using ::linalg::qinv;
using ::linalg::qlog;
using ::linalg::qmat;
using ::linalg::qmul;
using ::linalg::qnlerp;
using ::linalg::qpow;
using ::linalg::qrot;
using ::linalg::qslerp;
using ::linalg::qxdir;
using ::linalg::qydir;
using ::linalg::qzdir;
using ::linalg::rot;
using ::linalg::rotation_matrix;
using ::linalg::rotation_quat;
using ::linalg::rotx;
using ::linalg::roty;
using ::linalg::rotz;
using ::linalg::scaling_matrix;
using ::linalg::select;
using ::linalg::sin;
using ::linalg::slerp;
using ::linalg::sqrt;
using ::linalg::submat;
using ::linalg::subvec;
using ::linalg::sum;
using ::linalg::swizzle;
using ::linalg::tan;
using ::linalg::trace;
using ::linalg::translation_matrix;
using ::linalg::transpose;
using ::linalg::uangle;
using ::linalg::zip;
}  // namespace linalg

// The headers' constants of internal linkage (constexpr, not inline: every includer has its own, and
// none can be exported), again under their names with their types and values.
export namespace mcpplibs::mwrap::manifold {
inline constexpr auto DEFAULT_ANGLE = ::manifold::DEFAULT_ANGLE;
inline constexpr auto DEFAULT_LENGTH = ::manifold::DEFAULT_LENGTH;
inline constexpr auto DEFAULT_SEGMENTS = ::manifold::DEFAULT_SEGMENTS;
inline constexpr auto kHalfPi = ::manifold::kHalfPi;
inline constexpr auto kPi = ::manifold::kPi;
inline constexpr auto kTwoPi = ::manifold::kTwoPi;
inline constexpr auto identity = ::linalg::identity;
}  // namespace mcpplibs::mwrap::manifold
