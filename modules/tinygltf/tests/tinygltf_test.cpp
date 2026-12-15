// TinyGLTF v3 through import mcpplibs.mwrap.tinygltf: macro constants, JSON glTF parsing with
// inline base64 triangle geometry, strict validation, GLB round trip, streaming writer, and the
// C++ convenience wrappers in namespace tinygltf3.
import std;
import mcpplibs.mwrap.tinygltf;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace m = mcpplibs::mwrap::tinygltf::macros;

static_assert(m::TG3_MODE_TRIANGLES == 4);
static_assert(m::TG3_COMPONENT_TYPE_FLOAT == 5126);
static_assert(m::TG3_TYPE_VEC3 == 3);
static_assert(m::TG3_TARGET_ARRAY_BUFFER == 34962);
static_assert(m::TG3_INDEX_NONE == -1);
static_assert(m::TG3_REQUIRE_ALL == 0x7f);
static_assert(m::TINYGLTF3_MAX_NESTING_DEPTH == 512);
static_assert(std::string_view(m::TG3_EXT_MESH_QUANTIZATION) == "KHR_mesh_quantization");
static_assert(std::string_view(m::TG3_EXT_TEXTURE_WEBP) == "EXT_texture_webp");

namespace {

// A valid glTF 2.0 triangle: 3 VEC3 float vertices (36 zero bytes encoded as base64 data URI).
constexpr std::string_view kTriangleGltf = R"json({
  "asset": { "version": "2.0", "generator": "mwrap-tinygltf-test" },
  "scene": 0,
  "scenes": [{ "name": "Main", "nodes": [0] }],
  "nodes": [{ "name": "TriangleNode", "mesh": 0 }],
  "meshes": [{
    "name": "Triangle",
    "primitives": [{
      "mode": 4,
      "attributes": { "POSITION": 0 }
    }]
  }],
  "buffers": [{
    "byteLength": 36,
    "uri": "data:application/octet-stream;base64,AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
  }],
  "bufferViews": [{
    "buffer": 0,
    "byteOffset": 0,
    "byteLength": 36,
    "target": 34962
  }],
  "accessors": [{
    "bufferView": 0,
    "componentType": 5126,
    "count": 3,
    "type": "VEC3",
    "min": [0.0, 0.0, 0.0],
    "max": [0.0, 0.0, 0.0]
  }]
})json";

}  // namespace

UTest parse_and_validate_triangle{"parses a glTF 2.0 triangle and passes strict validation", [] {
    tg3_parse_options opts{};
    tg3_parse_options_init(&opts);
    opts.strictness = TG3_STRICT;

    tg3_error_stack errors{};
    tg3_error_stack_init(&errors);
    tg3_model model{};

    tg3_error_code err = tg3_parse(&model, &errors,
                                   reinterpret_cast<const std::uint8_t*>(kTriangleGltf.data()),
                                   kTriangleGltf.size(), "", 0, &opts);
    expect(fatal(eq(err, TG3_OK)));
    expect(eq(tg3_errors_has_error(&errors), 0));
    expect(eq(tg3_str_equals_cstr(model.asset.version, "2.0"), 1));
    expect(eq(model.scenes_count, 1u));
    expect(eq(model.nodes_count, 1u));
    expect(fatal(eq(model.meshes_count, 1u)));
    expect(fatal(eq(model.meshes[0].primitives_count, 1u)));
    expect(eq(model.meshes[0].primitives[0].mode, m::TG3_MODE_TRIANGLES));
    expect(fatal(eq(model.accessors_count, 1u)));
    expect(eq(model.accessors[0].component_type, m::TG3_COMPONENT_TYPE_FLOAT));
    expect(eq(model.accessors[0].type, m::TG3_TYPE_VEC3));
    expect(eq(model.accessors[0].count, 3u));
    expect(eq(tg3_accessor_byte_stride(&model.accessors[0], &model.buffer_views[0]), 12));
    expect(eq(tg3_validate(&model, TG3_STRICT, &errors), TG3_OK));

    tg3_model_free(&model);
    tg3_error_stack_free(&errors);
}};

