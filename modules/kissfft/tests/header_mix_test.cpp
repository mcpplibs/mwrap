#include <kiss_fft.h>
#include <kiss_fftr.h>

import std;
import mcpplibs.mwrap.kissfft;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <kiss_fft.h> and module name the same entities", tag{"mix"}, [] {
    kiss_fft_cfg cfg = kiss_fft_alloc(4, 0, nullptr, nullptr);
    expect(cfg != nullptr);
    kiss_fft_free(cfg);
}};
