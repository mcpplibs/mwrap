#include <cglm/call.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.cglm computes dot product and identity matrix", tag{"compat"}, [] {
    vec3 a = {1.0f, 2.0f, 3.0f};
    vec3 b = {4.0f, 5.0f, 6.0f};
    expect(near(glmc_vec3_dot(a, b), 32.0f, 1e-5f));
    mat4 m;
    glmc_mat4_identity(m);
    expect(near(m[0][0], 1.0f, 1e-5f));
    expect(near(m[3][3], 1.0f, 1e-5f));
}};
