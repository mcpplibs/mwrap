// The mapped macros under mcpplibs::mwrap::nanoflann::macros.
import std;
import mcpplibs.mwrap.nanoflann;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::nanoflann::macros;

static_assert(macros::NANOFLANN_VERSION == 0x020101);
static_assert(macros::NANOFLANN_NODE_ALIGNMENT == 16);
static_assert(macros::NANOFLANN_HAS_MANIFOLDS == 1);

UTest test_macros{"the nanoflann macros", tag{"macros"}, [] {
    expect(eq(std::string_view{macros::NANOFLANN_VERSION_STRING}, std::string_view{"2.1.1"}));
}};
