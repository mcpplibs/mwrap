// stb_image and stb_image_write through the module: what is written is read back.
import std;
import mcpplibs.mwrap.stb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

using Bytes = std::vector<unsigned char>;

void append(void* context, void* data, int size) {
    auto& out = *static_cast<Bytes*>(context);
    const auto* p = static_cast<const unsigned char*>(data);
    out.insert(out.end(), p, p + size);
}

// A picture whose every sample is its own: a swapped channel, a transposed row or a shifted
// column changes the bytes.
Bytes picture(int w, int h, int comp) {
    Bytes px(static_cast<std::size_t>(w) * h * comp);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            for (int c = 0; c < comp; ++c) px[(static_cast<std::size_t>(y) * w + x) * comp + c] = static_cast<unsigned char>(x * 37 + y * 11 + c * 83 + 5);
    return px;
}

struct Decoded {
    int w = 0, h = 0, comp = 0;
    Bytes px;
};

// Decodes with stb_image, whatever the container, and frees the buffer stb_image allocated.
Decoded decode(const Bytes& file, int want = 0) {
    Decoded d;
    stbi_uc* data = stbi_load_from_memory(file.data(), static_cast<int>(file.size()), &d.w, &d.h, &d.comp, want);
    if (data != nullptr) {
        const int n = want != 0 ? want : d.comp;
        d.px.assign(data, data + static_cast<std::size_t>(d.w) * d.h * n);
        stbi_image_free(data);
    }
    return d;
}

}  // namespace

UTest png_round_trip{"a PNG is read back sample for sample", tag{"image"}, [] {
    for (const int comp : {1, 2, 3, 4}) {
        const auto src = picture(13, 7, comp);
        Bytes file;
        expect(fatal(ne(stbi_write_png_to_func(append, &file, 13, 7, comp, src.data(), 13 * comp), 0))) << "comp " << comp;
        expect(fatal(gt(file.size(), 8u)));
        // The PNG signature.
        expect(eq(file[1], static_cast<unsigned char>('P')));
        expect(eq(file[2], static_cast<unsigned char>('N')));
        expect(eq(file[3], static_cast<unsigned char>('G')));
        const auto d = decode(file);
        expect(eq(d.w, 13));
        expect(eq(d.h, 7));
        expect(eq(d.comp, comp));
        expect(d.px == src) << "comp " << comp;
    }
}};

UTest bmp_and_tga_round_trip{"BMP and TGA are read back sample for sample", tag{"image"}, [] {
    const auto src = picture(9, 5, 3);
    Bytes bmp, tga, tga_raw;
    expect(fatal(ne(stbi_write_bmp_to_func(append, &bmp, 9, 5, 3, src.data()), 0)));
    expect(fatal(ne(stbi_write_tga_to_func(append, &tga, 9, 5, 3, src.data()), 0)));
    stbi_write_tga_with_rle = 0;  // a variable of the library, through the module
    expect(fatal(ne(stbi_write_tga_to_func(append, &tga_raw, 9, 5, 3, src.data()), 0)));
    stbi_write_tga_with_rle = 1;
    expect(eq(bmp[0], static_cast<unsigned char>('B')));
    expect(eq(bmp[1], static_cast<unsigned char>('M')));
    for (const auto* file : {&bmp, &tga, &tga_raw}) {
        const auto d = decode(*file);
        expect(eq(d.w, 9));
        expect(eq(d.h, 5));
        expect(eq(d.comp, 3));
        expect(d.px == src);
    }
    // A run of one colour is what the run-length encoding is for.
    const Bytes flat(64 * 64 * 3, 200);
    Bytes rle, raw;
    expect(fatal(ne(stbi_write_tga_to_func(append, &rle, 64, 64, 3, flat.data()), 0)));
    stbi_write_tga_with_rle = 0;
    expect(fatal(ne(stbi_write_tga_to_func(append, &raw, 64, 64, 3, flat.data()), 0)));
    stbi_write_tga_with_rle = 1;
    expect(lt(rle.size(), raw.size() / 10));
}};

UTest hdr_round_trip{"a Radiance HDR keeps the floats to a percent", tag{"image"}, [] {
    const std::vector<float> src = {0.5f, 1.0f, 2.0f, 100.0f, 0.25f, 3.5f, 0.0f, 0.0f, 0.0f, 7.0f, 7.0f, 7.0f};
    Bytes file;
    expect(fatal(ne(stbi_write_hdr_to_func(append, &file, 2, 2, 3, src.data()), 0)));
    expect(ne(stbi_is_hdr_from_memory(file.data(), static_cast<int>(file.size())), 0));
    int w = 0, h = 0, comp = 0;
    float* back = stbi_loadf_from_memory(file.data(), static_cast<int>(file.size()), &w, &h, &comp, 0);
    expect(fatal(ne(back, nullptr)));
    expect(eq(w, 2));
    expect(eq(h, 2));
    expect(eq(comp, 3));
    // RGBE: one 8-bit exponent for the three channels, so the error is a fraction of the pixel's largest channel.
    for (int i = 0; i < 12; ++i) {
        const float largest = std::max({src[i / 3 * 3], src[i / 3 * 3 + 1], src[i / 3 * 3 + 2]});
        expect(near(back[i], src[i], largest / 100 + 0.001f)) << "sample " << i;
    }
    stbi_image_free(back);
}};

