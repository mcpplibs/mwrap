#include <fast_float/fast_float.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.fast_float parses double accurately", tag{"compat"}, [] {
    const std::string_view s = "3.141592653589793";
    double v = 0.0;
    auto res = fast_float::from_chars(s.data(), s.data() + s.size(), v);
    expect(eq(res.ec, std::errc{}));
    expect(near(v, 3.141592653589793, 1e-15));
}};
