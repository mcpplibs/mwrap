// The loader and the writer through the module alone: a triangle whose buffer
// is in the document itself, parsed, loaded, validated, read and written back.
import std;
import mcpplibs.mwrap.cgltf;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

// Three positions (36 bytes of floats) and three 16-bit indices (6 bytes, padded to 44), as base64.
constexpr std::string_view triangle = R"({
  "asset": {"version": "2.0", "generator": "cgltf-m tests"},
  "scene": 0,
  "scenes": [{"name": "the scene", "nodes": [0]}],
  "nodes": [{"name": "a triangle", "mesh": 0, "translation": [1, 2, 3], "scale": [2, 2, 2]}],
  "meshes": [{"name": "tri", "primitives": [{"attributes": {"POSITION": 0}, "indices": 1, "material": 0}]}],
  "materials": [{"name": "red", "pbrMetallicRoughness": {"baseColorFactor": [1, 0, 0, 1], "metallicFactor": 0.25, "roughnessFactor": 0.5}, "doubleSided": true}],
  "buffers": [{"byteLength": 44, "uri": "data:application/octet-stream;base64,AAAAAAAAAAAAAAAAAACAPwAAAAAAAAAAAAAAAAAAgD8AAAAAAAABAAIAAAA="}],
  "bufferViews": [{"buffer": 0, "byteOffset": 0, "byteLength": 36, "target": 34962}, {"buffer": 0, "byteOffset": 36, "byteLength": 6, "target": 34963}],
  "accessors": [
    {"bufferView": 0, "componentType": 5126, "count": 3, "type": "VEC3", "min": [0, 0, 0], "max": [1, 1, 0]},
    {"bufferView": 1, "componentType": 5123, "count": 3, "type": "SCALAR"}
  ]
})";

struct Parsed {
    cgltf_data* data = nullptr;
    ~Parsed() { cgltf_free(data); }
};

}  // namespace

UTest parses_loads_and_validates{"a glTF document is parsed, loaded and validated", tag{"api"}, [] {
    const cgltf_options options{};
    Parsed parsed;
    expect(fatal(eq(cgltf_parse(&options, triangle.data(), triangle.size(), &parsed.data), cgltf_result_success)));
    expect(fatal(eq(cgltf_load_buffers(&options, parsed.data, nullptr), cgltf_result_success)));
    expect(eq(cgltf_validate(parsed.data), cgltf_result_success));
    const cgltf_data& data = *parsed.data;
    expect(eq(data.file_type, cgltf_file_type_gltf));
    expect(eq(std::string_view{data.asset.version}, "2.0"));
    expect(fatal(eq(data.meshes_count, 1u)));
    expect(fatal(eq(data.nodes_count, 1u)));
    expect(eq(std::string_view{data.nodes[0].name}, "a triangle"));
    expect(eq(data.nodes[0].mesh, &data.meshes[0]));
    expect(eq(cgltf_node_index(&data, &data.nodes[0]), 0u));

    const cgltf_primitive& primitive = data.meshes[0].primitives[0];
    expect(eq(primitive.type, cgltf_primitive_type_triangles));
    const cgltf_accessor* positions = cgltf_find_accessor(&primitive, cgltf_attribute_type_position, 0);
    expect(fatal(ne(positions, nullptr)));
    expect(eq(positions->count, 3u));
    std::array<cgltf_float, 9> corners{};
    expect(eq(cgltf_accessor_unpack_floats(positions, corners.data(), corners.size()), 9u));
    expect(eq(corners, (std::array<cgltf_float, 9>{0, 0, 0, 1, 0, 0, 0, 1, 0})));
    expect(fatal(ne(primitive.indices, nullptr)));
    expect(eq(cgltf_accessor_read_index(primitive.indices, 0), 0u));
    expect(eq(cgltf_accessor_read_index(primitive.indices, 1), 1u));
    expect(eq(cgltf_accessor_read_index(primitive.indices, 2), 2u));

    expect(fatal(ne(primitive.material, nullptr)));
    expect(primitive.material->has_pbr_metallic_roughness);
    expect(eq(primitive.material->pbr_metallic_roughness.base_color_factor[0], 1.0f));
    expect(eq(primitive.material->pbr_metallic_roughness.metallic_factor, 0.25f));
    expect(primitive.material->double_sided);
}};

UTest node_transform{"a node's transform is its translation, rotation and scale", tag{"api"}, [] {
    const cgltf_options options{};
    Parsed parsed;
    expect(fatal(eq(cgltf_parse(&options, triangle.data(), triangle.size(), &parsed.data), cgltf_result_success)));
    std::array<cgltf_float, 16> matrix{};
    cgltf_node_transform_world(&parsed.data->nodes[0], matrix.data());
    expect(eq(matrix[0], 2.0f));
    expect(eq(matrix[5], 2.0f));
    expect(eq(matrix[12], 1.0f));
    expect(eq(matrix[13], 2.0f));
    expect(eq(matrix[14], 3.0f));
    expect(eq(matrix[15], 1.0f));
}};

UTest broken_documents_are_refused{"what is not glTF is refused with its reason", tag{"api"}, [] {
    const cgltf_options options{};
    Parsed parsed;
    const std::string_view broken = R"({"asset": {"version": "2.0"}, "meshes": [)";
    expect(eq(cgltf_parse(&options, broken.data(), broken.size(), &parsed.data), cgltf_result_invalid_json));
    expect(eq(parsed.data, nullptr));
    expect(eq(cgltf_parse(&options, nullptr, 0, &parsed.data), cgltf_result_data_too_short));
    // An index past what the document has is not a document.
    const std::string_view past = R"({"asset": {"version": "2.0"}, "nodes": [{"mesh": 3}]})";
    expect(eq(cgltf_parse(&options, past.data(), past.size(), &parsed.data), cgltf_result_invalid_gltf));
}};

UTest writer_round_trip{"the writer gives back a document that parses the same", tag{"api"}, [] {
    const cgltf_options options{};
    Parsed parsed;
    expect(fatal(eq(cgltf_parse(&options, triangle.data(), triangle.size(), &parsed.data), cgltf_result_success)));
    const cgltf_size needed = cgltf_write(&options, nullptr, 0, parsed.data);
    expect(fatal(gt(needed, 0u)));
    std::string written(needed, '\0');
    expect(eq(cgltf_write(&options, written.data(), written.size(), parsed.data), needed));
    Parsed again;
    expect(fatal(eq(cgltf_parse(&options, written.data(), written.size() - 1, &again.data), cgltf_result_success)));
    expect(eq(again.data->meshes_count, 1u));
    expect(eq(again.data->accessors_count, 2u));
    expect(eq(std::string_view{again.data->materials[0].name}, "red"));
    expect(eq(again.data->nodes[0].translation[2], 3.0f));
}};

UTest uris_and_strings_are_decoded{"URIs and strings are decoded in place", tag{"api"}, [] {
    std::string uri = "a%20file%2Bname.bin";
    uri.resize(cgltf_decode_uri(uri.data()));
    expect(eq(uri, "a file+name.bin"));
    std::string text = R"(line\nbreak \"quoted\")";
    text.resize(cgltf_decode_string(text.data()));
    expect(eq(text, "line\nbreak \"quoted\""));
    expect(eq(cgltf_calc_size(cgltf_type_mat4, cgltf_component_type_r_32f), 64u));
}};
