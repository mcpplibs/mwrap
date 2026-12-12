// The slint feature brings mcpplibs.mwrap.slint, version 1.19.0: Slint's runtime types (no window,
// no desktop session needed); every call below reaches libslint_cpp.
#include <cstdio>
#include <memory>
#include <string_view>

import mcpplibs.mwrap.slint;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest slint_feature_test{"the slint feature", tag{"feature"}, [] {
    slint::SharedString text("Hello");
    text += ", Slint";
    expect(eq(std::string_view(text), "Hello, Slint"));

    auto model = std::make_shared<slint::VectorModel<int>>();
    model->push_back(1);
    model->push_back(2);
    model->set_row_data(1, 7);
    expect(!(model->row_count() != 2 || *model->row_data(1) != 7));

    auto mixed = slint::Color::from_rgb_uint8(255, 0, 0).mix(slint::Color::from_rgb_uint8(0, 0, 255), 0.5f);
    expect(!(mixed.red() <= 100 || mixed.blue() <= 100));
}};
