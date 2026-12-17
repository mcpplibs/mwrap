#include <mwrap/recastnavigation/macros.hpp>
#include <recastnavigation/Recast.h>
#include <DetourStatus.h>

import mcpplibs.mwrap.recastnavigation;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace nav = mcpplibs::mwrap::recastnavigation;

UTest header_mix{"upstream headers and module constants agree", tag{"header mix"}, [] {
    rcAssert(RC_WALKABLE_AREA == nav::RC_WALKABLE_AREA);
    dtAssert(dtStatusSucceed(nav::DT_SUCCESS));
    expect(rcLikely(dtStatusSucceed(DT_SUCCESS)));
    expect(!rcUnlikely(dtStatusFailed(nav::DT_SUCCESS)));
    expect(eq(nav::RC_PI, RC_PI));
    expect(eq(nav::DT_FAILURE, DT_FAILURE));
}};