UTest jpeg_is_lossy_but_close{"a JPEG of a flat picture is close to it", tag{"image"}, [] {
    Bytes src(32 * 32 * 3);
    for (std::size_t i = 0; i < src.size(); i += 3) {
        src[i] = 200;
        src[i + 1] = 100;
        src[i + 2] = 50;
    }
    Bytes file;
    expect(fatal(ne(stbi_write_jpg_to_func(append, &file, 32, 32, 3, src.data(), 90), 0)));
    expect(eq(file[0], static_cast<unsigned char>(0xFF)));
    expect(eq(file[1], static_cast<unsigned char>(0xD8)));
    const auto d = decode(file);
    expect(fatal(eq(d.px.size(), src.size())));
    expect(eq(d.comp, 3));
    int worst = 0;
    for (std::size_t i = 0; i < src.size(); ++i) worst = std::max(worst, std::abs(int(d.px[i]) - int(src[i])));
    expect(le(worst, 6));
}};

UTest conversion_and_info{"channels are converted and the header is read without decoding", tag{"image"}, [] {
    const auto src = picture(6, 4, 3);
    Bytes file;
    expect(fatal(ne(stbi_write_png_to_func(append, &file, 6, 4, 3, src.data(), 18), 0)));
    int w = 0, h = 0, comp = 0;
    expect(ne(stbi_info_from_memory(file.data(), static_cast<int>(file.size()), &w, &h, &comp), 0));
    expect(eq(w, 6));
    expect(eq(h, 4));
    expect(eq(comp, 3));
    // RGB asked as RGBA: alpha is opaque, the colours are those of the file.
    const auto rgba = decode(file, STBI_rgb_alpha);
    expect(fatal(eq(rgba.px.size(), std::size_t{6 * 4 * 4})));
    for (std::size_t p = 0; p < 24; ++p) {
        expect(eq(rgba.px[p * 4 + 0], src[p * 3 + 0]));
        expect(eq(rgba.px[p * 4 + 1], src[p * 3 + 1]));
        expect(eq(rgba.px[p * 4 + 2], src[p * 3 + 2]));
        expect(eq(rgba.px[p * 4 + 3], static_cast<unsigned char>(255)));
    }
    const auto grey = decode(file, STBI_grey);
    expect(eq(grey.px.size(), std::size_t{24}));
}};

UTest vertical_flip{"the flip on load is the library's own switch", tag{"image"}, [] {
    const auto src = picture(3, 2, 1);
    Bytes file;
    expect(fatal(ne(stbi_write_png_to_func(append, &file, 3, 2, 1, src.data(), 3), 0)));
    stbi_set_flip_vertically_on_load(1);
    const auto flipped = decode(file);
    stbi_set_flip_vertically_on_load(0);
    expect(fatal(eq(flipped.px.size(), std::size_t{6})));
    for (int x = 0; x < 3; ++x) {
        expect(eq(flipped.px[x], src[3 + x]));
        expect(eq(flipped.px[3 + x], src[x]));
    }
}};

namespace {
struct Cursor {
    const Bytes* bytes;
    std::size_t at = 0;
};
}  // namespace

UTest io_callbacks{"an image is read through the caller's own callbacks", tag{"image"}, [] {
    const auto src = picture(8, 8, 3);
    Bytes file;
    expect(fatal(ne(stbi_write_png_to_func(append, &file, 8, 8, 3, src.data(), 24), 0)));
    stbi_io_callbacks cb{
        [](void* user, char* data, int size) {
            auto& c = *static_cast<Cursor*>(user);
            const auto n = std::min<std::size_t>(static_cast<std::size_t>(size), c.bytes->size() - c.at);
            std::memcpy(data, c.bytes->data() + c.at, n);
            c.at += n;
            return static_cast<int>(n);
        },
        [](void* user, int n) {
            auto& c = *static_cast<Cursor*>(user);
            c.at = static_cast<std::size_t>(static_cast<long>(c.at) + n);
        },
        [](void* user) {
            auto& c = *static_cast<Cursor*>(user);
            return static_cast<int>(c.at >= c.bytes->size());
        }};
    Cursor cursor{&file};
    int w = 0, h = 0, comp = 0;
    stbi_uc* data = stbi_load_from_callbacks(&cb, &cursor, &w, &h, &comp, 0);
    expect(fatal(ne(data, nullptr)));
    expect(eq(w, 8));
    expect(eq(h, 8));
    expect(eq(comp, 3));
    expect(std::equal(src.begin(), src.end(), data));
    stbi_image_free(data);
}};

UTest failure_reason{"a file that is no image fails with a reason", tag{"image"}, [] {
    const Bytes junk(64, 0x5A);
    int w = 0, h = 0, comp = 0;
    expect(eq(stbi_load_from_memory(junk.data(), static_cast<int>(junk.size()), &w, &h, &comp, 0), nullptr));
    const char* why = stbi_failure_reason();
    expect(fatal(ne(why, nullptr)));
    expect(ne(std::string_view{why}, ""));
    expect(eq(stbi_info_from_memory(junk.data(), static_cast<int>(junk.size()), &w, &h, &comp), 0));
}};

UTest file_round_trip{"a file on disk is written and read by name", tag{"image"}, [] {
    const auto path = (std::filesystem::temp_directory_path() / "mwrap_stb_image_test.png").string();
    const auto src = picture(5, 5, 4);
    expect(fatal(ne(stbi_write_png(path.c_str(), 5, 5, 4, src.data(), 20), 0)));
    int w = 0, h = 0, comp = 0;
    stbi_uc* data = stbi_load(path.c_str(), &w, &h, &comp, 0);
    expect(fatal(ne(data, nullptr)));
    expect(eq(w, 5));
    expect(eq(comp, 4));
    expect(std::equal(src.begin(), src.end(), data));
    stbi_image_free(data);
    std::filesystem::remove(path);
}};
