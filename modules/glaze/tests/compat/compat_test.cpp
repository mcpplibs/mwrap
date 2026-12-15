// compat.glaze through its headers, as upstream's README spells them.
#include <glaze/glaze.hpp>
#include <glaze/beve.hpp>
#include <glaze/toml.hpp>

#include <string>
#include <vector>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace glaze_compat_test_types {

struct CompatSample {
    int id = 0;
    std::string name{};
    std::vector<int> values{};
};

}  // namespace glaze_compat_test_types

using glaze_compat_test_types::CompatSample;

UTest compat_json_and_beve{"compat.glaze headers serialize and deserialize JSON, BEVE and TOML", tag{"compat"}, [] {
    CompatSample src{1, "compat", {10, 20}};

    auto json = glz::write_json(src);
    expect(fatal(json.has_value()));
    CompatSample from_json{};
    expect(fatal(!glz::read_json(from_json, *json)));
    expect(eq(from_json.id, 1));
    expect(eq(from_json.name, std::string{"compat"}));
    expect(eq(from_json.values, std::vector<int>{10, 20}));

    std::string beve;
    expect(fatal(!glz::write_beve(src, beve)));
    CompatSample from_beve{};
    expect(fatal(!glz::read_beve(from_beve, beve)));
    expect(eq(from_beve.name, std::string{"compat"}));

    std::string toml;
    expect(fatal(!glz::write_toml(src, toml)));
    CompatSample from_toml{};
    expect(fatal(!glz::read_toml(from_toml, toml)));
    expect(eq(from_toml.id, 1));
}};
