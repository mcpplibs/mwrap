// Animated WebP and the container through the modules, with the demux and
// mux features: WebPAnimEncoder (lossless and lossy frames, timestamps, the
// loop count and background), WebPAnimDecoder (full canvases with their
// timestamps, reset, every supported colour mode), WebPDemux (frames,
// features, chunks), WebPMux (ICC and EXIF chunks on a still image, an
// animation assembled frame by frame), the error paths; and the assembled
// animation's bytes, pinned like tests/determinism_test.cpp's.

import std;
import mcpplibs.mwrap.libwebp.demux;  // re-exports mcpplibs.mwrap.libwebp
import mcpplibs.mwrap.libwebp.mux;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

using namespace mcpplibs::mwrap::libwebp;  // the adapted static inline API
namespace macros = mcpplibs::mwrap::libwebp::macros;

namespace {

constexpr int W = 64, H = 48, Frames = 4;

// Frame f: a square moving over a gradient, opaque except a translucent band.
std::vector<std::uint8_t> frame(int f) {
    std::vector<std::uint8_t> rgba(static_cast<std::size_t>(W) * H * 4);
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            auto* p = &rgba[(static_cast<std::size_t>(y) * W + x) * 4];
            const bool square = x >= 8 + f * 10 && x < 24 + f * 10 && y >= 12 && y < 28;
            p[0] = static_cast<std::uint8_t>(square ? 250 : x * 4);
            p[1] = static_cast<std::uint8_t>(square ? 30 : y * 5);
            p[2] = static_cast<std::uint8_t>(square ? 60 : 128);
            p[3] = static_cast<std::uint8_t>(y >= 40 ? 128 : 255);
        }
    return rgba;
}

std::uint64_t fnv1a(std::span<const std::uint8_t> data) {
    std::uint64_t h = 0xcbf29ce484222325ull;
    for (const auto b : data) h = (h ^ b) * 0x100000001b3ull;
    return h;
}

std::vector<std::uint8_t> animate(bool lossless, float quality) {
    WebPAnimEncoderOptions options;
    if (!WebPAnimEncoderOptionsInit(&options)) return {};
    options.anim_params.loop_count = 3;
    options.anim_params.bgcolor = 0xffffffffu;  // opaque white (blue, green, red, alpha from the top byte)
    WebPAnimEncoder* encoder = WebPAnimEncoderNew(W, H, &options);
    if (!encoder) return {};
    WebPConfig config;
    if (!WebPConfigInit(&config)) return {};
    config.lossless = lossless;
    config.quality = quality;
    config.exact = 1;
    WebPPicture pic;
    if (!WebPPictureInit(&pic)) return {};
    pic.use_argb = 1;
    pic.width = W;
    pic.height = H;
    bool ok = true;
    for (int f = 0; f < Frames && ok; ++f) {
        const auto rgba = frame(f);
        ok = WebPPictureImportRGBA(&pic, rgba.data(), W * 4) && WebPAnimEncoderAdd(encoder, &pic, f * 100, &config);
    }
    WebPPictureFree(&pic);
    ok = ok && WebPAnimEncoderAdd(encoder, nullptr, Frames * 100, nullptr);  // the last frame's end
    WebPData out;
    WebPDataInit(&out);
    ok = ok && WebPAnimEncoderAssemble(encoder, &out);
    WebPAnimEncoderDelete(encoder);
    std::vector<std::uint8_t> file;
    if (ok) file.assign(out.bytes, out.bytes + out.size);
    WebPDataClear(&out);
    return file;
}

}  // namespace

UTest anim_versions{"versions", tag{"anim"}, [] {
    expect(eq(WebPGetDemuxVersion(), 0x010500));
    expect(eq(WebPGetMuxVersion(), 0x010500));
    expect(eq(macros::WEBP_DEMUX_ABI_VERSION, 0x0107));
    expect(eq(macros::WEBP_MUX_ABI_VERSION, 0x0109));
}};

