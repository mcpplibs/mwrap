// A unit that includes <clipper2/clipper.h> and imports the module: every #include before the first import.
#include <clipper2/clipper.h>
import std;
import mcpplibs.mwrap.clipper2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_header_mix{"the header and the module name the same entities", tag{"header-mix"}, [] {
    Clipper2Lib::Clipper64 clipper;
    clipper.AddSubject({Clipper2Lib::Path64{{0, 0}, {10, 0}, {10, 10}, {0, 10}}});
    Clipper2Lib::Paths64 solution;
    expect(clipper.Execute(Clipper2Lib::ClipType::Union, Clipper2Lib::FillRule::NonZero, solution));
    expect(eq(Clipper2Lib::Area(solution), 100.0));
}};
