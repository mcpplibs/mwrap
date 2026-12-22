#include <cglm/call.h>

import std;
import mcpplibs.mwrap.cglm;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <cglm/call.h> and module name the same entities", tag{"mix"}, [] {
    vec3 a = {1.0f, 2.0f, 3.0f};
    vec3 b = {4.0f, 5.0f, 6.0f};
    expect(near(glmc_vec3_dot(a, b), 32.0f, 1e-5f));
}};
