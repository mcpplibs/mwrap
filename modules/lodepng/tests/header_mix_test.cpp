#include <lodepng.h>

import std;
import mcpplibs.mwrap.lodepng;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <lodepng.h> and module name the same entities", tag{"mix"}, [] {
    std::vector<unsigned char> px = {255, 255, 255, 255};
    std::vector<unsigned char> png;
    expect(eq(lodepng::encode(png, px, 1, 1), 0u));
    expect(png.size() > 8);
}};
