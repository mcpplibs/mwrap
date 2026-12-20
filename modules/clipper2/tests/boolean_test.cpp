// Clipper2 through the module: the four boolean operations and both fill rules on integer polygons, with exact areas;
// the same input twice gives the same output; offsetting, rectangle clipping, a Minkowski sum and triangulation.
import std;
import mcpplibs.mwrap.clipper2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace Clipper2Lib;

namespace {

Path64 square(std::int64_t x, std::int64_t y, std::int64_t side) {
    return {Point64(x, y), Point64(x + side, y), Point64(x + side, y + side), Point64(x, y + side)};
}

}  // namespace

UTest test_booleans{"union, intersection, difference and xor of two squares, by area", tag{"boolean"}, [] {
    const Paths64 subject{square(0, 0, 100)}, clip{square(50, 50, 100)};
    expect(eq(Area(Union(subject, clip, FillRule::NonZero)), 17500.0));
    expect(eq(Area(Intersect(subject, clip, FillRule::NonZero)), 2500.0));
    expect(eq(Area(Difference(subject, clip, FillRule::NonZero)), 7500.0));
    expect(eq(std::abs(Area(Xor(subject, clip, FillRule::NonZero))), 15000.0));
    // Determinism: integer coordinates, the same input, the same output point for point.
    expect(Union(subject, clip, FillRule::NonZero) == Union(subject, clip, FillRule::NonZero));
}};

UTest test_fill_rules{"a square drawn twice: even-odd cancels it, non-zero keeps it", tag{"boolean"}, [] {
    const Paths64 twice{square(0, 0, 10), square(0, 0, 10)};
    expect(Union(twice, FillRule::EvenOdd).empty());
    expect(eq(Area(Union(twice, FillRule::NonZero)), 100.0));
    // A hole wound the other way: non-zero leaves the ring.
    Path64 hole = square(3, 3, 4);
    hole = Path64(hole.rbegin(), hole.rend());
    expect(eq(Area(Union(Paths64{square(0, 0, 10), hole}, FillRule::NonZero)), 84.0));
}};

UTest test_offset{"a square grown with mitred and round joins, and shrunk", tag{"offset"}, [] {
    const Paths64 one{square(0, 0, 100)};
    expect(eq(Area(InflatePaths(one, 10, JoinType::Miter, EndType::Polygon)), 14400.0));
    const double round = Area(InflatePaths(one, 10, JoinType::Round, EndType::Polygon));
    expect(round > 10000 + 4000 + 300 && round < 14400);  // 10000 + 4000 + pi * 100 = 14314.16
    expect(eq(Area(InflatePaths(one, -10, JoinType::Miter, EndType::Polygon)), 6400.0));
}};

UTest test_rect_minkowski_triangulate{"a rectangle clip, a Minkowski sum and a triangulation", tag{"other"}, [] {
    const Paths64 clipped = RectClip(Rect64(25, 25, 75, 75), Paths64{square(0, 0, 50)});
    expect(eq(Area(clipped), 625.0));
    const Paths64 sum = MinkowskiSum(square(-5, -5, 10), square(0, 0, 100), true);
    expect(eq(Area(Union(sum, FillRule::NonZero)), 4000.0));  // the 10-wide ring swept around the square: 110² − 90²
    Paths64 triangles;
    expect(Triangulate(Paths64{square(0, 0, 10)}, triangles) == TriangulateResult::success);
    expect(eq(triangles.size(), std::size_t{2}));
    double total = 0;
    for (const Path64& triangle : triangles) {
        expect(eq(triangle.size(), std::size_t{3}));
        total += std::abs(Area(triangle));
    }
    expect(eq(total, 100.0));
}};

UTest test_doubles{"PathsD: a union at two decimal places", tag{"boolean"}, [] {
    const PathsD a{PathD{PointD(0.0, 0.0), PointD(1.5, 0.0), PointD(1.5, 1.5), PointD(0.0, 1.5)}};
    const PathsD b{PathD{PointD(0.75, 0.75), PointD(2.25, 0.75), PointD(2.25, 2.25), PointD(0.75, 2.25)}};
    expect(std::abs(Area(Union(a, b, FillRule::NonZero, 2)) - 3.9375) < 1e-9);
}};
