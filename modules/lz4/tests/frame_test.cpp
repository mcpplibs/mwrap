// The frame format: compress with preferences built from the mapped initializer, decompress.
#include <cstring>
#include <vector>

import mcpplibs.mwrap.lz4;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::lz4::macros;

static_assert(macros::LZ4F_VERSION == 100);
static_assert(macros::LZ4F_MAGICNUMBER == 0x184D2204U);
static_assert(macros::LZ4_COMPRESSBOUND(0) == 16);
static_assert(macros::LZ4_COMPRESSBOUND(macros::LZ4_MAX_INPUT_SIZE + 1) == 0);
static_assert(macros::LZ4F_INIT_PREFERENCES.frameInfo.blockSizeID == LZ4F_max64KB);

UTest lz4_frame_test{"the lz4 frame", tag{"frame"}, [] {
    const char text[] = "a frame of text, a frame of text, a frame of text, a frame of text";
    LZ4F_preferences_t preferences = macros::LZ4F_INIT_PREFERENCES;
    preferences.frameInfo.contentChecksumFlag = LZ4F_contentChecksumEnabled;
    preferences.compressionLevel = macros::LZ4HC_CLEVEL_DEFAULT;

    std::vector<char> frame(LZ4F_compressFrameBound(sizeof text, &preferences));
    const std::size_t written = LZ4F_compressFrame(frame.data(), frame.size(), text, sizeof text, &preferences);
    expect(eq(LZ4F_isError(written), 0));

    LZ4F_dctx* context = nullptr;
    expect(eq(LZ4F_isError(LZ4F_createDecompressionContext(&context, macros::LZ4F_VERSION)), 0));
    char back[sizeof text] = {};
    std::size_t out = sizeof back, in = written;
    const std::size_t hint = LZ4F_decompress(context, back, &out, frame.data(), &in, nullptr);
    expect(!(hint != 0 || out != sizeof text || std::memcmp(back, text, sizeof text) != 0));
    LZ4F_freeDecompressionContext(context);
}};
