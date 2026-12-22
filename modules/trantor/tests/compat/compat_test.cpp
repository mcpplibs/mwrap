#include <trantor/net/EventLoop.h>
#include <trantor/utils/Utilities.h>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest loop{"compat.trantor runs a timer on its event loop", tag{"compat"}, [] {
    trantor::EventLoop eventLoop;
    int fired = 0;
    eventLoop.runAfter(0.01, [&] {
        ++fired;
        eventLoop.quit();
    });
    eventLoop.loop();
    expect(fired == 1);
    expect(trantor::utils::tlsBackend() == "None");
}};
