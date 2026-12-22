// The mapped constants under mcpplibs::mwrap::llhttp::macros, in a unit that includes no header of llhttp.
import mcpplibs.mwrap.llhttp;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::llhttp::macros;

static_assert(macros::LLHTTP_VERSION_MAJOR == 9 && macros::LLHTTP_VERSION_MINOR == 5 && macros::LLHTTP_VERSION_PATCH == 0);
static_assert(macros::HTTP_ALL_METHOD_COUNT == 47);

UTest test_mapped{"the mapped constants", tag{"macros"}, [] {
    expect(eq(static_cast<int>(HTTP_GET), 1));
    expect(eq(static_cast<int>(HPE_OK), 0));
    expect(eq(static_cast<int>(HTTP_STATUS_OK), 200));
}};