UTest anim_lossless_round_trips_every_frame{"lossless round trips every frame", tag{"anim"}, [] {
    const auto file = animate(true, 75);
    expect(fatal(!(file.empty())));
    WebPBitstreamFeatures features;
    expect(fatal(eq(WebPGetFeatures(file.data(), file.size(), &features), VP8_STATUS_OK)));
    expect(features.has_animation);

    const WebPData data{file.data(), file.size()};
    WebPAnimDecoderOptions options;
    expect(fatal(WebPAnimDecoderOptionsInit(&options)));
    options.color_mode = MODE_RGBA;
    WebPAnimDecoder* decoder = WebPAnimDecoderNew(&data, &options);
    expect(fatal(ne(decoder, nullptr)));
    WebPAnimInfo info;
    expect(fatal(WebPAnimDecoderGetInfo(decoder, &info)));
    expect(eq(info.canvas_width, static_cast<std::uint32_t>(W)));
    expect(eq(info.canvas_height, static_cast<std::uint32_t>(H)));
    expect(eq(info.frame_count, static_cast<std::uint32_t>(Frames)));
    expect(eq(info.loop_count, 3u));

    for (int pass = 0; pass < 2; ++pass) {  // and again after a reset
        int f = 0;
        while (WebPAnimDecoderHasMoreFrames(decoder)) {
            std::uint8_t* canvas = nullptr;
            int timestamp = 0;
            expect(fatal(WebPAnimDecoderGetNext(decoder, &canvas, &timestamp)));
            expect(eq(timestamp, (f + 1) * 100));  // the frame's end
            const auto expected = frame(f);
            expect(std::equal(expected.begin(), expected.end(), canvas)) << "frame " << f;
            ++f;
        }
        expect(eq(f, Frames));
        WebPAnimDecoderReset(decoder);
    }
    const WebPDemuxer* demux = WebPAnimDecoderGetDemuxer(decoder);
    expect(eq(WebPDemuxGetI(demux, WEBP_FF_FRAME_COUNT), static_cast<std::uint32_t>(Frames)));
    WebPAnimDecoderDelete(decoder);
}};

UTest anim_lossy_close_and_every_colour_mode{"lossy close and every colour mode", tag{"anim"}, [] {
    const auto file = animate(false, 80);
    expect(fatal(!(file.empty())));
    const WebPData data{file.data(), file.size()};
    for (const auto mode : {MODE_RGBA, MODE_BGRA, MODE_rgbA, MODE_bgrA}) {
        WebPAnimDecoderOptions options;
        expect(fatal(WebPAnimDecoderOptionsInit(&options)));
        options.color_mode = mode;
        options.use_threads = 1;
        WebPAnimDecoder* decoder = WebPAnimDecoderNew(&data, &options);
        expect(fatal(ne(decoder, nullptr))) << mode;
        std::uint8_t* canvas = nullptr;
        int timestamp = 0;
        expect(fatal(WebPAnimDecoderGetNext(decoder, &canvas, &timestamp)));
        if (mode == MODE_RGBA) {
            const auto expected = frame(0);
            double error = 0;
            for (std::size_t i = 0; i < expected.size(); ++i) error += std::abs(int(expected[i]) - int(canvas[i]));
            expect(lt(error / double(expected.size()), 4.0));  // mean absolute error per channel
        }
        WebPAnimDecoderDelete(decoder);
    }
    // A colour mode the animation decoder does not support.
    WebPAnimDecoderOptions options;
    expect(fatal(WebPAnimDecoderOptionsInit(&options)));
    options.color_mode = MODE_RGB;
    expect(eq(WebPAnimDecoderNew(&data, &options), nullptr));
}};

