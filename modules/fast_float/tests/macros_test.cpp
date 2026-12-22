import std;
import mcpplibs.mwrap.fast_float;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::fast_float::macros;

static_assert(FASTFLOAT_VERSION_MAJOR == 9);
static_assert(FASTFLOAT_VERSION_MINOR == 0);
static_assert(FASTFLOAT_VERSION_PATCH == 1);

UTest fast_float_macros{"FASTFLOAT_VERSION* constants are exported by mcpplibs.mwrap.fast_float.macros", tag{"macros"}, [] {
    expect(eq(std::string_view{FASTFLOAT_VERSION_STR}, std::string_view{"9.0.1"}));
    expect(eq(FASTFLOAT_VERSION, 90001));
}};
