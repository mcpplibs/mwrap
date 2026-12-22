#include <json/json.h>

import std;
import mcpplibs.mwrap.jsoncpp;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <json/json.h> and module name the same Json entities", tag{"header mix"}, [] {
    Json::Value v;
    v["k"] = 7;
    expect(eq(v["k"].asInt(), 7));
    expect(eq(Json::version(), std::string{JSONCPP_VERSION_STRING}));
}};
