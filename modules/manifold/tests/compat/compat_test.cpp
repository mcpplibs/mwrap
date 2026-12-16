// compat.manifold through <manifold/manifold.h>: built from the upstream sources and linked.
#include <istream>
#include <ostream>
#include <manifold/manifold.h>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"the header's solids are linked and measured", tag{"compat"}, [] {
    const manifold::Manifold cube = manifold::Manifold::Cube(manifold::vec3(2.0), true);
    expect(eq(cube.Status(), manifold::Manifold::Error::NoError));
    expect(near(cube.Volume(), 8.0, 1e-9));
    expect(eq(cube.GetMeshGL().NumTri(), 12u));
}};
