import std;
import mcpplibs.mwrap.lodepng;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest lodepng_cpp_and_c_roundtrip{"C++ lodepng:: and C lodepng_* encode/decode 2x2 RGBA round-trip", tag{"png"}, [] {
    const std::vector<unsigned char> px = {
        255, 0,   0,   255,
        0,   255, 0,   255,
        0,   0,   255, 255,
        255, 255, 0,   128,
    };

    std::vector<unsigned char> png;
    expect(eq(lodepng::encode(png, px, 2, 2), 0u));
    expect(png.size() > 8);

    std::vector<unsigned char> out;
    unsigned w = 0, h = 0;
    expect(eq(lodepng::decode(out, w, h, png), 0u));
    expect(eq(w, 2u));
    expect(eq(h, 2u));
    expect(out == px);

    unsigned char* c_png = nullptr;
    std::size_t c_size = 0;
    expect(eq(lodepng_encode32(&c_png, &c_size, px.data(), 2, 2), 0u));
    expect(c_png != nullptr && c_size > 8);

    unsigned char* c_out = nullptr;
    unsigned cw = 0, ch = 0;
    expect(eq(lodepng_decode32(&c_out, &cw, &ch, c_png, c_size), 0u));
    expect(eq(cw, 2u));
    expect(eq(ch, 2u));
    expect(std::equal(px.begin(), px.end(), c_out));
    std::free(c_out);
    std::free(c_png);

    expect(std::string_view{lodepng_error_text(0)}.find("no error") != std::string_view::npos);
}};

UTest lodepng_state_api{"lodepng::State inspects PNG dimensions and color type", tag{"state"}, [] {
    const std::vector<unsigned char> px(4 * 3 * 2, 42);
    std::vector<unsigned char> png;
    expect(eq(lodepng::encode(png, px, 3, 2), 0u));
    lodepng::State state;
    std::vector<unsigned char> out;
    unsigned w = 0, h = 0;
    expect(eq(lodepng::decode(out, w, h, state, png), 0u));
    expect(eq(w, 3u));
    expect(eq(h, 2u));
    expect(eq(state.info_raw.colortype, LCT_RGBA));
    expect(eq(state.info_png.color.colortype, LCT_PALETTE));
}};
