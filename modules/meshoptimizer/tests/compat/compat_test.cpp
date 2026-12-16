// compat.meshoptimizer through <meshoptimizer.h>: built from the upstream sources and linked.
#include <meshoptimizer.h>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"the header's functions are linked", tag{"compat"}, [] {
    expect(eq(meshopt_quantizeUnorm(1.0f, 8), 255));
    expect(eq(MESHOPTIMIZER_VERSION, 1030));
    const unsigned int indices[3] = {0, 1, 2};
    unsigned int out[3] = {};
    meshopt_optimizeVertexCache(out, indices, 3, 3);
    expect(eq(out[0], indices[0]));
    expect(eq(out[1], indices[1]));
    expect(eq(out[2], indices[2]));
}};
