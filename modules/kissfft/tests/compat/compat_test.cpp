#include <kiss_fft.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.kissfft runs impulse FFT", tag{"compat"}, [] {
    constexpr int N = 4;
    kiss_fft_cfg cfg = kiss_fft_alloc(N, 0, nullptr, nullptr);
    expect(cfg != nullptr);
    kiss_fft_cpx in[N] = {{1, 0}, {0, 0}, {0, 0}, {0, 0}};
    kiss_fft_cpx out[N]{};
    kiss_fft(cfg, in, out);
    for (int i = 0; i < N; ++i) {
        expect(near(out[i].r, 1.0f, 1e-5f));
        expect(near(out[i].i, 0.0f, 1e-5f));
    }
    kiss_fft_free(cfg);
}};
