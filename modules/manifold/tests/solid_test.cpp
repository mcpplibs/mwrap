// The library through the module alone: solids made, combined, measured, read
// back as meshes; an outline raised into a solid, a solid cut into an outline.
import std;
import mcpplibs.mwrap.manifold;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

using manifold::Manifold;
using manifold::MeshGL;
using manifold::vec2;
using manifold::vec3;

namespace {

// Component by component: cl.exe does not find linalg's operator== through the module (C2676).
bool same(const vec3& a, const vec3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

}  // namespace

UTest a_cube_is_six_faces{"a cube is six faces of two triangles", tag{"api"}, [] {
    const Manifold cube = Manifold::Cube(vec3(2.0), true);
    expect(eq(cube.Status(), Manifold::Error::NoError));
    expect(eq(cube.NumVert(), 8u));
    expect(eq(cube.NumTri(), 12u));
    expect(eq(cube.Genus(), 0));
    expect(near(cube.Volume(), 8.0, 1e-9));
    expect(near(cube.SurfaceArea(), 24.0, 1e-9));
    const manifold::Box box = cube.BoundingBox();
    expect(same(box.min, vec3(-1.0)));
    expect(same(box.max, vec3(1.0)));
}};

UTest booleans_keep_volumes{"booleans keep the volumes they should", tag{"api"}, [] {
    const Manifold one = Manifold::Cube(vec3(2.0));
    const Manifold other = one.Translate(vec3(1.0, 0.0, 0.0));
    expect(near((one + other).Volume(), 12.0, 1e-9));
    expect(near((one - other).Volume(), 4.0, 1e-9));
    expect(near((one ^ other).Volume(), 4.0, 1e-9));
    expect(near(one.Boolean(other, manifold::OpType::Subtract).Volume(), 4.0, 1e-9));
    const Manifold drilled = Manifold::Cube(vec3(2.0), true) - Manifold::Cylinder(4.0, 0.5, 0.5, 32, true);
    expect(eq(drilled.Status(), Manifold::Error::NoError));
    expect(eq(drilled.Genus(), 1));
    expect(lt(drilled.Volume(), 8.0));
    expect(gt(drilled.Volume(), 8.0 - mcpplibs::mwrap::manifold::kPi * 0.25 * 2.0 - 1e-9));
}};

UTest same_inputs_same_mesh{"the same inputs give the same mesh every time", tag{"api"}, [] {
    const auto made = [] {
        const Manifold solid = Manifold::Sphere(1.0, 24) - Manifold::Cube(vec3(1.0)) + Manifold::Cylinder(2.0, 0.25, 0.25, 16).Rotate(90.0, 0.0, 0.0);
        return solid.GetMeshGL();
    };
    const MeshGL first = made(), second = made();
    expect(not first.vertProperties.empty());
    expect(eq(first.vertProperties, second.vertProperties));
    expect(eq(first.triVerts, second.triVerts));
}};

// A mesh's triangles as the places of their corners — each from its least corner, the triangles in order —
// hashed (FNV-1a): the same for two meshes of the same triangles, whatever order they and their corners are in.
std::uint64_t triangles_of(const MeshGL& mesh) {
    std::vector<std::array<std::uint32_t, 9>> triangles;
    for (std::size_t at = 0; at < mesh.triVerts.size(); at += 3) {
        std::array<std::array<std::uint32_t, 3>, 3> corners;
        for (std::size_t corner = 0; corner < 3; ++corner)
            for (std::size_t axis = 0; axis < 3; ++axis) corners[corner][axis] = std::bit_cast<std::uint32_t>(mesh.vertProperties[mesh.triVerts[at + corner] * mesh.numProp + axis]);
        std::ranges::rotate(corners, std::ranges::min_element(corners));
        triangles.push_back({corners[0][0], corners[0][1], corners[0][2], corners[1][0], corners[1][1], corners[1][2], corners[2][0], corners[2][1], corners[2][2]});
    }
    std::ranges::sort(triangles);
    std::uint64_t hash = 0xcbf29ce484222325ull;
    for (const std::array<std::uint32_t, 9>& triangle : triangles)
        for (const std::uint32_t word : triangle)
            for (int byte = 0; byte < 4; ++byte) hash = (hash ^ ((word >> (byte * 8)) & 0xffu)) * 0x100000001b3ull;
    return hash;
}

UTest same_triangles_everywhere{"the same triangles on every platform", tag{"api"}, [] {
    const Manifold solid = (Manifold::Sphere(1.0, 32) - Manifold::Cube(vec3(1.0)).Rotate(10.0, 20.0, 30.0)) + Manifold::Cylinder(2.5, 0.3, 0.2, 24).Rotate(33.0, 0.0, 12.0).Translate(vec3(0.1, 0.2, -0.3));
    expect(fatal(eq(solid.Status(), Manifold::Error::NoError)));
    const MeshGL mesh = solid.GetMeshGL();
    expect(eq(mesh.NumTri(), std::size_t{694}));
    expect(eq(mesh.NumVert(), std::size_t{349}));
    expect(eq(triangles_of(mesh), std::uint64_t{0xaf5914a8b88f2428ull})) << std::format("{:x}", triangles_of(mesh));
}};

UTest mesh_in_solid_out{"a mesh goes in and comes out a solid", tag{"api"}, [] {
    MeshGL mesh;
    mesh.numProp = 3;
    mesh.vertProperties = {0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1};
    mesh.triVerts = {0, 2, 1, 0, 1, 3, 1, 2, 3, 0, 3, 2};
    const Manifold solid(mesh);
    expect(fatal(eq(solid.Status(), Manifold::Error::NoError)));
    expect(near(solid.Volume(), 1.0 / 6.0, 1e-12));
    const MeshGL back = solid.GetMeshGL();
    expect(eq(back.NumVert(), 4u));
    expect(eq(back.NumTri(), 4u));
    mesh.triVerts.resize(9);
    expect(eq(Manifold(mesh).Status(), Manifold::Error::NotManifold));
}};

UTest hulls_splits_transforms{"hulls, splits and transforms", tag{"api"}, [] {
    const Manifold two = Manifold::Compose({Manifold::Cube(vec3(1.0)), Manifold::Cube(vec3(1.0)).Translate(vec3(3.0, 0.0, 0.0))});
    expect(eq(two.Decompose().size(), 2u));
    expect(near(two.Hull().Volume(), 4.0, 1e-9));
    const auto [above, below] = Manifold::Cube(vec3(2.0), true).SplitByPlane(vec3(0.0, 0.0, 1.0), 0.5);
    expect(near(above.Volume(), 2.0, 1e-9));
    expect(near(below.Volume(), 6.0, 1e-9));
    expect(near(Manifold::Cube(vec3(1.0)).Scale(vec3(2.0, 3.0, 4.0)).Volume(), 24.0, 1e-9));
}};

UTest linalg_vectors{"linalg's vectors and their operators come with the module", tag{"api"}, [] {
    const vec3 along(1.0, 2.0, 2.0);
    expect(near(linalg::length(along), 3.0, 1e-12));
    expect(near(linalg::dot(along, vec3(1.0, 0.0, 0.0)), 1.0, 1e-12));
    expect(same(linalg::cross(vec3(1.0, 0.0, 0.0), vec3(0.0, 1.0, 0.0)), vec3(0.0, 0.0, 1.0)));
    expect(same(along * 2.0 - along, along));
    expect(same(manifold::la::normalize(vec3(0.0, 0.0, 5.0)), vec3(0.0, 0.0, 1.0)));
    const manifold::mat3 turn = manifold::mat3(linalg::rotation_matrix(linalg::rotation_quat(vec3(0.0, 0.0, 1.0), mcpplibs::mwrap::manifold::kHalfPi)));
    const vec3 turned = turn * vec3(1.0, 0.0, 0.0);
    expect(near(turned.y, 1.0, 1e-12));
    expect(near(manifold::degrees(mcpplibs::mwrap::manifold::kPi), 180.0, 1e-12));
    expect(near(manifold::sind(30.0), 0.5, 1e-12));
    expect(near(manifold::math::cos(0.0), 1.0, 1e-12));
}};

UTest outline_raise_cut{"an outline is raised into a solid and cut from one", tag{"api"}, [] {
    const manifold::Polygons square{{{-1, -1}, {1, -1}, {1, 1}, {-1, 1}}};
    const Manifold raised = Manifold::Extrude(square, 3.0);
    expect(near(raised.Volume(), 12.0, 1e-9));
    expect(near(Manifold::Revolve({{{1, 0}, {2, 0}, {2, 1}, {1, 1}}}, 64).Volume(), mcpplibs::mwrap::manifold::kPi * 3.0, 0.05));
    double area = 0;
    for (const manifold::SimplePolygon& loop : raised.Slice(1.5))
        for (std::size_t at = 0; at < loop.size(); ++at) area += linalg::cross(loop[at], loop[(at + 1) % loop.size()]) / 2;
    expect(near(area, 4.0, 1e-9));
    area = 0;
    for (const manifold::SimplePolygon& loop : raised.Project())
        for (std::size_t at = 0; at < loop.size(); ++at) area += linalg::cross(loop[at], loop[(at + 1) % loop.size()]) / 2;
    expect(near(area, 4.0, 1e-9));
    expect(eq(manifold::Triangulate(square).size(), 2u));
    expect(eq(mcpplibs::mwrap::manifold::DEFAULT_SEGMENTS, 0));
}};
