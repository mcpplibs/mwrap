module;
#include <Recast.h>
#include <DebugDraw.h>
#include <DetourDebugDraw.h>
#include <RecastDebugDraw.h>
#include <RecastDump.h>

export module mcpplibs.mwrap.recastnavigation.debug_utils;

export import mcpplibs.mwrap.recastnavigation.tilecache;

// types
export using ::DrawNavMeshFlags;
export using ::duDebugDraw;
export using ::duDebugDrawPrimitives;
export using ::duDisplayList;
export using ::duFileIO;

// enumerators of unscoped enumerations
export using ::DU_DRAWNAVMESH_CLOSEDLIST;
export using ::DU_DRAWNAVMESH_COLOR_TILES;
export using ::DU_DRAWNAVMESH_OFFMESHCONS;
export using ::DU_DRAW_LINES;
export using ::DU_DRAW_POINTS;
export using ::DU_DRAW_QUADS;
export using ::DU_DRAW_TRIS;

// functions and operators
export using ::duAppendArc;
export using ::duAppendArrow;
export using ::duAppendBox;
export using ::duAppendBoxPoints;
export using ::duAppendBoxWire;
export using ::duAppendCircle;
export using ::duAppendCross;
export using ::duAppendCylinder;
export using ::duAppendCylinderWire;
export using ::duCalcBoxColors;
export using ::duDarkenCol;
export using ::duDebugDrawArc;
export using ::duDebugDrawArrow;
export using ::duDebugDrawBox;
export using ::duDebugDrawBoxWire;
export using ::duDebugDrawCircle;
export using ::duDebugDrawCompactHeightfieldDistance;
export using ::duDebugDrawCompactHeightfieldRegions;
export using ::duDebugDrawCompactHeightfieldSolid;
export using ::duDebugDrawContours;
export using ::duDebugDrawCross;
export using ::duDebugDrawCylinder;
export using ::duDebugDrawCylinderWire;
export using ::duDebugDrawGridXZ;
export using ::duDebugDrawHeightfieldLayer;
export using ::duDebugDrawHeightfieldLayers;
export using ::duDebugDrawHeightfieldSolid;
export using ::duDebugDrawHeightfieldWalkable;
export using ::duDebugDrawNavMesh;
export using ::duDebugDrawNavMeshBVTree;
export using ::duDebugDrawNavMeshNodes;
export using ::duDebugDrawNavMeshPoly;
export using ::duDebugDrawNavMeshPolysWithFlags;
export using ::duDebugDrawNavMeshPortals;
export using ::duDebugDrawNavMeshWithClosedList;
export using ::duDebugDrawPolyMesh;
export using ::duDebugDrawPolyMeshDetail;
export using ::duDebugDrawRawContours;
export using ::duDebugDrawRegionConnections;
export using ::duDebugDrawTileCacheContours;
export using ::duDebugDrawTileCacheLayerAreas;
export using ::duDebugDrawTileCacheLayerRegions;
export using ::duDebugDrawTileCachePolyMesh;
export using ::duDebugDrawTriMesh;
export using ::duDebugDrawTriMeshSlope;
export using ::duDumpCompactHeightfield;
export using ::duDumpContourSet;
export using ::duDumpPolyMeshDetailToObj;
export using ::duDumpPolyMeshToObj;
export using ::duIntToCol;
export using ::duLerpCol;
export using ::duLogBuildTimes;
export using ::duMultCol;
export using ::duRGBA;
export using ::duRGBAf;
export using ::duReadCompactHeightfield;
export using ::duReadContourSet;
export using ::duTransCol;

// Each translation unit has its own static constants in the upstream headers.
export namespace mcpplibs::mwrap::recastnavigation {
inline constexpr float DU_PI = 3.14159265f;
}  // namespace mcpplibs::mwrap::recastnavigation