UTest anim_demux_frames{"demux frames", tag{"anim"}, [] {
    const auto file = animate(true, 75);
    expect(fatal(!(file.empty())));
    const WebPData data{file.data(), file.size()};
    WebPDemuxer* demux = WebPDemux(&data);
    expect(fatal(ne(demux, nullptr)));
    expect(eq(WebPDemuxGetI(demux, WEBP_FF_CANVAS_WIDTH), static_cast<std::uint32_t>(W)));
    expect(eq(WebPDemuxGetI(demux, WEBP_FF_LOOP_COUNT), 3u));
    expect(WebPDemuxGetI(demux, WEBP_FF_FORMAT_FLAGS) & ANIMATION_FLAG);
    WebPIterator it;
    expect(fatal(WebPDemuxGetFrame(demux, 1, &it)));
    int frames = 0, total = 0;
    do {
        ++frames;
        total += it.duration;
        expect(it.complete);
        expect(gt(it.fragment.size, 0u));
    } while (WebPDemuxNextFrame(&it));
    WebPDemuxReleaseIterator(&it);
    expect(eq(frames, Frames));
    expect(eq(total, Frames * 100));
    WebPDemuxDelete(demux);

    // Partial data: the header parses, the frames are not all there yet.
    const WebPData half{file.data(), file.size() / 2};
    WebPDemuxState state;
    demux = WebPDemuxPartial(&half, &state);
    expect(fatal(ne(demux, nullptr)));
    expect(state == WEBP_DEMUX_PARSED_HEADER || state == WEBP_DEMUX_PARSING_HEADER);
    WebPDemuxDelete(demux);
}};

UTest mux_chunks_on_a_still_image{"chunks on a still image", tag{"mux"}, [] {
    const auto rgba = frame(0);
    std::uint8_t* still = nullptr;
    const std::size_t size = WebPEncodeLosslessRGBA(rgba.data(), W, H, W * 4, &still);
    expect(fatal(gt(size, 0u)));
    const WebPData image{still, size};
    WebPMux* mux = WebPMuxCreate(&image, 1);
    expect(fatal(ne(mux, nullptr)));
    WebPFree(still);

    using namespace std::literals;
    const std::string icc = "not really an ICC profile", exif = "Exif\0\0MM"s;
    const WebPData icc_data{reinterpret_cast<const std::uint8_t*>(icc.data()), icc.size()};
    const WebPData exif_data{reinterpret_cast<const std::uint8_t*>(exif.data()), exif.size()};
    expect(fatal(eq(WebPMuxSetChunk(mux, "ICCP", &icc_data, 1), WEBP_MUX_OK)));
    expect(fatal(eq(WebPMuxSetChunk(mux, "EXIF", &exif_data, 1), WEBP_MUX_OK)));
    WebPData assembled;
    WebPDataInit(&assembled);
    expect(fatal(eq(WebPMuxAssemble(mux, &assembled), WEBP_MUX_OK)));
    WebPMuxDelete(mux);

    // Read back through the demuxer, and the image still decodes.
    WebPDemuxer* demux = WebPDemux(&assembled);
    expect(fatal(ne(demux, nullptr)));
    WebPChunkIterator chunk;
    expect(fatal(WebPDemuxGetChunk(demux, "ICCP", 1, &chunk)));
    expect(eq(std::string_view(reinterpret_cast<const char*>(chunk.chunk.bytes), chunk.chunk.size), icc));
    WebPDemuxReleaseChunkIterator(&chunk);
    expect(!(WebPDemuxGetChunk(demux, "XMP ", 1, &chunk)));
    WebPDemuxDelete(demux);
    int width = 0, height = 0;
    std::uint8_t* pixels = WebPDecodeRGBA(assembled.bytes, assembled.size, &width, &height);
    expect(fatal(ne(pixels, nullptr)));
    expect(std::equal(rgba.begin(), rgba.end(), pixels));
    WebPFree(pixels);

    mux = WebPMuxCreate(&assembled, 0);
    expect(fatal(ne(mux, nullptr)));
    std::uint32_t flags = 0;  // from the VP8X chunk the assembly wrote
    expect(fatal(eq(WebPMuxGetFeatures(mux, &flags), WEBP_MUX_OK)));
    expect(flags & ICCP_FLAG);
    expect(flags & EXIF_FLAG);
    expect(flags & ALPHA_FLAG);
    WebPData got;
    expect(fatal(eq(WebPMuxGetChunk(mux, "EXIF", &got), WEBP_MUX_OK)));
    expect(eq(got.size, exif.size()));
    expect(eq(WebPMuxDeleteChunk(mux, "EXIF"), WEBP_MUX_OK));
    expect(eq(WebPMuxGetChunk(mux, "EXIF", &got), WEBP_MUX_NOT_FOUND));
    WebPMuxDelete(mux);
    WebPDataClear(&assembled);
}};

