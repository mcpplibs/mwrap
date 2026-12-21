// Clipper2Z through mcpplibs.mwrap.clipper2.usingz: each vertex of the result keeps the z of the input vertex it came from,
// and an intersection's z is what the callback gives — how a result's edges are traced back to their sources.
import std;
import mcpplibs.mwrap.clipper2.usingz;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace Clipper2Lib;

namespace {

Path64 square(std::int64_t x, std::int64_t y, std::int64_t side, z_type tag) {
    return {Point64(x, y, tag), Point64(x + side, y, tag), Point64(x + side, y + side, tag), Point64(x, y + side, tag)};
}

}  // namespace

UTest test_z{"result vertices keep their source's z; intersections take the callback's", tag{"usingz"}, [] {
    static_assert(sizeof(Point64) == 3 * sizeof(std::int64_t));
    Clipper64 clipper;
    clipper.AddSubject({square(0, 0, 100, 1)});
    clipper.AddClip({square(50, 50, 100, 2)});
    clipper.SetZCallback([](const Point64& e1bot, const Point64&, const Point64& e2bot, const Point64&, Point64& point) {
        point.z = 100 * e1bot.z + e2bot.z;  // which two edges crossed here
    });
    Paths64 solution;
    expect(fatal(clipper.Execute(ClipType::Union, FillRule::NonZero, solution)));
    expect(fatal(eq(solution.size(), std::size_t{1})));
    std::set<z_type> tags;
    for (const Point64& point : solution[0]) tags.insert(point.z);
    // Corners of the subject (1), of the clip (2), and the two crossings (one edge of each).
    expect(tags.contains(1) && tags.contains(2));
    expect(tags.contains(102) || tags.contains(201));
    expect(eq(Area(solution), 17500.0));
    const Path64 made = MakePathZ({0, 0, 7, 10, 0, 8});
    expect(eq(made.size(), std::size_t{2}) && eq(made[1].z, z_type{8}));
}};
