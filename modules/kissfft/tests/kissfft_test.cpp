import std;
import mcpplibs.mwrap.kissfft;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::kissfft::macros;

UTest fft_1d_roundtrip{"1D complex FFT and inverse FFT round-trip", tag{"fft"}, [] {
    constexpr int N = 8;
    kiss_fft_cfg fwd = kiss_fft_alloc(N, 0, nullptr, nullptr);
    kiss_fft_cfg inv = kiss_fft_alloc(N, 1, nullptr, nullptr);
    expect(fwd != nullptr && inv != nullptr);

    std::array<kiss_fft_cpx, N> in{};
    std::array<kiss_fft_cpx, N> freq{};
    std::array<kiss_fft_cpx, N> out{};
    for (int i = 0; i < N; ++i) {
        in[i] = {static_cast<float>(i + 1), static_cast<float>(-i)};
    }
    kiss_fft(fwd, in.data(), freq.data());
    kiss_fft(inv, freq.data(), out.data());
    for (int i = 0; i < N; ++i) {
        expect(near(out[i].r / N, in[i].r, 1e-4f));
        expect(near(out[i].i / N, in[i].i, 1e-4f));
    }
    kiss_fft_free(fwd);
    kiss_fft_free(inv);
}};

UTest fftr_real_roundtrip{"1D real FFT (kiss_fftr) round-trip", tag{"fftr"}, [] {
    constexpr int N = 16;
    kiss_fftr_cfg fwd = kiss_fftr_alloc(N, 0, nullptr, nullptr);
    kiss_fftr_cfg inv = kiss_fftr_alloc(N, 1, nullptr, nullptr);
    expect(fwd != nullptr && inv != nullptr);

    std::array<float, N> time{};
    for (int i = 0; i < N; ++i) {
        time[i] = std::sin(2.0f * 3.14159265f * i / N);
    }
    std::array<kiss_fft_cpx, N / 2 + 1> spec{};
    std::array<float, N> back{};
    kiss_fftr(fwd, time.data(), spec.data());
    kiss_fftri(inv, spec.data(), back.data());
    for (int i = 0; i < N; ++i) {
        expect(near(back[i] / N, time[i], 1e-4f));
    }
    kiss_fftr_free(fwd);
    kiss_fftr_free(inv);
}};

UTest fftnd_and_kfc{"2D FFT (kiss_fftnd), kfc cache, and next_fast_size", tag{"nd"}, [] {
    expect(eq(kiss_fft_next_fast_size(13), 15));
    expect(eq(kiss_fftr_next_fast_size_real(13), 16));

    int dims[2] = {4, 4};
    kiss_fftnd_cfg nd = kiss_fftnd_alloc(dims, 2, 0, nullptr, nullptr);
    expect(nd != nullptr);
    std::array<kiss_fft_cpx, 16> in{};
    std::array<kiss_fft_cpx, 16> out{};
    in[0] = {1.0f, 0.0f};
    kiss_fftnd(nd, in.data(), out.data());
    expect(near(out[15].r, 1.0f, 1e-5f));
    kiss_fft_free(nd);

    std::array<kiss_fft_cpx, 4> k_in{{{1, 0}, {0, 0}, {0, 0}, {0, 0}}};
    std::array<kiss_fft_cpx, 4> k_out{};
    kfc_fft(4, k_in.data(), k_out.data());
    expect(near(k_out[3].r, 1.0f, 1e-5f));
    kfc_cleanup();
    kiss_fft_cleanup();
}};
