import mcpplibs.mwrap.recastnavigation;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace nav = mcpplibs::mwrap::recastnavigation;

UTest proximity{"a crowd query only returns nearby agents", tag{"crowd"}, [] {
    dtProximityGrid grid;
    expect(fatal(grid.init(16, 1)));
    grid.clear();
    grid.addItem(7, 0, 0, 1, 1);
    grid.addItem(9, 3, 3, 4, 4);
    unsigned short ids[2]{};
    expect(eq(grid.queryItems(0, 0, 1, 1, ids, 2), 1));
    expect(eq(ids[0], 7));
}};

UTest obstacle{"a box blocks just one tile cell", tag{"tilecache"}, [] {
    dtTileCacheLayerHeader header{};
    header.width = 2;
    header.height = 1;
    unsigned char heights[] = {0, 0};
    unsigned char areas[] = {nav::DT_TILECACHE_WALKABLE_AREA, nav::DT_TILECACHE_WALKABLE_AREA};
    dtTileCacheLayer layer{};
    layer.header = &header;
    layer.heights = heights;
    layer.areas = areas;
    const float low[] = {0, 0, 0}, high[] = {0.9f, 1, 0.9f};
    expect(dtStatusSucceed(dtMarkBoxArea(layer, low, 1, 1, low, high, nav::DT_TILECACHE_NULL_AREA)));
    expect(eq(areas[0], nav::DT_TILECACHE_NULL_AREA));
    expect(eq(areas[1], nav::DT_TILECACHE_WALKABLE_AREA));
}};

UTest draw_color{"debug colors preserve the requested alpha", tag{"debug-utils"}, [] {
    expect(eq(duIntToCol(0, 127), duRGBA(63, 63, 63, 127)));
}};
