import std;
import mcpplibs.mwrap.recastnavigation;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace nav = mcpplibs::mwrap::recastnavigation;

static_assert(std::string_view{nav::macros::RECASTNAV_VERSION} == "1.6.0");
static_assert(nav::macros::RECASTNAV_VERSION_NUM[1] == 6);
static_assert(nav::macros::RC_SIZE_MAX == std::numeric_limits<rcSizeType>::max());
static_assert(nav::RC_WALKABLE_AREA == 63 && nav::DT_VERTS_PER_POLYGON == 6);

UTest floor_mesh{"Recast rasterizes two floor triangles into sixteen walkable cells", tag{"api"}, [] {
    const float vertices[] = {0, 0, 0,  0, 0, 4,  4, 0, 4,  4, 0, 0};
    const int triangles[] = {0, 1, 2, 0, 2, 3};
    unsigned char areas[2]{};
    rcContext context;
    rcMarkWalkableTriangles(&context, 45, vertices, 4, triangles, 2, areas);
    expect(eq(areas[0], nav::RC_WALKABLE_AREA));
    expect(eq(areas[1], nav::RC_WALKABLE_AREA));

    const float low[] = {0, 0, 0}, high[] = {4, 2, 4};
    rcHeightfield field;
    expect(fatal(rcCreateHeightfield(&context, field, 4, 4, low, high, 1, 0.2f)));
    expect(fatal(rcRasterizeTriangles(&context, vertices, 4, triangles, areas, 2, field)));
    expect(eq(rcGetHeightFieldSpanCount(&context, field), 16));
}};

UTest across_edge{"Detour finds a path across a shared edge", tag{"api"}, [] {
    constexpr auto wall = nav::RC_MESH_NULL_IDX;
    const unsigned short vertices[] = {0, 0, 0,  0, 0, 4,  4, 0, 4,  4, 0, 0};
    // Each triangle lists its vertex indices followed by the neighbour across each edge.
    const unsigned short polygons[] = {0, 1, 2, wall, wall, 1,  0, 2, 3, 0, wall, wall};
    const unsigned short flags[] = {1, 1};
    const unsigned char areas[] = {0, 0};
    dtNavMeshCreateParams params{};
    params.verts = vertices;
    params.vertCount = 4;
    params.polys = polygons;
    params.polyCount = 2;
    params.nvp = 3;
    params.polyFlags = flags;
    params.polyAreas = areas;
    params.cs = params.ch = 1;
    dtVset(params.bmax, 4, 2, 4);

    unsigned char* data = nullptr;
    int bytes = 0;
    expect(fatal(dtCreateNavMeshData(&params, &data, &bytes)));
    std::unique_ptr<unsigned char, decltype(&dtFree)> storage(data, dtFree);
    dtNavMesh mesh;
    dtNavMeshQuery query;
    expect(fatal(dtStatusSucceed(mesh.init(data, bytes, 0))));
    expect(fatal(dtStatusSucceed(query.init(&mesh, 32))));

    const float from[] = {1, 0, 3}, to[] = {3, 0, 1}, extents[] = {0.5f, 1, 0.5f};
    dtQueryFilter filter;
    dtPolyRef start{}, end{}, path[2]{};
    expect(fatal(dtStatusSucceed(query.findNearestPoly(from, extents, &filter, &start, nullptr))));
    expect(fatal(dtStatusSucceed(query.findNearestPoly(to, extents, &filter, &end, nullptr))));
    expect(fatal(start && end && start != end));
    int count = 0;
    const auto status = query.findPath(start, end, from, to, &filter, path, &count, 2);
    expect(eq(status, nav::DT_SUCCESS));
    expect(eq(count, 2));
    expect(eq(path[0], start));
    expect(eq(path[1], end));
}};
