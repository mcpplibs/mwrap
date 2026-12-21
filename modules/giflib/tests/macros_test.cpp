// The mapped macros under mcpplibs::mwrap::giflib::macros: constants, strings and GIF_ASPECT_RATIO as a function.
#include <string_view>
import mcpplibs.mwrap.giflib;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::giflib::macros;

static_assert(macros::GIFLIB_MAJOR == 5 && macros::GIFLIB_MINOR == 2 && macros::GIFLIB_RELEASE == 2);
static_assert(macros::GIF_OK == 1 && macros::GIF_ERROR == 0);
static_assert(macros::D_GIF_ERR_NOT_GIF_FILE == 103 && macros::E_GIF_ERR_NO_COLOR_MAP == 5);
static_assert(macros::GRAPHICS_EXT_FUNC_CODE == 0xf9 && macros::NO_TRANSPARENT_COLOR == -1);
static_assert(macros::GIF_STAMP_LEN == 6);
static_assert(macros::GIF_ASPECT_RATIO(1) == 1 + 15.0 / 64.0);

UTest test_macros{"the giflib macros", tag{"macros"}, [] {
    expect(eq(std::string_view{macros::GIF89_STAMP}, std::string_view{"GIF89a"}));
    expect(eq(std::string_view{macros::GIF87_STAMP}, std::string_view{"GIF87a"}));
    expect(eq(macros::GIF_FONT_WIDTH, 8));
    int aspect = 49;
    expect(eq(macros::GIF_ASPECT_RATIO(aspect++), 49 + 15.0 / 64.0));  // the argument is read once
    expect(eq(aspect, 50));
}};
