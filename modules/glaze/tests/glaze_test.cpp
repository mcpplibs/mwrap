// Glaze through mcpplibs.mwrap.glaze: C++23 aggregate reflection, glz::meta, JSON, BEVE, CBOR,
// MessagePack, BSON, CSV, TOML, YAML, glz::generic, exceptions, and version checks.
import std;
import mcpplibs.mwrap.glaze;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace glaze_test_types {

struct Point {
    double x = 0.0;
    double y = 0.0;
    std::string label{};
    std::vector<int> tags{};
    std::optional<int> weight{};
};

struct CustomRecord {
    int id = 0;
    std::string name{};
    bool active = false;
};

struct CsvTable {
    std::vector<int> id{};
    std::vector<std::string> name{};
    std::vector<double> score{};
};

}  // namespace glaze_test_types

using glaze_test_types::Point;
using glaze_test_types::CustomRecord;
using glaze_test_types::CsvTable;

template <>
struct glz::meta<CustomRecord> {
    using T = CustomRecord;
    static constexpr auto value = glz::object(
        "record_id", &T::id,
        "display_name", &T::name,
        "enabled", &T::active
    );
};

static_assert(glz::version.major == 9);
static_assert(glz::version.minor == 1);
static_assert(glz::version.patch == 0);

UTest json_reflect_round_trip{"JSON aggregate reflection round trip", tag{"api"}, [] {
    Point src{1.5, -2.25, "origin", {10, 20, 30}, 7};
    auto written = glz::write_json(src);
    expect(fatal(written.has_value())) << "write_json failed";

    Point dst{};
    auto ec = glz::read_json(dst, *written);
    expect(fatal(!ec)) << glz::format_error(ec, *written);

    expect(near(dst.x, 1.5, 1e-12));
    expect(near(dst.y, -2.25, 1e-12));
    expect(eq(dst.label, std::string{"origin"}));
    expect(eq(dst.tags, std::vector<int>{10, 20, 30}));
    expect(fatal(dst.weight.has_value()));
    expect(eq(*dst.weight, 7));
}};

UTest json_meta_and_error{"glz::meta custom keys and error formatting", tag{"api"}, [] {
    CustomRecord src{42, "glaze", true};
    auto written = glz::write_json(src);
    expect(fatal(written.has_value()));
    expect(contains(*written, std::string{"\"record_id\":42"}));
    expect(contains(*written, std::string{"\"display_name\":\"glaze\""}));
    expect(contains(*written, std::string{"\"enabled\":true"}));

    CustomRecord dst{};
    expect(fatal(!glz::read_json(dst, *written)));
    expect(eq(dst.id, 42));
    expect(eq(dst.name, std::string{"glaze"}));
    expect(dst.active);

    const std::string bad_json = R"({"record_id":"not-an-int"})";
    auto ec = glz::read_json(dst, bad_json);
    expect(bool(ec));
    expect(!glz::format_error(ec, bad_json).empty());
}};

UTest beve_round_trip{"BEVE binary round trip and conversion to JSON", tag{"api"}, [] {
    Point src{3.0, 4.0, "beve", {1, 2}, std::nullopt};
    std::string buf;
    expect(fatal(!glz::write_beve(src, buf)));

    Point dst{};
    expect(fatal(!glz::read_beve(dst, buf)));
    expect(near(dst.x, 3.0, 1e-12));
    expect(near(dst.y, 4.0, 1e-12));
    expect(eq(dst.label, std::string{"beve"}));
    expect(eq(dst.tags, std::vector<int>{1, 2}));
    expect(!dst.weight.has_value());

    std::string json_out;
    expect(fatal(!glz::beve_to_json(buf, json_out)));
    expect(contains(json_out, std::string{"\"label\":\"beve\""}));
}};

UTest binary_formats_round_trip{"CBOR, MessagePack and BSON round trips", tag{"api"}, [] {
    Point src{9.5, 1.25, "bin", {4, 5, 6}, 99};

    std::string cbor_buf;
    expect(fatal(!glz::write_cbor(src, cbor_buf)));
    Point from_cbor{};
    expect(fatal(!glz::read_cbor(from_cbor, cbor_buf)));
    expect(eq(from_cbor.label, std::string{"bin"}));
    expect(eq(from_cbor.tags, std::vector<int>{4, 5, 6}));

    std::string msgpack_buf;
    expect(fatal(!glz::write_msgpack(src, msgpack_buf)));
    Point from_msgpack{};
    expect(fatal(!glz::read_msgpack(from_msgpack, msgpack_buf)));
    expect(eq(from_msgpack.label, std::string{"bin"}));
    expect(eq(*from_msgpack.weight, 99));

    std::string bson_buf;
    expect(fatal(!glz::write_bson(src, bson_buf)));
    Point from_bson{};
    expect(fatal(!glz::read_bson(from_bson, bson_buf)));
    expect(near(from_bson.x, 9.5, 1e-12));
    expect(eq(from_bson.label, std::string{"bin"}));
}};

UTest text_formats_round_trip{"CSV, TOML and YAML round trips", tag{"api"}, [] {
    CsvTable table{{1, 2}, {"alpha", "beta"}, {1.5, 2.5}};
    std::string csv_buf;
    expect(fatal(!glz::write_csv(table, csv_buf)));
    CsvTable table_out{};
    expect(fatal(!glz::read_csv(table_out, csv_buf)));
    expect(fatal(eq(table_out.name.size(), std::size_t{2})));
    expect(eq(table_out.name[1], std::string{"beta"}));
    expect(eq(table_out.id, std::vector<int>{1, 2}));

    CustomRecord cfg{7, "toml-app", true};
    std::string toml_buf;
    expect(fatal(!glz::write_toml(cfg, toml_buf)));
    CustomRecord from_toml{};
    expect(fatal(!glz::read_toml(from_toml, toml_buf)));
    expect(eq(from_toml.id, 7));
    expect(eq(from_toml.name, std::string{"toml-app"}));
    expect(from_toml.active);

    std::string yaml_buf;
    expect(fatal(!glz::write_yaml(cfg, yaml_buf)));
    CustomRecord from_yaml{};
    expect(fatal(!glz::read_yaml(from_yaml, yaml_buf)));
    expect(eq(from_yaml.id, 7));
    expect(eq(from_yaml.name, std::string{"toml-app"}));
    expect(from_yaml.active);
}};

UTest generic_and_exceptions{"glz::generic and glz::ex exception wrappers", tag{"api"}, [] {
    glz::generic doc{};
    expect(fatal(!glz::read_json(doc, R"({"name":"glaze","count":3,"items":[1,2,3]})")));
    expect(eq(doc["name"].get<std::string>(), std::string{"glaze"}));
    expect(near(doc["count"].get<double>(), 3.0, 1e-12));
    expect(eq(doc["items"][1].as<int>(), 2));

    CustomRecord rec{};
    expect(throws<std::runtime_error>([&] {
        glz::ex::read_json(rec, std::string_view{"{invalid"});
    }));
}};
