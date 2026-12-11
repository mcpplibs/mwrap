// The slint feature brings mcpplibs.mwrap.slint, version 1.19.0: Slint's runtime types (no window,
// no desktop session needed); every call below reaches libslint_cpp.
#include <cstdio>
#include <memory>
#include <string_view>

import mcpplibs.mwrap.slint;

int main() {
    int failures = 0;
    slint::SharedString text("Hello");
    text += ", Slint";
    failures += std::string_view(text) != "Hello, Slint";

    auto model = std::make_shared<slint::VectorModel<int>>();
    model->push_back(1);
    model->push_back(2);
    model->set_row_data(1, 7);
    failures += model->row_count() != 2 || *model->row_data(1) != 7;

    auto mixed = slint::Color::from_rgb_uint8(255, 0, 0).mix(slint::Color::from_rgb_uint8(0, 0, 255), 0.5f);
    failures += mixed.red() <= 100 || mixed.blue() <= 100;
    if (failures) std::fprintf(stderr, "%d failures\n", failures);
    return failures;
}
