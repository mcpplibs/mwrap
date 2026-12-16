// compat.cgltf through its headers: the implementation compiled from the generated TU, parsed and written back.
#include <cgltf.h>
#include <cgltf_write.h>

#include <string>
#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {
constexpr std::string_view document = R"({"asset": {"version": "2.0"}})";
}

UTest parses_a_document{"the loader is linked and parses a document", tag{"compat"}, [] {
    const cgltf_options options{};
    cgltf_data* data = nullptr;
    expect(fatal(eq(cgltf_parse(&options, document.data(), document.size(), &data), cgltf_result_success)));
    expect(fatal(ne(data, nullptr)));
    expect(eq(std::string_view{data->asset.version}, "2.0"));
    expect(eq(cgltf_num_components(cgltf_type_vec3), 3u));
    const cgltf_size needed = cgltf_write(&options, nullptr, 0, data);
    expect(gt(needed, 0u));
    cgltf_free(data);
}};
