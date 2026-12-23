#include <sndfile.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.libsndfile writes a WAV file and reads it back", tag{"compat"}, [] {
    const char* path = "mwrap-compat-test.wav";
    SF_INFO info{};
    info.samplerate = 8000;
    info.channels = 1;
    info.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;
    SNDFILE* file = sf_open(path, SFM_WRITE, &info);
    expect(fatal(file != nullptr));
    const short samples[4] = {0, 1000, -1000, 32767};
    expect(eq(sf_write_short(file, samples, 4), sf_count_t{4}));
    expect(eq(sf_close(file), 0));

    SF_INFO read{};
    file = sf_open(path, SFM_READ, &read);
    expect(fatal(file != nullptr));
    expect(eq(read.frames, sf_count_t{4}));
    short back[4]{};
    expect(eq(sf_read_short(file, back, 4), sf_count_t{4}));
    expect(std::ranges::equal(samples, back));
    sf_close(file);
    ::remove(path);
}};
