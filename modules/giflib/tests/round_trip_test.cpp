// GIF through the module, in memory: a two-frame animation with a palette, a transparent colour and delays written
// with EGifSpew and read back with DGifSlurp, pixel for pixel; the same frames give the same bytes twice; a stream
// that is not a GIF is refused with its error.
#include <cstdlib>
#include <cstring>
#include <string_view>
#include <vector>
import mcpplibs.mwrap.giflib;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::giflib::macros;  // GIF_OK, DISPOSE_BACKGROUND, ...: the header's macros as constants

namespace {

constexpr int width = 16, height = 8;

// The bytes written, and a read position for reading them back.
struct Buffer {
    std::vector<GifByteType> bytes;
    std::size_t read = 0;
};

int write_bytes(GifFileType* gif, const GifByteType* data, int length) {
    auto& buffer = *static_cast<Buffer*>(gif->UserData);
    buffer.bytes.insert(buffer.bytes.end(), data, data + length);
    return length;
}

int read_bytes(GifFileType* gif, GifByteType* data, int length) {
    auto& buffer = *static_cast<Buffer*>(gif->UserData);
    const std::size_t count = std::min<std::size_t>(static_cast<std::size_t>(length), buffer.bytes.size() - buffer.read);
    std::memcpy(data, buffer.bytes.data() + buffer.read, count);
    buffer.read += count;
    return static_cast<int>(count);
}

GifByteType pixel(int frame, int x, int y) { return static_cast<GifByteType>((x + y + frame) % 4); }

std::vector<GifByteType> encode() {
    Buffer buffer;
    int error = 0;
    GifFileType* gif = EGifOpen(&buffer, write_bytes, &error);
    expect(fatal(gif != nullptr));
    gif->SWidth = width;
    gif->SHeight = height;
    gif->SColorResolution = 8;
    gif->SBackGroundColor = 0;
    const GifColorType colours[4] = {{0, 0, 0}, {255, 0, 0}, {0, 255, 0}, {0, 0, 255}};
    gif->SColorMap = GifMakeMapObject(4, colours);
    for (int frame = 0; frame < 2; ++frame) {
        SavedImage* image = GifMakeSavedImage(gif, nullptr);
        image->ImageDesc = {0, 0, width, height, false, nullptr};
        image->RasterBits = static_cast<GifByteType*>(std::malloc(width * height));
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x) image->RasterBits[y * width + x] = pixel(frame, x, y);
        GraphicsControlBlock control{DISPOSE_BACKGROUND, false, 10 + frame * 5, frame == 1 ? 0 : NO_TRANSPARENT_COLOR};
        expect(eq(EGifGCBToSavedExtension(&control, gif, frame), GIF_OK));
    }
    EGifSetGifVersion(gif, true);
    expect(eq(EGifSpew(gif), GIF_OK));  // writes and closes
    return buffer.bytes;
}

}  // namespace

UTest test_round_trip{"an animation is written and read back: palette, pixels, delays, transparency", tag{"gif"}, [] {
    const std::vector<GifByteType> bytes = encode();
    expect(fatal(bytes.size() > 13));
    expect(eq(std::string_view{reinterpret_cast<const char*>(bytes.data()), 6}, std::string_view{"GIF89a"}));
    expect(eq(bytes.back(), GifByteType{0x3b}));  // the trailer

    Buffer buffer{bytes, 0};
    int error = 0;
    GifFileType* gif = DGifOpen(&buffer, read_bytes, &error);
    expect(fatal(gif != nullptr));
    expect(fatal(eq(DGifSlurp(gif), GIF_OK)));
    expect(eq(gif->SWidth, width) && eq(gif->SHeight, height));
    expect(fatal(eq(gif->ImageCount, 2)));
    expect(fatal(gif->SColorMap != nullptr));
    expect(eq(gif->SColorMap->ColorCount, 4));
    expect(eq(gif->SColorMap->Colors[3].Blue, GifByteType{255}));
    for (int frame = 0; frame < 2; ++frame) {
        const SavedImage& image = gif->SavedImages[frame];
        bool same = true;
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x) same = same && image.RasterBits[y * width + x] == pixel(frame, x, y);
        expect(same);
        GraphicsControlBlock control{};
        expect(eq(DGifSavedExtensionToGCB(gif, frame, &control), GIF_OK));
        expect(eq(control.DelayTime, 10 + frame * 5));
        expect(eq(control.DisposalMode, DISPOSE_BACKGROUND));
        expect(eq(control.TransparentColor, frame == 1 ? 0 : NO_TRANSPARENT_COLOR));
    }
    expect(eq(DGifCloseFile(gif, &error), GIF_OK));
    // Deterministic: the same frames, the same bytes.
    expect(encode() == bytes);
}};

UTest test_not_a_gif{"a stream that is not a GIF is refused with D_GIF_ERR_NOT_GIF_FILE", tag{"gif"}, [] {
    Buffer buffer{{'P', 'N', 'G', '!', 0, 0, 0, 0, 0, 0, 0, 0, 0}, 0};
    int error = 0;
    GifFileType* gif = DGifOpen(&buffer, read_bytes, &error);
    expect(gif == nullptr);
    expect(eq(error, D_GIF_ERR_NOT_GIF_FILE));
    expect(!std::string_view{GifErrorString(error)}.empty());
}};

UTest test_helpers{"colour maps and the bit size", tag{"gif"}, [] {
    expect(eq(GifBitSize(2), 1) && eq(GifBitSize(3), 2) && eq(GifBitSize(256), 8));
    const GifColorType one[2] = {{1, 2, 3}, {4, 5, 6}};
    ColorMapObject* map = GifMakeMapObject(2, one);
    expect(fatal(map != nullptr));
    expect(eq(map->BitsPerPixel, 1));
    GifFreeMapObject(map);
    expect(GifMakeMapObject(3, nullptr) == nullptr);  // not a power of two
}};
