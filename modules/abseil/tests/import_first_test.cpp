// Clang reads a translation unit that imports the module first and includes Abseil's headers after it;
// GCC 16 does not (an import followed by an include of the same headers redefines the standard library's
// internals), so there this test is empty and the README states the order: includes first.
#if defined(__clang__)
import mcpplibs.mwrap.abseil;
#include <absl/strings/str_cat.h>
#include <absl/status/status.h>
#endif

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

#if defined(__clang__)
UTest import_first_module_then_headers{"module then headers", tag{"import first"}, [] {
    const absl::Status status = absl::UnavailableError(absl::StrCat("try ", 2));
    expect(eq(status.ToString(), "UNAVAILABLE: try 2"));
}};
#else
UTest import_first_not_for_gcc{"not for gcc", tag{"import first"}, [] {
    skip("with GCC an import before the includes of the same headers redefines the standard library's internals");
}};
#endif
