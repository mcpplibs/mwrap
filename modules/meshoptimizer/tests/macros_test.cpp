// The macro values through mcpplibs.mwrap.meshoptimizer.macros.
import mcpplibs.mwrap.meshoptimizer.macros;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace macros = mcpplibs::mwrap::meshoptimizer::macros;

static_assert(macros::MESHOPTIMIZER_VERSION == 1030);

UTest version_constant{"MESHOPTIMIZER_VERSION is the constant 1030", tag{"macros"}, [] {
    expect(eq(macros::MESHOPTIMIZER_VERSION % 1000, 30));
    expect(eq(macros::MESHOPTIMIZER_VERSION / 1000, 1));
}};
