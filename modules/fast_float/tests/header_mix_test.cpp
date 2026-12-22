#include <fast_float/fast_float.h>

import std;
import mcpplibs.mwrap.fast_float;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <fast_float/fast_float.h> and module name the same entities", tag{"header mix"}, [] {
    const std::string_view s = "2.5";
    double v = 0.0;
    expect(eq(fast_float::from_chars(s.data(), s.data() + s.size(), v).ec, std::errc{}));
    expect(eq(v, 2.5));
}};
