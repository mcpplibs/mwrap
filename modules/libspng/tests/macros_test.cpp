import std;
import mcpplibs.mwrap.libspng;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::libspng::macros;

static_assert(SPNG_VERSION_MAJOR == 0);
static_assert(SPNG_VERSION_MINOR == 7);
static_assert(SPNG_VERSION_PATCH == 4);

UTest libspng_macros{"SPNG_VERSION_* macros are exported by mcpplibs.mwrap.libspng.macros", tag{"macros"}, [] {
    expect(eq(SPNG_VERSION_MAJOR, 0));
    expect(eq(SPNG_VERSION_MINOR, 7));
    expect(eq(SPNG_VERSION_PATCH, 4));
}};
