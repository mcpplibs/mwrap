// mcpplibs.mwrap.clipper2 — Clipper2 (polygon boolean operations, offsetting, rectangle clipping, Minkowski sums and
// triangulation), as a C++ module. Every exported name is the upstream entity of namespace Clipper2Lib, unchanged, as
// tools/surface.py derives it; the six integer constants upstream declares `const` at namespace scope (internal
// linkage, so they cannot be exported) are re-declared in mcpplibs::mwrap::clipper2. patches/0001 makes the entities
// that the headers' templates use `inline` (DoError, max_coord, ...). The names only Clipper2Z has are in
// mcpplibs.mwrap.clipper2.usingz (feature clipper2-usingz).
module;
#include <clipper2/clipper.h>
#include <clipper2/clipper.triangulation.h>

export module mcpplibs.mwrap.clipper2;

export namespace Clipper2Lib {
// types
using ::Clipper2Lib::Active;
using ::Clipper2Lib::ClipType;
using ::Clipper2Lib::Clipper2Exception;
using ::Clipper2Lib::Clipper64;
using ::Clipper2Lib::ClipperBase;
using ::Clipper2Lib::ClipperD;
using ::Clipper2Lib::ClipperOffset;
using ::Clipper2Lib::DeltaCallback64;
using ::Clipper2Lib::EndType;
using ::Clipper2Lib::FillRule;
using ::Clipper2Lib::HorzJoin;
using ::Clipper2Lib::HorzSegment;
using ::Clipper2Lib::HorzSegmentList;
using ::Clipper2Lib::IntersectNode;
using ::Clipper2Lib::IntersectNodeList;
using ::Clipper2Lib::JoinType;
using ::Clipper2Lib::JoinWith;
using ::Clipper2Lib::LocalMinima;
using ::Clipper2Lib::LocalMinimaList;
using ::Clipper2Lib::LocalMinima_ptr;
using ::Clipper2Lib::Location;
using ::Clipper2Lib::OutPt;
using ::Clipper2Lib::OutPt2;
using ::Clipper2Lib::OutPt2List;
using ::Clipper2Lib::OutRec;
using ::Clipper2Lib::OutRecList;
using ::Clipper2Lib::Path;
using ::Clipper2Lib::Path64;
using ::Clipper2Lib::PathD;
using ::Clipper2Lib::PathType;
using ::Clipper2Lib::Paths;
using ::Clipper2Lib::Paths64;
using ::Clipper2Lib::PathsD;
using ::Clipper2Lib::Point;
using ::Clipper2Lib::Point64;
using ::Clipper2Lib::PointD;
using ::Clipper2Lib::PointInPolygonResult;
using ::Clipper2Lib::PolyPath;
using ::Clipper2Lib::PolyPath64;
using ::Clipper2Lib::PolyPath64List;
using ::Clipper2Lib::PolyPathD;
using ::Clipper2Lib::PolyPathDList;
using ::Clipper2Lib::PolyTree64;
using ::Clipper2Lib::PolyTreeD;
using ::Clipper2Lib::Rect;
using ::Clipper2Lib::Rect64;
using ::Clipper2Lib::RectClip64;
using ::Clipper2Lib::RectClipLines64;
using ::Clipper2Lib::RectD;
using ::Clipper2Lib::ReuseableDataContainer64;
using ::Clipper2Lib::Scanline;
using ::Clipper2Lib::TriangulateResult;
using ::Clipper2Lib::UInt128Struct;
using ::Clipper2Lib::Vertex;
using ::Clipper2Lib::VertexFlags;
using ::Clipper2Lib::is_round_invocable;
// functions
using ::Clipper2Lib::Area;
using ::Clipper2Lib::BooleanOp;
using ::Clipper2Lib::CheckPolytreeFullyContainsChildren;
using ::Clipper2Lib::CheckPrecisionRange;
using ::Clipper2Lib::CrossProduct;
using ::Clipper2Lib::CrossProductSign;
using ::Clipper2Lib::Difference;
using ::Clipper2Lib::Distance;
using ::Clipper2Lib::DistanceSqr;
using ::Clipper2Lib::DotProduct;
using ::Clipper2Lib::Ellipse;
using ::Clipper2Lib::GetBounds;
using ::Clipper2Lib::GetClosestPointOnSegment;
using ::Clipper2Lib::GetLineIntersectPt;
using ::Clipper2Lib::GetSign;
using ::Clipper2Lib::InflatePaths;
using ::Clipper2Lib::Intersect;
using ::Clipper2Lib::IsCollinear;
using ::Clipper2Lib::IsPositive;
using ::Clipper2Lib::Length;
using ::Clipper2Lib::MakePath;
using ::Clipper2Lib::MakePathD;
using ::Clipper2Lib::MidPoint;
using ::Clipper2Lib::MinkowskiDiff;
using ::Clipper2Lib::MinkowskiSum;
using ::Clipper2Lib::MultiplyUInt64;
using ::Clipper2Lib::NearCollinear;
using ::Clipper2Lib::NearEqual;
using ::Clipper2Lib::Path2ContainsPath1;
using ::Clipper2Lib::PerpendicDistFromLineSqrd;
using ::Clipper2Lib::PointInPolygon;
using ::Clipper2Lib::PolyTreeToPaths64;
using ::Clipper2Lib::PolyTreeToPathsD;
using ::Clipper2Lib::ProductsAreEqual;
using ::Clipper2Lib::RDP;
using ::Clipper2Lib::RamerDouglasPeucker;
using ::Clipper2Lib::RectClip;
using ::Clipper2Lib::RectClipLines;
using ::Clipper2Lib::ReflectPoint;
using ::Clipper2Lib::ScalePath;
using ::Clipper2Lib::ScalePaths;
using ::Clipper2Lib::ScaleRect;
using ::Clipper2Lib::SegmentsIntersect;
using ::Clipper2Lib::SimplifyPath;
using ::Clipper2Lib::SimplifyPaths;
using ::Clipper2Lib::Sqr;
using ::Clipper2Lib::StripDuplicates;
using ::Clipper2Lib::StripNearEqual;
using ::Clipper2Lib::TransformPath;
using ::Clipper2Lib::TransformPaths;
using ::Clipper2Lib::TranslatePath;
using ::Clipper2Lib::TranslatePaths;
using ::Clipper2Lib::TranslatePoint;
using ::Clipper2Lib::TriSign;
using ::Clipper2Lib::Triangulate;
using ::Clipper2Lib::TrimCollinear;
using ::Clipper2Lib::Union;
using ::Clipper2Lib::Xor;
using ::Clipper2Lib::operator&;
using ::Clipper2Lib::operator<<;
using ::Clipper2Lib::operator|;
// variables (inline by patches/0001)
using ::Clipper2Lib::max_coord;
using ::Clipper2Lib::min_coord;
}

export namespace mcpplibs::mwrap::clipper2 {
inline constexpr int precision_error_i = ::Clipper2Lib::precision_error_i;
inline constexpr int scale_error_i = ::Clipper2Lib::scale_error_i;
inline constexpr int non_pair_error_i = ::Clipper2Lib::non_pair_error_i;
inline constexpr int undefined_error_i = ::Clipper2Lib::undefined_error_i;
inline constexpr int range_error_i = ::Clipper2Lib::range_error_i;
inline constexpr int CLIPPER2_MAX_DEC_PRECISION = ::Clipper2Lib::CLIPPER2_MAX_DEC_PRECISION;
// clipper.version.h's, at global scope in the header.
inline constexpr const char* CLIPPER2_VERSION = ::CLIPPER2_VERSION;
}  // namespace mcpplibs::mwrap::clipper2
