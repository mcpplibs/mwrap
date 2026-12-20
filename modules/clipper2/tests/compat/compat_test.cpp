// compat.clipper2 through its headers: the library is linked and called.
#include <clipper2/clipper.h>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_compat_linked{"the library is linked", tag{"compat"}, [] {
    using namespace Clipper2Lib;
    const Paths64 subject{MakePath({0, 0, 100, 0, 100, 100, 0, 100})}, clip{MakePath({50, 50, 150, 50, 150, 150, 50, 150})};
    expect(eq(Area(Intersect(subject, clip, FillRule::NonZero)), 2500.0));
    ClipperOffset offset;
    offset.AddPaths(subject, JoinType::Miter, EndType::Polygon);
    Paths64 grown;
    offset.Execute(5, grown);
    expect(eq(Area(grown), 12100.0));
}};
