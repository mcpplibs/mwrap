// stb_dxt through the module: a 4 x 4 block is compressed, and decoded here by the BC1 / BC3 rules.
import std;
import mcpplibs.mwrap.stb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::stb::macros;  // STB_DXT_NORMAL and the others: macros, so in the macros namespace

namespace {

struct Rgb {
    int r, g, b;
};

Rgb from565(unsigned c) {
    const int r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
    return {(r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2)};
}

// BC1: two 5:6:5 endpoints and a 2-bit index for each of the 16 pixels.
std::array<Rgb, 16> decode_bc1(const unsigned char* block) {
    const unsigned c0 = block[0] | (block[1] << 8), c1 = block[2] | (block[3] << 8);
    const Rgb a = from565(c0), b = from565(c1);
    std::array<Rgb, 4> palette{};
    palette[0] = a;
    palette[1] = b;
    if (c0 > c1) {
        palette[2] = {(2 * a.r + b.r) / 3, (2 * a.g + b.g) / 3, (2 * a.b + b.b) / 3};
        palette[3] = {(a.r + 2 * b.r) / 3, (a.g + 2 * b.g) / 3, (a.b + 2 * b.b) / 3};
    } else {
        palette[2] = {(a.r + b.r) / 2, (a.g + b.g) / 2, (a.b + b.b) / 2};
        palette[3] = {0, 0, 0};
    }
    const std::uint32_t indices = block[4] | (block[5] << 8) | (block[6] << 16) | (std::uint32_t{block[7]} << 24);
    std::array<Rgb, 16> out{};
    for (int i = 0; i < 16; ++i) out[i] = palette[(indices >> (2 * i)) & 3];
    return out;
}

std::array<unsigned char, 64> rgba(auto colour_of) {
    std::array<unsigned char, 64> px{};
    for (int i = 0; i < 16; ++i) {
        const auto [r, g, b, a] = colour_of(i % 4, i / 4);
        px[i * 4 + 0] = static_cast<unsigned char>(r);
        px[i * 4 + 1] = static_cast<unsigned char>(g);
        px[i * 4 + 2] = static_cast<unsigned char>(b);
        px[i * 4 + 3] = static_cast<unsigned char>(a);
    }
    return px;
}

}  // namespace

UTest bc1_solid{"a solid block decodes to its colour within the 5:6:5 steps", tag{"dxt"}, [] {
    const auto px = rgba([](int, int) { return std::array{200, 100, 50, 255}; });
    unsigned char block[8] = {};
    stb_compress_dxt_block(block, px.data(), 0, STB_DXT_NORMAL);
    for (const auto& c : decode_bc1(block)) {
        expect(le(std::abs(c.r - 200), 8));
        expect(le(std::abs(c.g - 100), 4));
        expect(le(std::abs(c.b - 50), 8));
    }
}};

UTest bc1_two_colours{"a block of two colours keeps them apart", tag{"dxt"}, [] {
    const auto px = rgba([](int x, int) { return x < 2 ? std::array{255, 0, 0, 255} : std::array{0, 0, 255, 255}; });
    unsigned char block[8] = {};
    stb_compress_dxt_block(block, px.data(), 0, STB_DXT_HIGHQUAL);
    const auto out = decode_bc1(block);
    for (int i = 0; i < 16; ++i) {
        const bool left = i % 4 < 2;
        expect(le(std::abs(out[i].r - (left ? 255 : 0)), 8)) << "pixel " << i;
        expect(le(std::abs(out[i].b - (left ? 0 : 255)), 8)) << "pixel " << i;
        expect(le(out[i].g, 4)) << "pixel " << i;
    }
}};

UTest bc3_alpha{"with alpha the block is 16 bytes and its alpha endpoints are the alpha given", tag{"dxt"}, [] {
    const auto px = rgba([](int, int) { return std::array{10, 20, 30, 128}; });
    unsigned char block[16] = {};
    stb_compress_dxt_block(block, px.data(), 1, STB_DXT_NORMAL);
    expect(eq(block[0], static_cast<unsigned char>(128)));  // alpha0
    expect(eq(block[1], static_cast<unsigned char>(128)));  // alpha1
    // The colour half, which follows the alpha half, is still the colour.
    for (const auto& c : decode_bc1(block + 8)) expect(le(std::abs(c.b - 30), 8));
}};

UTest bc4_gradient{"BC4 keeps the extremes of a one-channel gradient as its endpoints", tag{"dxt"}, [] {
    std::array<unsigned char, 16> grey{};
    for (int i = 0; i < 16; ++i) grey[i] = static_cast<unsigned char>(i * 17);  // 0 .. 255
    unsigned char block[8] = {};
    stb_compress_bc4_block(block, grey.data());
    const int hi = std::max(block[0], block[1]), lo = std::min(block[0], block[1]);
    expect(le(lo, 8));
    expect(ge(hi, 247));
}};
