// The mapped macros (the version, the number of methods) and the X-macro tables of <mwrap/llhttp/macros.hpp>,
// included before the import.
#include <mwrap/llhttp/macros.hpp>
#include <string_view>
import mcpplibs.mwrap.llhttp;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

static_assert(LLHTTP_VERSION_MAJOR == 9 && LLHTTP_VERSION_MINOR == 5 && LLHTTP_VERSION_PATCH == 0);

namespace {

// The tables expand a row each: a count, and a name looked up by number.
#define MWRAP_TEST_COUNT(NUM, NAME, STRING) +1
constexpr int all_methods = 0 HTTP_ALL_METHOD_MAP(MWRAP_TEST_COUNT);
constexpr int statuses = 0 HTTP_STATUS_MAP(MWRAP_TEST_COUNT);
#undef MWRAP_TEST_COUNT

constexpr std::string_view method_string(int method) {
    switch (method) {
#define MWRAP_TEST_CASE(NUM, NAME, STRING) \
    case NUM: return #STRING;
        HTTP_ALL_METHOD_MAP(MWRAP_TEST_CASE)
#undef MWRAP_TEST_CASE
    }
    return {};
}

}  // namespace

UTest test_macros{"the llhttp macros", tag{"macros"}, [] {
    expect(eq(all_methods, HTTP_ALL_METHOD_COUNT));
    expect(statuses > 60);
    expect(eq(method_string(HTTP_GET), std::string_view{"GET"}));
    expect(eq(method_string(HTTP_DESCRIBE), std::string_view{"DESCRIBE"}));
    expect(eq(std::string_view{llhttp_method_name(HTTP_PATCH)}, method_string(HTTP_PATCH)));
}};
