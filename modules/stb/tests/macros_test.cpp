// The macros of the headers that are values: constants and the one that computes, in mcpplibs::mwrap::stb::macros.
import std;
import mcpplibs.mwrap.stb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::stb::macros;

static_assert(STBI_VERSION == 1);
static_assert(STB_DXT_NORMAL == 0 && STB_DXT_DITHER == 1 && STB_DXT_HIGHQUAL == 2);
static_assert(STBTT_MACSTYLE_DONTCARE == 0 && STBTT_MACSTYLE_BOLD == 1 && STBTT_MACSTYLE_ITALIC == 2 &&
              STBTT_MACSTYLE_UNDERSCORE == 4 && STBTT_MACSTYLE_NONE == 8);
static_assert(STBTT_POINT_SIZE(20) == -20);
static_assert(std::is_same_v<stbtt_vertex_type, short>);

UTest constants_agree_with_enumerators{"the macro constants agree with the enumerators of the same headers", tag{"macros"}, [] {
    // stb_image's component counts are enumerators; the module exports them as the header declares them.
    static_assert(STBI_default == 0 && STBI_grey == 1 && STBI_grey_alpha == 2 && STBI_rgb == 3 && STBI_rgb_alpha == 4);
    static_assert(STBTT_vmove == 1 && STBTT_vline == 2 && STBTT_vcurve == 3 && STBTT_vcubic == 4);
    expect(eq(STBI_rgb_alpha, 4));
}};

UTest point_size_is_negative{"a size in points is a negative size, as the packing calls read it", tag{"macros"}, [] {
    expect(eq(STBTT_POINT_SIZE(14.0f), -14.0f));
    expect(eq(STBTT_POINT_SIZE(-3), 3));
    int calls = 0;
    const auto once = [&] { return ++calls; };
    expect(eq(STBTT_POINT_SIZE(once()), -1));
    expect(eq(calls, 1));  // the argument is evaluated once
}};
