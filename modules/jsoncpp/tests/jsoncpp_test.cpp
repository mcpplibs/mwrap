import std;
import mcpplibs.mwrap.jsoncpp;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::jsoncpp::macros;

static_assert(JSONCPP_VERSION_MAJOR == 1);
static_assert(JSONCPP_VERSION_MINOR == 9);
static_assert(JSONCPP_VERSION_PATCH == 8);
static_assert(JSON_USE_EXCEPTION == 1);

UTest parse_and_write_round_trip{"parse, query, write and re-parse round trip", tag{"api"}, [] {
    constexpr std::string_view input = R"({"name":"jsoncpp","items":[1,2,3],"ok":true,"pi":3.14})";
    Json::CharReaderBuilder reader_builder;
    std::unique_ptr<Json::CharReader> reader{reader_builder.newCharReader()};
    Json::Value root;
    std::string errs;
    expect(fatal(reader->parse(input.data(), input.data() + input.size(), &root, &errs))) << errs;
    expect(fatal(root.isObject()));
    expect(eq(root["name"].asString(), std::string{"jsoncpp"}));
    expect(root["ok"].asBool());
    expect(fatal(root["items"].isArray()));
    expect(eq(root["items"].size(), Json::ArrayIndex{3}));
    expect(eq(root["items"][1].asInt(), 2));
    expect(near(root["pi"].asDouble(), 3.14, 1e-9));

    root["extra"] = "module";
    Json::StreamWriterBuilder writer_builder;
    writer_builder["indentation"] = "";
    std::string out = Json::writeString(writer_builder, root);

    Json::Value reparsed;
    std::istringstream iss{out};
    expect(fatal(Json::parseFromStream(reader_builder, iss, &reparsed, &errs))) << errs;
    expect(eq(reparsed, root));
}};

UTest path_and_errors{"Json::Path lookup and parse error reporting", tag{"api"}, [] {
    Json::Value root;
    root["user"]["role"] = "maintainer";
    root["scores"].append(10);
    root["scores"].append(20);

    Json::Path p{".user.role"};
    expect(eq(p.resolve(root).asString(), std::string{"maintainer"}));
    expect(eq(root["scores"].type(), Json::arrayValue));

    Json::CharReaderBuilder rb;
    Json::Value bad;
    std::string errs;
    std::istringstream in{R"({"unterminated": [1, 2)"};
    expect(!Json::parseFromStream(rb, in, &bad, &errs));
    expect(!errs.empty());
}};
