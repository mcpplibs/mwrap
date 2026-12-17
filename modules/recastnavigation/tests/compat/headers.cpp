#include <Recast.h>
#include <recastnavigation/DetourNavMesh.h>
#include <recastnavigation/DetourNavMeshQuery.h>
#include <recastnavigation/version.h>

import mcpplibs.mtest;
using namespace mcpplibs::mtest;

UTest headers{"calculate grid dimensions and load a Detour mesh", tag{"compat"}, [] {
    constexpr int version[] = {RECASTNAV_VERSION_NUM};
    static_assert(version[0] == 1 && version[1] == 6 && version[2] == 0);
    const float low[] = {0, 0, 0}, high[] = {4, 2, 6};
    int width, height;
    rcCalcGridSize(low, high, 0.5f, &width, &height);
    expect(eq(width, 8));
    expect(eq(height, 12));

    dtNavMeshParams params{};
    params.tileWidth = 4;
    params.tileHeight = 6;
    params.maxTiles = 1;
    params.maxPolys = 4;
    dtNavMesh mesh;
    expect(fatal(dtStatusSucceed(mesh.init(&params))));
    dtNavMeshQuery query;
    expect(dtStatusSucceed(query.init(&mesh, 32)));
}};
