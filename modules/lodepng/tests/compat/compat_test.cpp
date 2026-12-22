#include <lodepng.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.lodepng encodes and decodes a 1x1 PNG", tag{"compat"}, [] {
    std::vector<unsigned char> px = {12, 34, 56, 255};
    std::vector<unsigned char> png;
    expect(eq(lodepng::encode(png, px, 1, 1), 0u));
    std::vector<unsigned char> out;
    unsigned w = 0, h = 0;
    expect(eq(lodepng::decode(out, w, h, png), 0u));
    expect(eq(w, 1u));
    expect(eq(h, 1u));
    expect(out == px);
}};
