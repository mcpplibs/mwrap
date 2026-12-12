// The value macros of mimalloc's headers, as the module's constants: equal to
// the macros of the headers. A macro expands even in a qualified name, so the
// headers' values are taken under other names and the macros undefined before
// the constants are named (docs/usage.md).
#include <mimalloc.h>
#include <mimalloc-stats.h>
#include <mimalloc-profile.h>

namespace header {
constexpr long long MALLOC_VERSION = MI_MALLOC_VERSION;
constexpr long long SMALL_WSIZE_MAX = MI_SMALL_WSIZE_MAX;
constexpr long long SMALL_SIZE_MAX = MI_SMALL_SIZE_MAX;
constexpr long long STAT_VERSION = MI_STAT_VERSION;
constexpr long long BIN_HUGE = MI_BIN_HUGE;
constexpr long long PROFILE_SAMPLE_DATA_MAX_SIZE = MI_PROFILE_SAMPLE_DATA_MAX_SIZE;
constexpr bool HAS_HEAP_STL_ALLOCATOR = (MI_HAS_HEAP_STL_ALLOCATOR) != 0;
}
#undef MI_MALLOC_VERSION
#undef MI_SMALL_WSIZE_MAX
#undef MI_SMALL_SIZE_MAX
#undef MI_STAT_VERSION
#undef MI_BIN_HUGE
#undef MI_PROFILE_SAMPLE_DATA_MAX_SIZE
#undef MI_HAS_HEAP_STL_ALLOCATOR

import std;
import mcpplibs.mwrap.mimalloc.macros;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace m = mcpplibs::mwrap::mimalloc::macros;

UTest mimalloc_macros{"the mimalloc macros", tag{"macros"}, [] {
    expect(m::MI_MALLOC_VERSION == header::MALLOC_VERSION && m::MI_MALLOC_VERSION == 30601) << "MI_MALLOC_VERSION";
    expect(static_cast<long long>(m::MI_SMALL_WSIZE_MAX) == header::SMALL_WSIZE_MAX) << "MI_SMALL_WSIZE_MAX";
    expect(static_cast<long long>(m::MI_SMALL_SIZE_MAX) == header::SMALL_SIZE_MAX) << "MI_SMALL_SIZE_MAX";
    expect(eq(m::MI_STAT_VERSION, header::STAT_VERSION)) << "MI_STAT_VERSION";
    expect(static_cast<long long>(m::MI_BIN_HUGE) == header::BIN_HUGE) << "MI_BIN_HUGE";
    expect(static_cast<long long>(m::MI_PROFILE_SAMPLE_DATA_MAX_SIZE) == header::PROFILE_SAMPLE_DATA_MAX_SIZE) << "MI_PROFILE_SAMPLE_DATA_MAX_SIZE";
    expect(eq(m::MI_HAS_HEAP_STL_ALLOCATOR, header::HAS_HEAP_STL_ALLOCATOR)) << "MI_HAS_HEAP_STL_ALLOCATOR";
}};
