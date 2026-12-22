import std;
import mcpplibs.mwrap.qoi;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::qoi::macros;

UTest qoi_roundtrip{"qoi_encode/qoi_decode round-trip RGBA and file IO", tag{"qoi"}, [] {
    const std::array<unsigned char, 16> px = {
        255, 0,   0,   255,
        0,   255, 0,   255,
        0,   0,   255, 255,
        255, 255, 0,   128,
    };
    qoi_desc desc{2, 2, 4, QOI_SRGB};
    int len = 0;
    void* enc = qoi_encode(px.data(), &desc, &len);
    expect(enc != nullptr && len > 14);

    qoi_desc out_desc{};
    auto* dec = static_cast<unsigned char*>(qoi_decode(enc, len, &out_desc, 0));
    expect(dec != nullptr);
    expect(eq(out_desc.width, 2u));
    expect(eq(out_desc.height, 2u));
    expect(eq(out_desc.channels, static_cast<unsigned char>(4)));
    expect(eq(out_desc.colorspace, static_cast<unsigned char>(QOI_SRGB)));
    expect(std::equal(px.begin(), px.end(), dec));
    std::free(dec);
    std::free(enc);

    const std::string path = (std::filesystem::temp_directory_path() / "mwrap_qoi_test.qoi").string();
    expect(qoi_write(path.c_str(), px.data(), &desc) > 0);
    qoi_desc fdesc{};
    auto* fdec = static_cast<unsigned char*>(qoi_read(path.c_str(), &fdesc, 4));
    std::filesystem::remove(path);
    expect(fdec != nullptr);
    expect(std::equal(px.begin(), px.end(), fdec));
    std::free(fdec);
}};
