#include <qoi.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.qoi encodes and decodes a 1x1 pixel", tag{"compat"}, [] {
    const unsigned char px[4] = {10, 20, 30, 255};
    qoi_desc desc{1, 1, 4, QOI_SRGB};
    int len = 0;
    void* enc = qoi_encode(px, &desc, &len);
    expect(enc != nullptr && len > 0);
    qoi_desc out_desc{};
    auto* dec = static_cast<unsigned char*>(qoi_decode(enc, len, &out_desc, 4));
    expect(dec != nullptr);
    expect(eq(out_desc.width, 1u));
    expect(eq(dec[0], static_cast<unsigned char>(10)));
    std::free(dec);
    std::free(enc);
}};
