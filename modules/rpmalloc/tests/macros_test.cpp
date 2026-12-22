import std;
import mcpplibs.mwrap.rpmalloc;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::rpmalloc::macros;

static_assert(RPMALLOC_VERSION_MAJOR == 2);
static_assert(RPMALLOC_VERSION_MINOR == 0);
static_assert(RPMALLOC_VERSION_PATCH == 1);
static_assert(RPMALLOC_VERSION_NUMBER == 20001);

UTest rpmalloc_macros{"RPMALLOC_* constants are exported by mcpplibs.mwrap.rpmalloc.macros", tag{"macros"}, [] {
    expect(eq(std::string_view{RPMALLOC_VERSION}, std::string_view{"2.0.1"}));
    expect(eq(RPMALLOC_CACHE_LINE_SIZE, 64));
}};
