#include <re2/re2.h>
#include <re2/set.h>
#include <re2/filtered_re2.h>
#include <re2/stringpiece.h>

import std;
import mcpplibs.mwrap.re2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw re2 headers and module name the same entities", tag{"header mix"}, [] {
    int n = 0;
    expect(re2::RE2::FullMatch("99", R"((\d+))", &n));
    expect(eq(n, 99));
}};
