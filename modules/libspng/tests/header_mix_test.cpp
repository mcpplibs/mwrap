#include <spng.h>

import std;
import mcpplibs.mwrap.libspng;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <spng.h> and module name the same entities", tag{"mix"}, [] {
    expect(eq(std::string_view{spng_version_string()}, std::string_view{"0.7.4"}));
}};
