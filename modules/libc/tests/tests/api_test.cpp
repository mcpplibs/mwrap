// The module over the target's C library: the streams written through stdout()
// and stderr(), errno() as the lvalue the library sets, the stdio constants in
// use, and the function-like macros of <mwrap/libc/macros.hpp>.
#include <mwrap/libc/macros.hpp>
import mcpplibs.mwrap.libc;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace c = mcpplibs::mwrap::libc::macros;

static int sum(int count, ...)
{
    va_list args;
    va_start(args, count);
    int total = 0;
    for (int i = 0; i < count; ++i) total += va_arg(args, int);
    va_end(args);
    return total;
}

struct Pair {
    char tag;
    double value;
};

UTest libc_api_test{"the libc api", tag{"api"}, [] {
    // The streams are the C library's: what goes through one is in order with the other calls.
    expect(std::fputs("", c::stdout()) != c::EOF && std::fflush(c::stdout()) == 0) << "fputs and fflush on stdout()";
    expect(ne(std::fputs("api_test writes to stderr()\n", c::stderr()), c::EOF)) << "fputs on stderr()";
    expect(c::stdin() != nullptr && c::stdout() != c::stderr()) << "three distinct streams";

    // errno() is the object the library sets.
    c::errno() = 0;
    const long big = std::strtol("99999999999999999999999", nullptr, 10);
    expect(big == c::LONG_MAX && c::errno() == c::ERANGE) << "strtol sets errno() to ERANGE";
    c::errno() = c::EDOM;
    expect(eq(c::errno(), c::EDOM)) << "errno() is assignable";

    // A temporary file through the stdio constants.
    std::FILE* f = std::tmpfile();
    char buffer[c::BUFSIZ];
    expect(f != nullptr && std::setvbuf(f, buffer, c::_IOFBF, sizeof buffer) == 0) << "setvbuf with _IOFBF and BUFSIZ";
    std::fputs("abc", f);
    expect(std::fseek(f, 0, c::SEEK_SET) == 0 && std::fgetc(f) == 'a') << "fseek to SEEK_SET";
    expect(std::fseek(f, 0, c::SEEK_END) == 0 && std::fgetc(f) == c::EOF) << "fgetc at the end is EOF";
    std::fclose(f);

    // Limits and the environment.
    // <mwrap/libc/macros.hpp> undefines the object-like macros its headers bring, so the
    // mapped names are usable in this unit on every C library.
    expect(c::CHAR_BIT == 8 && c::INT_MAX == std::numeric_limits<int>::max()
              && c::SIZE_MAX == std::numeric_limits<std::size_t>::max()) << "CHAR_BIT, INT_MAX, SIZE_MAX";
    expect(c::MB_CUR_MAX() >= 1 && c::EXIT_SUCCESS == 0 && c::RAND_MAX >= 32767) << "MB_CUR_MAX(), EXIT_SUCCESS, RAND_MAX";
    expect(c::INFINITY() == std::numeric_limits<float>::infinity() && c::NAN() != c::NAN()) << "INFINITY() and NAN()";
    expect(ne(std::setlocale(c::LC_ALL, "C"), nullptr)) << "setlocale(LC_ALL)";

    // The function-like macros.
    expect(eq(sum(3, 1, 2, 3), 6)) << "va_start, va_arg, va_end";
    expect(offsetof(Pair, tag) == 0 && offsetof(Pair, value) >= sizeof(char)) << "offsetof";
    expect(INT64_C(1) << 40 == 1099511627776) << "INT64_C";
    std::jmp_buf env;
    volatile int jumped = 0;
    if (setjmp(env) == 0) {
        jumped = 1;
        std::longjmp(env, 7);
    }
    expect(eq(jumped, 1)) << "setjmp and longjmp";

}};
