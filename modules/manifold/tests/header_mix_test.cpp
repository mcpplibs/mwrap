// A translation unit that includes the headers and imports the module sees
// one set of entities: a solid made through the header is a solid to the
// module's names, and the other way.
#include <istream>
#include <ostream>

#include <manifold/manifold.h>

import mcpplibs.mwrap.manifold;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest the_same_entities{"the header's entities and the module's are one", tag{"header mix"}, [] {
    static_assert(std::is_same_v<manifold::vec3, linalg::vec<double, 3>>);
    const ::manifold::Manifold cube = ::manifold::Manifold::Cube(::manifold::vec3(1.0));
    const manifold::MeshGL mesh = cube.GetMeshGL();
    expect(eq(mesh.NumTri(), 12u));
    expect(eq(manifold::Manifold(mesh).NumVert(), 8u));
}};
