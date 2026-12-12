// stb_vorbis through the module: tests/data/tone.ogg is decoded (tests/data/README.md says what it is).
import std;
import mcpplibs.mwrap.stb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

using Bytes = std::vector<unsigned char>;

Bytes tone() {
    const auto path = std::filesystem::path(std::source_location::current().file_name()).parent_path() / "data" / "tone.ogg";
    std::ifstream in(path, std::ios::binary);
    return Bytes(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

int zero_crossings(const short* s, int n) {
    int count = 0;
    for (int i = 1; i < n; ++i) count += (s[i - 1] < 0) != (s[i] < 0);
    return count;
}

}  // namespace

UTest stream_info{"a stream says its channels, rate and length", tag{"vorbis"}, [] {
    const auto file = tone();
    expect(fatal(gt(file.size(), 1000u)));
    int error = -1;
    stb_vorbis* v = stb_vorbis_open_memory(file.data(), static_cast<int>(file.size()), &error, nullptr);
    expect(fatal(ne(v, nullptr)));
    expect(eq(error, VORBIS__no_error));
    const stb_vorbis_info info = stb_vorbis_get_info(v);
    expect(eq(info.channels, 1));
    expect(eq(info.sample_rate, 16000u));
    expect(eq(stb_vorbis_stream_length_in_samples(v), 4000u));
    expect(near(stb_vorbis_stream_length_in_seconds(v), 0.25f, 1e-6f));
    stb_vorbis_close(v);
}};

UTest whole_decode{"a whole stream is decoded to the tone it holds", tag{"vorbis"}, [] {
    const auto file = tone();
    int channels = 0, rate = 0;
    short* samples = nullptr;
    const int count = stb_vorbis_decode_memory(file.data(), static_cast<int>(file.size()), &channels, &rate, &samples);
    expect(fatal(eq(count, 4000)));
    expect(eq(channels, 1));
    expect(eq(rate, 16000));
    // 440 Hz for a quarter of a second: 110 cycles, so about 220 sign changes; and it is loud, not silence.
    const int crossings = zero_crossings(samples, count);
    expect(ge(crossings, 215));
    expect(le(crossings, 224));
    const int peak = std::abs(*std::max_element(samples, samples + count, [](short a, short b) { return std::abs(a) < std::abs(b); }));
    expect(gt(peak, 3000));
    std::free(samples);  // stb_vorbis allocates with malloc
}};

UTest frames_and_seek{"frames are read in turn, and a seek lands where it says", tag{"vorbis"}, [] {
    const auto file = tone();
    stb_vorbis* v = stb_vorbis_open_memory(file.data(), static_cast<int>(file.size()), nullptr, nullptr);
    expect(fatal(ne(v, nullptr)));
    std::vector<float> pcm(4096);
    int total = 0;
    for (;;) {
        const int got = stb_vorbis_get_samples_float_interleaved(v, 1, pcm.data(), static_cast<int>(pcm.size()));
        if (got == 0) break;
        total += got;
    }
    expect(eq(total, 4000));
    expect(eq(stb_vorbis_get_sample_offset(v), 4000));
    // stb_vorbis_seek is to the sample: what is left to read is the rest of the stream, whichever frame it fell in.
    expect(ne(stb_vorbis_seek(v, 1500), 0));
    int rest = 0;
    for (;;) {
        const int got = stb_vorbis_get_samples_float_interleaved(v, 1, pcm.data(), static_cast<int>(pcm.size()));
        if (got == 0) break;
        rest += got;
    }
    expect(eq(rest, 2500));
    stb_vorbis_seek_start(v);
    expect(eq(stb_vorbis_get_sample_offset(v), 0));
    stb_vorbis_close(v);
}};

UTest not_vorbis{"bytes that are no stream are refused with an error", tag{"vorbis"}, [] {
    const Bytes junk(100, 0);
    int error = 0;
    expect(eq(stb_vorbis_open_memory(junk.data(), static_cast<int>(junk.size()), &error, nullptr), nullptr));
    expect(eq(error, VORBIS_missing_capture_pattern));
}};
