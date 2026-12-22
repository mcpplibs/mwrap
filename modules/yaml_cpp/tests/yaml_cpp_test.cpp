import std;
import mcpplibs.mwrap.yaml_cpp;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest load_scalars_and_containers{"Load parses scalars, sequences, maps and null", tag{"api"}, [] {
    YAML::Node doc = YAML::Load(R"(
str: hello
i64: -42
u64: 18446744073709551615
dbl: 3.25
flt: 1.5
flag: true
empty: ~
seq: [10, 20, 30]
map:
  a: 1
  b: 2
)");
    expect(doc.IsMap());
    expect(eq(doc["str"].as<std::string>(), std::string{"hello"}));
    expect(eq(doc["i64"].as<long long>(), -42LL));
    expect(eq(doc["u64"].as<unsigned long long>(), 18446744073709551615ULL));
    expect(eq(doc["dbl"].as<double>(), 3.25));
    expect(eq(doc["flt"].as<float>(), 1.5f));
    expect(doc["flag"].as<bool>());
    expect(doc["empty"].IsNull());
    expect(YAML::IsNullString("~", 1));

    const auto seq = doc["seq"].as<std::vector<int>>();
    expect(fatal(eq(seq.size(), std::size_t{3})));
    expect(eq(seq[0], 10));
    expect(eq(seq[2], 30));

    const auto m = doc["map"].as<std::map<std::string, int>>();
    expect(eq(m.at("a"), 1));
    expect(eq(m.at("b"), 2));

    // Iteration, Clone, mutation and equality
    YAML::Node cloned = YAML::Clone(doc["seq"]);
    expect(eq(cloned.size(), std::size_t{3}));
    cloned.push_back(40);
    expect(eq(cloned.size(), std::size_t{4}));
    int sum = 0;
    for (YAML::const_iterator it = cloned.begin(); it != cloned.end(); ++it) {
        sum += it->as<int>();
    }
    expect(eq(sum, 100));
    YAML::Node map_copy = YAML::Clone(doc["map"]);
    map_copy.remove("a");
    expect(!map_copy["a"].IsDefined());
    expect(eq(YAML::NodeType::Map, doc["map"].Type()));
}};

UTest load_all_and_files{"LoadAll, LoadFile and LoadAllFromFile handle multi-doc YAML", tag{"api"}, [] {
    const std::string multi = "---\nid: 1\n---\nid: 2\n";
    auto docs = YAML::LoadAll(multi);
    expect(fatal(eq(docs.size(), std::size_t{2})));
    expect(eq(docs[0]["id"].as<int>(), 1));
    expect(eq(docs[1]["id"].as<int>(), 2));

    const auto path = std::filesystem::temp_directory_path() / "mwrap_yaml_cpp_test.yaml";
    {
        std::ofstream out(path);
        out << multi;
    }
    auto fdocs = YAML::LoadAllFromFile(path.string());
    const auto single_path = std::filesystem::temp_directory_path() / "mwrap_yaml_cpp_single.yaml";
    {
        std::ofstream out(single_path);
        out << "ok: true\n";
    }
    YAML::Node single = YAML::LoadFile(single_path.string());
    std::error_code ec;
    std::filesystem::remove(path, ec);
    std::filesystem::remove(single_path, ec);

    expect(fatal(eq(fdocs.size(), std::size_t{2})));
    expect(eq(fdocs[1]["id"].as<int>(), 2));
    expect(single["ok"].as<bool>());
}};

UTest emitter_dump_fptostring_and_base64{"Emitter, Dump, FpToString and Base64 round-trip", tag{"api"}, [] {
    YAML::Emitter out;
    out << YAML::BeginMap
        << YAML::Key << "name" << YAML::Value << "mwrap"
        << YAML::Key << "nums" << YAML::Value << YAML::Flow << std::vector<int>{1, 2, 3}
        << YAML::Key << "nil" << YAML::Value << YAML::Null
        << YAML::EndMap;
    expect(out.good());
    YAML::Node reparsed = YAML::Load(out.c_str());
    expect(eq(reparsed["name"].as<std::string>(), std::string{"mwrap"}));
    expect(eq(reparsed["nums"][1].as<int>(), 2));
    expect(reparsed["nil"].IsNull());

    const std::string dumped = YAML::Dump(reparsed);
    expect(ne(dumped.find("mwrap"), std::string::npos));

    expect(eq(YAML::FpToString(1.5f), std::string{"1.5"}));
    expect(eq(YAML::FpToString(2.25), std::string{"2.25"}));
    expect(eq(YAML::FpToString(3.5L), std::string{"3.5"}));

    const unsigned char raw[] = {'m', 'w', 'r', 'a', 'p'};
    const std::string b64 = YAML::EncodeBase64(raw, sizeof(raw));
    const auto decoded = YAML::DecodeBase64(b64);
    expect(eq(decoded.size(), sizeof(raw)));
    expect(eq(std::string(reinterpret_cast<const char*>(decoded.data()), decoded.size()), std::string{"mwrap"}));
}};

UTest parser_events_and_exceptions{"Parser + EmitFromEvents, ErrorMsg, NullAnchor and exceptions", tag{"api"}, [] {
    std::istringstream in("k: v\n");
    YAML::Parser parser(in);
    YAML::Emitter emitter;
    YAML::EmitFromEvents handler(emitter);
    expect(parser.HandleNextDocument(handler));
    expect(emitter.good());
    expect(eq(YAML::Load(emitter.c_str())["k"].as<std::string>(), std::string{"v"}));

    expect(eq(YAML::NullAnchor, YAML::anchor_t{0}));
    expect(ne(std::string_view{YAML::ErrorMsg::BAD_CONVERSION}.size(), std::size_t{0}));

    bool bad_conv = false;
    try {
        (void)YAML::Load("not_an_int").as<int>();
    } catch (const YAML::BadConversion&) {
        bad_conv = true;
    }
    expect(bad_conv);

    bool parse_err = false;
    try {
        (void)YAML::Load("a: [1, 2");
    } catch (const YAML::ParserException&) {
        parse_err = true;
    }
    expect(parse_err);

    bool bad_file = false;
    try {
        (void)YAML::LoadFile("/nonexistent/mwrap_yaml_cpp_missing.yaml");
    } catch (const YAML::BadFile&) {
        bad_file = true;
    }
    expect(bad_file);

    bool bad_sub = false;
    try {
        YAML::Node scalar("text");
        (void)scalar["k"];
    } catch (const YAML::BadSubscript&) {
        bad_sub = true;
    }
    expect(bad_sub);
}};
