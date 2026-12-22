import std;
import mcpplibs.mwrap.libspng;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::libspng::macros;

UTest libspng_version_and_errors{"version string and strerror metadata", tag{"meta"}, [] {
    expect(eq(std::string_view{spng_version_string()}, std::string_view{"0.7.4"}));
    expect(eq(SPNG_VERSION_MAJOR, 0));
    expect(eq(SPNG_VERSION_MINOR, 7));
    expect(eq(SPNG_VERSION_PATCH, 4));
    expect(std::string_view{spng_strerror(SPNG_OK)}.find("success") != std::string_view::npos);
    expect(spng_strerror(SPNG_ESIGNATURE) != nullptr);
}};

UTest libspng_roundtrip{"encode and decode a 2x2 RGBA PNG in memory", tag{"png"}, [] {
    const std::array<std::uint8_t, 16> pixels = {
        255, 0,   0,   255,
        0,   255, 0,   255,
        0,   0,   255, 255,
        255, 255, 0,   255,
    };

    spng_ctx* enc = spng_ctx_new(SPNG_CTX_ENCODER);
    expect(enc != nullptr);
    expect(eq(spng_set_option(enc, SPNG_ENCODE_TO_BUFFER, 1), SPNG_OK));
    spng_ihdr ihdr{};
    ihdr.width = 2;
    ihdr.height = 2;
    ihdr.bit_depth = 8;
    ihdr.color_type = SPNG_COLOR_TYPE_TRUECOLOR_ALPHA;
    expect(eq(spng_set_ihdr(enc, &ihdr), SPNG_OK));
    expect(eq(spng_encode_image(enc, pixels.data(), pixels.size(), SPNG_FMT_PNG, SPNG_ENCODE_FINALIZE), SPNG_OK));

    std::size_t png_len = 0;
    int err = 0;
    void* png_buf = spng_get_png_buffer(enc, &png_len, &err);
    expect(eq(err, SPNG_OK));
    expect(png_buf != nullptr && png_len > 8);

    std::vector<std::uint8_t> encoded(static_cast<std::uint8_t*>(png_buf),
                                      static_cast<std::uint8_t*>(png_buf) + png_len);
    std::free(png_buf);
    spng_ctx_free(enc);

    spng_ctx* dec = spng_ctx_new(0);
    expect(dec != nullptr);
    expect(eq(spng_set_png_buffer(dec, encoded.data(), encoded.size()), SPNG_OK));
    spng_ihdr decoded_ihdr{};
    expect(eq(spng_get_ihdr(dec, &decoded_ihdr), SPNG_OK));
    expect(eq(decoded_ihdr.width, std::uint32_t{2}));
    expect(eq(decoded_ihdr.height, std::uint32_t{2}));

    std::size_t out_len = 0;
    expect(eq(spng_decoded_image_size(dec, SPNG_FMT_RGBA8, &out_len), SPNG_OK));
    expect(eq(out_len, pixels.size()));
    std::array<std::uint8_t, 16> out{};
    expect(eq(spng_decode_image(dec, out.data(), out.size(), SPNG_FMT_RGBA8, 0), SPNG_OK));
    expect(out == pixels);
    spng_ctx_free(dec);
}};
