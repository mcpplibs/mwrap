module;
#include <DetourTileCache.h>
#include <DetourTileCacheBuilder.h>

export module mcpplibs.mwrap.recastnavigation.tilecache;

export import mcpplibs.mwrap.recastnavigation.core;

// types
export using ::ObstacleState;
export using ::ObstacleType;
export using ::dtCompressedTile;
export using ::dtCompressedTileFlags;
export using ::dtCompressedTileRef;
export using ::dtObstacleBox;
export using ::dtObstacleCylinder;
export using ::dtObstacleOrientedBox;
export using ::dtObstacleRef;
export using ::dtTileCache;
export using ::dtTileCacheAlloc;
export using ::dtTileCacheCompressor;
export using ::dtTileCacheContour;
export using ::dtTileCacheContourSet;
export using ::dtTileCacheLayer;
export using ::dtTileCacheLayerHeader;
export using ::dtTileCacheMeshProcess;
export using ::dtTileCacheObstacle;
export using ::dtTileCacheParams;
export using ::dtTileCachePolyMesh;

// enumerators of unscoped enumerations
export using ::DT_COMPRESSEDTILE_FREE_DATA;
export using ::DT_OBSTACLE_BOX;
export using ::DT_OBSTACLE_CYLINDER;
export using ::DT_OBSTACLE_EMPTY;
export using ::DT_OBSTACLE_ORIENTED_BOX;
export using ::DT_OBSTACLE_PROCESSED;
export using ::DT_OBSTACLE_PROCESSING;
export using ::DT_OBSTACLE_REMOVING;

// functions and operators
export using ::dtAllocTileCache;
export using ::dtAllocTileCacheContourSet;
export using ::dtAllocTileCachePolyMesh;
export using ::dtBuildTileCacheContours;
export using ::dtBuildTileCacheLayer;
export using ::dtBuildTileCachePolyMesh;
export using ::dtBuildTileCacheRegions;
export using ::dtDecompressTileCacheLayer;
export using ::dtFreeTileCache;
export using ::dtFreeTileCacheContourSet;
export using ::dtFreeTileCacheLayer;
export using ::dtFreeTileCachePolyMesh;
export using ::dtMarkBoxArea;
export using ::dtMarkCylinderArea;
export using ::dtTileCacheHeaderSwapEndian;

// Each translation unit has its own static constants in the upstream headers.
export namespace mcpplibs::mwrap::recastnavigation {
inline constexpr int DT_MAX_TOUCHED_TILES = ::DT_MAX_TOUCHED_TILES;
inline constexpr int DT_TILECACHE_MAGIC = ::DT_TILECACHE_MAGIC;
inline constexpr unsigned char DT_TILECACHE_NULL_AREA = ::DT_TILECACHE_NULL_AREA;
inline constexpr unsigned short DT_TILECACHE_NULL_IDX = ::DT_TILECACHE_NULL_IDX;
inline constexpr int DT_TILECACHE_VERSION = ::DT_TILECACHE_VERSION;
inline constexpr unsigned char DT_TILECACHE_WALKABLE_AREA = ::DT_TILECACHE_WALKABLE_AREA;
}  // namespace mcpplibs::mwrap::recastnavigation
