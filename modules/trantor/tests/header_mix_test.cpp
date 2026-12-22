// The headers and the module in one translation unit: the same entities, so a buffer filled
// through one spelling is read through the other, and the logging macros are defined twice alike.
#include <trantor/utils/Logger.h>
#include <trantor/utils/MsgBuffer.h>

#include <mwrap/trantor/macros.hpp>

import std;
import mcpplibs.mwrap.trantor;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <trantor/...> and module name the same entities", tag{"header mix"}, [] {
    trantor::MsgBuffer buffer;
    buffer.append("abc", 3);
    expect(buffer.read(3) == "abc");
    LOG_INFO << "header mix";
}};
