// The raw header and the import in one translation unit (the header first, the
// canonical order): the module's names are the very same entities.
#include <cgltf.h>

import std;
import mcpplibs.mwrap.cgltf;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest same_entities{"the header's declarations and the module's are one", tag{"header mix"}, [] {
    static_assert(std::is_same_v<decltype(&::cgltf_free), void (*)(cgltf_data*)>);
    static_assert(std::is_same_v<cgltf_size, std::size_t>);
    expect(eq(cgltf_num_components(cgltf_type_vec3), 3u));
    expect(eq(cgltf_component_size(cgltf_component_type_r_16u), 2u));
}};
