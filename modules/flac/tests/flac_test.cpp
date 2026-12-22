import std;
import mcpplibs.mwrap.flac;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {
struct Buffer {
    std::vector<FLAC__byte> bytes;
    std::size_t read_pos = 0;
};

FLAC__StreamEncoderWriteStatus enc_write(const FLAC__StreamEncoder*, const FLAC__byte buffer[],
                                         std::size_t bytes, std::uint32_t, std::uint32_t, void* client_data) {
    auto* buf = static_cast<Buffer*>(client_data);
    buf->bytes.insert(buf->bytes.end(), buffer, buffer + bytes);
    return FLAC__STREAM_ENCODER_WRITE_STATUS_OK;
}

FLAC__StreamDecoderReadStatus dec_read(const FLAC__StreamDecoder*, FLAC__byte buffer[],
                                       std::size_t* bytes, void* client_data) {
    auto* buf = static_cast<Buffer*>(client_data);
    if (buf->read_pos >= buf->bytes.size()) {
        *bytes = 0;
        return FLAC__STREAM_DECODER_READ_STATUS_END_OF_STREAM;
    }
    const std::size_t avail = buf->bytes.size() - buf->read_pos;
    const std::size_t n = std::min(*bytes, avail);
    std::memcpy(buffer, buf->bytes.data() + buf->read_pos, n);
    buf->read_pos += n;
    *bytes = n;
    return FLAC__STREAM_DECODER_READ_STATUS_CONTINUE;
}

struct Decoded {
    Buffer* buf = nullptr;
    std::vector<FLAC__int32> samples;
};

FLAC__StreamDecoderReadStatus dec_read_wrap(const FLAC__StreamDecoder* d, FLAC__byte buffer[],
                                            std::size_t* bytes, void* client_data) {
    return dec_read(d, buffer, bytes, static_cast<Decoded*>(client_data)->buf);
}

FLAC__StreamDecoderWriteStatus dec_write(const FLAC__StreamDecoder*, const FLAC__Frame* frame,
                                         const FLAC__int32* const buffer[], void* client_data) {
    auto* dec = static_cast<Decoded*>(client_data);
    for (std::uint32_t i = 0; i < frame->header.blocksize; ++i) {
        dec->samples.push_back(buffer[0][i]);
    }
    return FLAC__STREAM_DECODER_WRITE_STATUS_CONTINUE;
}

void dec_error(const FLAC__StreamDecoder*, FLAC__StreamDecoderErrorStatus, void*) {}
}  // namespace

UTest flac_encode_decode_roundtrip{"libFLAC encodes and decodes lossless mono PCM in memory", tag{"flac"}, [] {
    using namespace mcpplibs::mwrap::flac::macros;
    expect(eq(FLAC_API_VERSION_CURRENT, 14));
    expect(eq(std::string_view{FLAC__VERSION_STRING}, std::string_view{"1.5.0"}));

    std::vector<FLAC__int32> pcm(256);
    for (std::size_t i = 0; i < pcm.size(); ++i) {
        pcm[i] = static_cast<FLAC__int32>(std::sin(static_cast<double>(i) * 0.1) * 10000.0);
    }

    Buffer buf;
    FLAC__StreamEncoder* enc = FLAC__stream_encoder_new();
    expect(enc != nullptr);
    expect(FLAC__stream_encoder_set_channels(enc, 1) != 0);
    expect(FLAC__stream_encoder_set_bits_per_sample(enc, 16) != 0);
    expect(FLAC__stream_encoder_set_sample_rate(enc, 44100) != 0);
    expect(FLAC__stream_encoder_set_total_samples_estimate(enc, pcm.size()) != 0);
    expect(eq(FLAC__stream_encoder_init_stream(enc, enc_write, nullptr, nullptr, nullptr, &buf),
              FLAC__STREAM_ENCODER_INIT_STATUS_OK));
    expect(FLAC__stream_encoder_process_interleaved(enc, pcm.data(), static_cast<std::uint32_t>(pcm.size())) != 0);
    expect(FLAC__stream_encoder_finish(enc) != 0);
    FLAC__stream_encoder_delete(enc);
    expect(buf.bytes.size() > 0);

    Decoded dec{&buf, {}};
    FLAC__StreamDecoder* d = FLAC__stream_decoder_new();
    expect(d != nullptr);
    expect(eq(FLAC__stream_decoder_init_stream(d, dec_read_wrap, nullptr, nullptr, nullptr, nullptr,
                                               dec_write, nullptr, dec_error, &dec),
              FLAC__STREAM_DECODER_INIT_STATUS_OK));
    expect(FLAC__stream_decoder_process_until_end_of_stream(d) != 0);
    expect(FLAC__stream_decoder_finish(d) != 0);
    FLAC__stream_decoder_delete(d);

    expect(eq(dec.samples.size(), pcm.size()));
    for (std::size_t i = 0; i < pcm.size(); ++i) {
        expect(eq(dec.samples[i], pcm[i]));
    }
}};
