// The mapped macro under mcpplibs::mwrap::pocketfft::macros: the plan cache's size the module was built with.
import mcpplibs.mwrap.pocketfft;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::pocketfft::macros;

static_assert(macros::POCKETFFT_CACHE_SIZE == 0);

UTest test_macros{"the pocketfft macros", tag{"macros"}, [] { expect(eq(macros::POCKETFFT_CACHE_SIZE, 0)); }};
