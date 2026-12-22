import std;
import mcpplibs.mwrap.simdjson;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::simdjson::macros;

static_assert(SIMDJSON_ROUNDUP_N(std::size_t{17}, std::size_t{8}) == std::size_t{24});
static_assert(mcpplibs::mwrap::simdjson::SIMDJSON_PADDING == 64);
static_assert(mcpplibs::mwrap::simdjson::DEFAULT_MAX_DEPTH == 1024);

UTest ondemand_parse{"ondemand parser reads fields", tag{"api"}, [] {
    auto json = simdjson::padded_string{std::string_view{R"({"name":"simdjson","nums":[1,2,3],"ok":true})"}};
    simdjson::ondemand::parser parser;
    simdjson::ondemand::document doc;
    expect(fatal(eq(parser.iterate(json).get(doc), simdjson::SUCCESS)));

    std::string_view name;
    expect(fatal(eq(doc["name"].get_string().get(name), simdjson::SUCCESS)));
    expect(eq(name, std::string_view{"simdjson"}));

    bool ok = false;
    expect(fatal(eq(doc["ok"].get_bool().get(ok), simdjson::SUCCESS)));
    expect(ok);

    simdjson::ondemand::array arr;
    expect(fatal(eq(doc["nums"].get_array().get(arr), simdjson::SUCCESS)));
    std::int64_t sum = 0;
    for (auto elem : arr) {
        std::int64_t v = 0;
        expect(fatal(eq(elem.get_int64().get(v), simdjson::SUCCESS)));
        sum += v;
    }
    expect(eq(sum, std::int64_t{6}));
}};

// The On-Demand number parser is in the header, so an importer compiles it: GCC 16 once left its
// floating-point slow path undefined at link time (patches/0004).
UTest ondemand_floating_point{"ondemand reads floating-point numbers", tag{"api"}, [] {
    auto json = simdjson::padded_string{std::string_view{R"({"d":1.5e3,"s":"2.5"})"}};
    simdjson::ondemand::parser parser;
    simdjson::ondemand::document doc;
    expect(fatal(eq(parser.iterate(json).get(doc), simdjson::SUCCESS)));

    double d = 0;
    expect(fatal(eq(doc["d"].get_double().get(d), simdjson::SUCCESS)));
    expect(eq(d, 1500.0));
    float f = 0;
    expect(fatal(eq(doc["d"].get_float().get(f), simdjson::SUCCESS)));
    expect(eq(f, 1500.0f));
    expect(fatal(eq(doc["s"].get_double_in_string().get(d), simdjson::SUCCESS)));
    expect(eq(d, 2.5));
    expect(fatal(eq(doc["s"].get_float_in_string().get(f), simdjson::SUCCESS)));
    expect(eq(f, 2.5f));
}};

UTest dom_parse_minify_and_errors{"DOM parse, minify, UTF-8 validation and error handling", tag{"api"}, [] {
    constexpr std::string_view raw = R"(  { "a" : 42 , "b" : "hello" }  )";
    simdjson::dom::parser parser;
    simdjson::dom::element root;
    expect(fatal(eq(parser.parse(raw).get(root), simdjson::SUCCESS)));

    std::int64_t a = 0;
    expect(fatal(eq(root["a"].get_int64().get(a), simdjson::SUCCESS)));
    expect(eq(a, std::int64_t{42}));

    std::string minified = simdjson::minify(root);
    expect(eq(minified, std::string{R"({"a":42,"b":"hello"})"}));

    expect(simdjson::validate_utf8(std::string_view{"valid utf-8"}));

    simdjson::dom::element bad;
    expect(ne(parser.parse(std::string_view{R"bad({"bad": )bad"}).get(bad), simdjson::SUCCESS));
}};

UTest builder_roundtrip{"builder::string_builder serializes JSON", tag{"api"}, [] {
    simdjson::builder::string_builder sb;
    sb.start_object();
    sb.append_key_value("ok", true);
    sb.append_comma();
    sb.append_key_value("n", std::int64_t{7});
    sb.end_object();
    std::string_view out;
    expect(fatal(eq(sb.view().get(out), simdjson::SUCCESS)));
    expect(eq(out, std::string_view{R"({"ok":true,"n":7})"}));
}};
