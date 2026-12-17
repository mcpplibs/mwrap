module;
#include <DetourCrowd.h>
#include <DetourLocalBoundary.h>
#include <DetourObstacleAvoidance.h>
#include <DetourPathCorridor.h>
#include <DetourPathQueue.h>
#include <DetourProximityGrid.h>

export module mcpplibs.mwrap.recastnavigation.crowd;

export import mcpplibs.mwrap.recastnavigation.core;

// types
export using ::CrowdAgentState;
export using ::MoveRequestState;
export using ::UpdateFlags;
export using ::dtCrowd;
export using ::dtCrowdAgent;
export using ::dtCrowdAgentAnimation;
export using ::dtCrowdAgentDebugInfo;
export using ::dtCrowdAgentParams;
export using ::dtCrowdNeighbour;
export using ::dtLocalBoundary;
export using ::dtObstacleAvoidanceDebugData;
export using ::dtObstacleAvoidanceParams;
export using ::dtObstacleAvoidanceQuery;
export using ::dtObstacleCircle;
export using ::dtObstacleSegment;
export using ::dtPathCorridor;
export using ::dtPathQueue;
export using ::dtPathQueueRef;
export using ::dtProximityGrid;

// enumerators of unscoped enumerations
export using ::DT_CROWDAGENT_STATE_INVALID;
export using ::DT_CROWDAGENT_STATE_OFFMESH;
export using ::DT_CROWDAGENT_STATE_WALKING;
export using ::DT_CROWDAGENT_TARGET_FAILED;
export using ::DT_CROWDAGENT_TARGET_NONE;
export using ::DT_CROWDAGENT_TARGET_REQUESTING;
export using ::DT_CROWDAGENT_TARGET_VALID;
export using ::DT_CROWDAGENT_TARGET_VELOCITY;
export using ::DT_CROWDAGENT_TARGET_WAITING_FOR_PATH;
export using ::DT_CROWDAGENT_TARGET_WAITING_FOR_QUEUE;
export using ::DT_CROWD_ANTICIPATE_TURNS;
export using ::DT_CROWD_OBSTACLE_AVOIDANCE;
export using ::DT_CROWD_OPTIMIZE_TOPO;
export using ::DT_CROWD_OPTIMIZE_VIS;
export using ::DT_CROWD_SEPARATION;

// functions and operators
export using ::dtAllocCrowd;
export using ::dtAllocObstacleAvoidanceDebugData;
export using ::dtAllocObstacleAvoidanceQuery;
export using ::dtAllocProximityGrid;
export using ::dtFreeCrowd;
export using ::dtFreeObstacleAvoidanceDebugData;
export using ::dtFreeObstacleAvoidanceQuery;
export using ::dtFreeProximityGrid;
export using ::dtMergeCorridorEndMoved;
export using ::dtMergeCorridorStartMoved;
export using ::dtMergeCorridorStartShortcut;

// Each translation unit has its own static constants in the upstream headers.
export namespace mcpplibs::mwrap::recastnavigation {
inline constexpr int DT_CROWDAGENT_MAX_CORNERS = ::DT_CROWDAGENT_MAX_CORNERS;
inline constexpr int DT_CROWDAGENT_MAX_NEIGHBOURS = ::DT_CROWDAGENT_MAX_NEIGHBOURS;
inline constexpr int DT_CROWD_MAX_OBSTAVOIDANCE_PARAMS = ::DT_CROWD_MAX_OBSTAVOIDANCE_PARAMS;
inline constexpr int DT_CROWD_MAX_QUERY_FILTER_TYPE = ::DT_CROWD_MAX_QUERY_FILTER_TYPE;
inline constexpr int DT_MAX_PATTERN_DIVS = ::DT_MAX_PATTERN_DIVS;
inline constexpr int DT_MAX_PATTERN_RINGS = ::DT_MAX_PATTERN_RINGS;
inline constexpr unsigned int DT_PATHQ_INVALID = ::DT_PATHQ_INVALID;
}  // namespace mcpplibs::mwrap::recastnavigation
