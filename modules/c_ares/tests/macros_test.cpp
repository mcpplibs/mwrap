// The macros of the headers: constants in mcpplibs::mwrap::c_ares::macros, checked at compile time.
import mcpplibs.mwrap.c_ares;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::c_ares::macros;

static_assert(macros::ARES_VERSION_MAJOR == 1);
static_assert(macros::ARES_VERSION_MINOR == 34);
static_assert(macros::ARES_VERSION_PATCH == 9);
static_assert(macros::ARES_VERSION == ((1 << 16) | (34 << 8) | 9));

// The option flags are distinct bits, as ares_init_options() reads them.
static_assert(macros::ARES_OPT_FLAGS == (1 << 0));
static_assert(macros::ARES_OPT_TIMEOUT == (1 << 1));
static_assert(macros::ARES_OPT_TRIES == (1 << 2));
static_assert((macros::ARES_OPT_SERVERS & macros::ARES_OPT_DOMAINS) == 0);
static_assert(macros::ARES_FLAG_USEVC == (1 << 0));
static_assert(macros::ARES_FLAG_EDNS == (1 << 8));

// A macro that is an expression of other macros keeps its value.
static_assert(macros::ARES_AI_MASK == (macros::ARES_AI_CANONNAME | macros::ARES_AI_NUMERICHOST | macros::ARES_AI_PASSIVE |
                                       macros::ARES_AI_NUMERICSERV | macros::ARES_AI_V4MAPPED | macros::ARES_AI_ALL |
                                       macros::ARES_AI_ADDRCONFIG));
static_assert(macros::ARES_LIB_INIT_ALL == macros::ARES_LIB_INIT_WIN32);
static_assert(macros::ARES_GETSOCK_MAXNUM == 16);

// ares_getsock() returns one bit for each readable socket, and another 16 bits up for each writable one.
static_assert(macros::ARES_GETSOCK_READABLE(0b101, 0) != 0);
static_assert(macros::ARES_GETSOCK_READABLE(0b101, 1) == 0);
static_assert(macros::ARES_GETSOCK_READABLE(0b101, 2) != 0);
static_assert(macros::ARES_GETSOCK_WRITABLE(1 << 16, 0) != 0);
static_assert(macros::ARES_GETSOCK_WRITABLE(1 << 16, 1) == 0);
static_assert(macros::ARES_GETSOCK_WRITABLE(1 << 17, 1) != 0);

UTest c_ares_macros_test{"the macro constants", tag{"macros"}, [] {
    // The same constants through the functions at run time (the compile-time checks above are the main contract).
    expect(ne(macros::ARES_GETSOCK_READABLE(0b100, 2), 0));
    expect(eq(macros::ARES_GETSOCK_WRITABLE(0b100, 2), 0));
}};
