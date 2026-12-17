module;
#include <RecastAlloc.h>
#include <recastnavigation/version.h>

export module mcpplibs.mwrap.recastnavigation.macros;

namespace mwrap_recastnavigation_capture {
inline constexpr auto size_max = RC_SIZE_MAX;
inline constexpr const char* version = RECASTNAV_VERSION;
inline constexpr int version_num[] = {RECASTNAV_VERSION_NUM};
}

#undef RC_SIZE_MAX
#undef RECASTNAV_VERSION
#undef RECASTNAV_VERSION_NUM

export namespace mcpplibs::mwrap::recastnavigation::macros {
inline constexpr auto RC_SIZE_MAX = mwrap_recastnavigation_capture::size_max;
inline constexpr const char* RECASTNAV_VERSION = mwrap_recastnavigation_capture::version;
inline constexpr auto& RECASTNAV_VERSION_NUM = mwrap_recastnavigation_capture::version_num;
}
