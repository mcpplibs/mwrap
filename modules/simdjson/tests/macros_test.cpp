#include <mwrap/simdjson/macros.hpp>

import std;
import mcpplibs.mwrap.simdjson;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

simdjson::error_code read_count(std::string_view input, std::int64_t &out) {
    auto padded = simdjson::padded_string{input};
    simdjson::dom::parser parser;
    simdjson::dom::element root;
    SIMDJSON_TRY(parser.parse(padded).get(root));
    SIMDJSON_TRY(root["count"].get_int64().get(out));
    return simdjson::SUCCESS;
}

}  // namespace

UTest simdjson_try_macro{"SIMDJSON_TRY works without including <simdjson.h>", tag{"macros"}, [] {
    std::int64_t value = 0;
    expect(eq(read_count(R"({"count":7})", value), simdjson::SUCCESS));
    expect(eq(value, std::int64_t{7}));
    expect(ne(read_count(R"({"other":7})", value), simdjson::SUCCESS));
}};
