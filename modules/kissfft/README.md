# kissfft

[kissfft](https://github.com/mborgerding/kissfft) 131.2.0, built in: compact BSD-licensed Fast Fourier Transform
library for 1D complex, 1D real, N-D complex, N-D real, and cached transforms (`float` scalar mode, BSD-3-Clause).
Upstream record: [upstreams/kissfft](../../upstreams/kissfft/upstream.toml).

| Feature | Modules |
|---|---|
| `kissfft` | `import mcpplibs.mwrap.kissfft;`: `<kiss_fft.h>`, `<kiss_fftr.h>`, `<kiss_fftnd.h>`, `<kiss_fftndr.h>`, `<kfc.h>`, re-exporting `mcpplibs.mwrap.kissfft.macros` |

`kiss_fft_scalar`, `kiss_fft_free`, `kiss_fftr_free`, `kiss_fftndr_free`, `KISS_FFT_ALIGN_SIZE_UP`, and
`kiss_fftr_next_fast_size_real` live as C++23 entities in `mcpplibs::mwrap::kissfft::macros` (no `macros.hpp` is
needed).

```cpp
import std;
import mcpplibs.mwrap.kissfft;

int main() {
    using mcpplibs::mwrap::kissfft::macros::kiss_fft_free;
    constexpr int N = 4;
    kiss_fft_cfg cfg = kiss_fft_alloc(N, 0, nullptr, nullptr);
    kiss_fft_cpx in[N] = {{1, 0}, {0, 0}, {0, 0}, {0, 0}};
    kiss_fft_cpx out[N]{};
    kiss_fft(cfg, in, out);
    std::println("bin0 = ({}, {})", out[0].r, out[0].i);
    kiss_fft_free(cfg);
}
```

## What to know

- **Allocator/visibility macros skipped.** `KISS_FFT_API`, `KISS_FFT_ALIGN_CHECK`, `KISS_FFT_MALLOC`, and
  `KISS_FFT_FREE` are skipped in [surface.toml](surface.toml); use `kiss_fft_free` from `.macros`.
- **Compat header test.** `compat.kissfft` is authored in this repository (plain upstream URL, not yet in
  `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<kiss_fft.h>` before `import mcpplibs.mwrap.kissfft;`
  names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py kissfft`): 1D complex round-trip, 1D real (`kiss_fftr`)
round-trip, 2D (`kiss_fftnd`), `kfc_fft` cache, `kiss_fft_next_fast_size`, `tests/compat/`, macros, header mix,
and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/kissfft](../../templates/kissfft).
