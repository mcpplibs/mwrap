// Mixing the upstream header and the module in one translation unit: includes first, then imports.
#include <glaze/glaze.hpp>
import std;
import mcpplibs.mwrap.glaze;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace glaze_mix_test_types {

struct MixItem {
    int code = 0;
    std::string message{};
};

}  // namespace glaze_mix_test_types

using glaze_mix_test_types::MixItem;

UTest header_and_module_mix{"upstream header and module coexist in one translation unit", tag{"header mix"}, [] {
    MixItem item{200, "ok"};
    auto json = glz::write_json(item);
    expect(fatal(json.has_value()));

    MixItem decoded{};
    expect(fatal(!glz::read_json(decoded, *json)));
    expect(eq(decoded.code, 200));
    expect(eq(decoded.message, std::string{"ok"}));
}};
