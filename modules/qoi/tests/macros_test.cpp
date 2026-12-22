import std;
import mcpplibs.mwrap.qoi;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::qoi::macros;

static_assert(QOI_SRGB == 0);
static_assert(QOI_LINEAR == 1);

UTest qoi_macros{"QOI_SRGB and QOI_LINEAR are exported by mcpplibs.mwrap.qoi.macros", tag{"macros"}, [] {
    expect(eq(QOI_SRGB, 0));
    expect(eq(QOI_LINEAR, 1));
}};
