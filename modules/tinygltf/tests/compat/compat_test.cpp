// compat.tinygltf through its header, as upstream's README spells it: the runtime is compiled into
// the package's library (no TINYGLTF3_IMPLEMENTATION here).
#include <tiny_gltf_v3.h>

#include <cstdint>
#include <cstring>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

constexpr const char kMinimalGltf[] = R"json({
  "asset": { "version": "2.0", "generator": "compat-test" },
  "scene": 0,
  "scenes": [{ "name": "Root", "nodes": [0] }],
  "nodes": [{ "name": "Origin" }]
})json";

}  // namespace

UTest parse_and_round_trip{"a glTF document parses and round-trips through GLB in memory", tag{"compat"}, [] {
    tg3_parse_options popts{};
    tg3_parse_options_init(&popts);
    tg3_error_stack errors{};
    tg3_error_stack_init(&errors);
    tg3_model model{};

    tg3_error_code err = tg3_parse(&model, &errors,
                                   reinterpret_cast<const uint8_t*>(kMinimalGltf),
                                   std::strlen(kMinimalGltf), "", 0, &popts);
    expect(fatal(eq(err, TG3_OK)));
    expect(eq(tg3_errors_has_error(&errors), 0));
    expect(eq(tg3_str_equals_cstr(model.asset.version, "2.0"), 1));
    expect(eq(model.scenes_count, 1u));
    expect(eq(model.nodes_count, 1u));
    expect(eq(tg3_validate(&model, TG3_STRICT, &errors), TG3_OK));

    tg3_write_options wopts{};
    tg3_write_options_init(&wopts);
    wopts.write_binary = 1;
    uint8_t* glb = nullptr;
    uint64_t glb_size = 0;
    expect(fatal(eq(tg3_write_to_memory(&model, &errors, &glb, &glb_size, &wopts), TG3_OK)));
    expect(fatal(ne(glb, nullptr)));
    expect(gt(glb_size, 12u));
    expect(eq(std::memcmp(glb, "glTF", 4), 0));

    tg3_model reloaded{};
    expect(fatal(eq(tg3_parse_auto(&reloaded, &errors, glb, glb_size, "", 0, &popts), TG3_OK)));
    expect(eq(reloaded.nodes_count, 1u));
    expect(eq(tg3_str_equals_cstr(reloaded.nodes[0].name, "Origin"), 1));

    tg3_write_free(glb, &wopts);
    tg3_model_free(&reloaded);
    tg3_model_free(&model);
    tg3_error_stack_free(&errors);
}};

UTest utility_functions{"component size, component count and version helpers work", tag{"compat"}, [] {
    expect(eq(tg3_component_size(TG3_COMPONENT_TYPE_FLOAT), 4));
    expect(eq(tg3_num_components(TG3_TYPE_VEC3), 3));
    expect(eq(tg3_gltf_version_supported("2.0", 3), 1));
    expect(eq(tg3_is_data_uri("data:application/octet-stream;base64,AAAA", 40), 1));
}};