UTest glb_round_trip{"serializes a model to GLB and parses it back", [] {
    tinygltf3::Model model;
    tinygltf3::ErrorStack errors;

    expect(fatal(eq(tinygltf3::parse(model, errors,
                                     reinterpret_cast<const std::uint8_t*>(kTriangleGltf.data()),
                                     kTriangleGltf.size()),
                    TG3_OK)));
    expect(!errors.has_error());

    tg3_write_options wopts{};
    tg3_write_options_init(&wopts);
    wopts.write_binary = 1;
    std::uint8_t* glb = nullptr;
    std::uint64_t glb_size = 0;

    expect(fatal(eq(tg3_write_to_memory(model.get(), errors.get(), &glb, &glb_size, &wopts), TG3_OK)));
    expect(fatal(ne(glb, nullptr)));
    expect(gt(glb_size, 12u));
    expect(eq(std::string_view(reinterpret_cast<const char*>(glb), 4), std::string_view("glTF")));

    tinygltf3::Model reloaded;
    expect(fatal(eq(tinygltf3::parse(reloaded, errors, glb, glb_size), TG3_OK)));
    expect(eq(reloaded->meshes_count, 1u));
    expect(eq(tg3_str_equals_cstr(reloaded->meshes[0].name, "Triangle"), 1));
    expect(eq(reloaded->buffers_count, 1u));
    expect(eq(reloaded->buffers[0].data.count, 36u));

    tg3_write_free(glb, &wopts);
}};

UTest reject_invalid_index{"rejects out-of-range node mesh index during validation", [] {
    constexpr std::string_view bad = R"json({
      "asset": { "version": "2.0" },
      "nodes": [{ "name": "Broken", "mesh": 99 }]
    })json";

    tinygltf3::Model model;
    tinygltf3::ErrorStack errors;
    tg3_error_code err = tinygltf3::parse(model, errors,
                                          reinterpret_cast<const std::uint8_t*>(bad.data()),
                                          bad.size());
    expect(eq(err, TG3_ERR_INVALID_INDEX));
    expect(errors.has_error());
    expect(gt(errors.count(), 0u));
}};

UTest streaming_writer{"writes a minimal glTF document through the streaming writer", [] {
    std::string out;
    tg3_write_options wopts{};
    tg3_write_options_init(&wopts);

    auto sink = [](const std::uint8_t* data, std::uint64_t size, void* ud) -> std::int32_t {
        static_cast<std::string*>(ud)->append(reinterpret_cast<const char*>(data), static_cast<std::size_t>(size));
        return 1;
    };

    tg3_writer* writer = tg3_writer_create(sink, &out, &wopts);
    expect(fatal(ne(writer, nullptr)));

    tg3_asset asset{};
    asset.version = tg3_str{"2.0", 3};
    asset.generator = tg3_str{"mwrap-stream", 12};
    expect(eq(tg3_writer_begin(writer, &asset), TG3_OK));

    tg3_node node{};
    node.name = tg3_str{"StreamedNode", 12};
    node.camera = m::TG3_INDEX_NONE;
    node.skin = m::TG3_INDEX_NONE;
    node.mesh = m::TG3_INDEX_NONE;
    node.light = m::TG3_INDEX_NONE;
    node.emitter = m::TG3_INDEX_NONE;
    expect(eq(tg3_writer_add_node(writer, &node), TG3_OK));
    expect(eq(tg3_writer_end(writer), TG3_OK));
    tg3_writer_destroy(writer);

    tinygltf3::Model parsed;
    tinygltf3::ErrorStack errors;
    expect(fatal(eq(tinygltf3::parse(parsed, errors,
                                     reinterpret_cast<const std::uint8_t*>(out.data()),
                                     out.size()),
                    TG3_OK)));
    expect(eq(parsed->nodes_count, 1u));
    expect(eq(tg3_str_equals_cstr(parsed->nodes[0].name, "StreamedNode"), 1));
}};

UTest utility_helpers{"checks component sizes, counts and URI helpers", [] {
    expect(eq(tg3_component_size(m::TG3_COMPONENT_TYPE_UNSIGNED_SHORT), 2));
    expect(eq(tg3_component_size(m::TG3_COMPONENT_TYPE_FLOAT), 4));
    expect(eq(tg3_num_components(m::TG3_TYPE_SCALAR), 1));
    expect(eq(tg3_num_components(m::TG3_TYPE_MAT4), 16));
    expect(eq(tg3_gltf_version_supported("2.0", 3), 1));
    expect(eq(tg3_gltf_version_supported("1.0", 3), 0));
    expect(eq(tg3_is_data_uri("data:application/octet-stream;base64,AA==", 40), 1));
    expect(eq(tg3_is_data_uri("buffer.bin", 10), 0));
}};

UTest fs_disabled_by_default{"refuses default file I/O when tinygltf-fs is not enabled", [] {
    tinygltf3::Model model;
    tinygltf3::ErrorStack errors;
    expect(eq(tinygltf3::parse_file(model, errors, "nonexistent.gltf"), TG3_ERR_FS_NOT_AVAILABLE));
    expect(errors.has_error());
}};