UTest mux_an_animation_frame_by_frame{"an animation frame by frame", tag{"mux"}, [] {
    WebPMux* mux = WebPMuxNew();
    expect(fatal(ne(mux, nullptr)));
    const WebPMuxAnimParams params{0xffffffffu, 0};
    expect(fatal(eq(WebPMuxSetAnimationParams(mux, &params), WEBP_MUX_OK)));
    std::vector<std::uint8_t*> stills;
    for (int f = 0; f < 2; ++f) {
        const auto rgba = frame(f);
        std::uint8_t* still = nullptr;
        const std::size_t size = WebPEncodeLosslessRGBA(rgba.data(), W, H, W * 4, &still);
        expect(fatal(gt(size, 0u)));
        stills.push_back(still);
        WebPMuxFrameInfo info{};
        info.bitstream = {still, size};
        info.duration = 250;
        info.id = WEBP_CHUNK_ANMF;
        info.dispose_method = WEBP_MUX_DISPOSE_NONE;
        info.blend_method = WEBP_MUX_NO_BLEND;
        expect(fatal(eq(WebPMuxPushFrame(mux, &info, 1), WEBP_MUX_OK)));
    }
    for (auto* still : stills) WebPFree(still);
    int frames = 0;
    expect(fatal(eq(WebPMuxNumChunks(mux, WEBP_CHUNK_ANMF, &frames), WEBP_MUX_OK)));
    expect(eq(frames, 2));
    WebPData out;
    WebPDataInit(&out);
    expect(fatal(eq(WebPMuxAssemble(mux, &out), WEBP_MUX_OK)));
    WebPMuxDelete(mux);
    WebPDemuxer* demux = WebPDemux(&out);
    expect(fatal(ne(demux, nullptr)));
    expect(eq(WebPDemuxGetI(demux, WEBP_FF_FRAME_COUNT), 2u));
    expect(eq(WebPDemuxGetI(demux, WEBP_FF_BACKGROUND_COLOR), 0xffffffffu));
    WebPDemuxDelete(demux);
    WebPDataClear(&out);
}};

UTest anim_errors{"errors", tag{"anim"}, [] {
    const std::array<std::uint8_t, 16> garbage{'R', 'I', 'F', 'F', 8, 0, 0, 0, 'W', 'E', 'B', 'P', 'V', 'P', '8', 'Q'};
    const WebPData data{garbage.data(), garbage.size()};
    expect(eq(WebPDemux(&data), nullptr));
    expect(eq(WebPAnimDecoderNew(&data, nullptr), nullptr));
    expect(eq(WebPMuxCreate(&data, 0), nullptr));

    WebPAnimEncoder* encoder = WebPAnimEncoderNew(W, H, nullptr);
    expect(fatal(ne(encoder, nullptr)));
    WebPPicture pic;
    expect(fatal(WebPPictureInit(&pic)));
    pic.width = W + 1;  // not the canvas
    pic.height = H;
    expect(fatal(WebPPictureAlloc(&pic)));
    expect(!(WebPAnimEncoderAdd(encoder, &pic, 0, nullptr)));
    expect(ne(std::string_view(WebPAnimEncoderGetError(encoder)), ""));
    WebPPictureFree(&pic);
    WebPAnimEncoderDelete(encoder);
}};

UTest anim_assembled_bytes_are_pinned{"assembled bytes are pinned", tag{"anim"}, [] {
    const auto lossless = animate(true, 75), lossy = animate(false, 75);
    expect(fatal(!(lossless.empty())));
    expect(fatal(!(lossy.empty())));
    std::println("animation lossless: {} bytes, fnv1a 0x{:016x}", lossless.size(), fnv1a(lossless));
    std::println("animation lossy q75: {} bytes, fnv1a 0x{:016x}", lossy.size(), fnv1a(lossy));
    expect(eq(animate(true, 75), lossless));
    expect(eq(fnv1a(lossless), 0x8acfc1377bc9e0c9ull)) << std::format("{:x}", fnv1a(lossless));
    expect(eq(fnv1a(lossy), 0x507c1a778261343cull)) << std::format("{:x}", fnv1a(lossy));
}};
