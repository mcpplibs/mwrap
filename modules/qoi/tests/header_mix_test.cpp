#include <qoi.h>

import std;
import mcpplibs.mwrap.qoi;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <qoi.h> and module name the same entities", tag{"mix"}, [] {
    const unsigned char px[4] = {1, 2, 3, 255};
    qoi_desc d{1, 1, 4, QOI_LINEAR};
    int len = 0;
    void* buf = qoi_encode(px, &d, &len);
    expect(buf != nullptr && len > 0);
    std::free(buf);
}};
