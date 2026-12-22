#include <simdjson.h>

import std;
import mcpplibs.mwrap.simdjson;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <simdjson.h> and module name the same simdjson entities", tag{"header mix"}, [] {
    simdjson::dom::parser parser;
    simdjson::dom::element root;
    expect(fatal(eq(parser.parse(std::string_view{R"({"ok":true})"}).get(root), simdjson::SUCCESS)));
    bool ok = false;
    expect(fatal(eq(root["ok"].get_bool().get(ok), simdjson::SUCCESS)));
    expect(ok);
}};
