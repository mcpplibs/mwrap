// compat.zlib through <zlib.h>: the library is built from its descriptor, and a stream goes round.
#include <zlib.h>

#include <cstring>
#include <string>
#include <vector>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest zlib_reports_its_version{"the library reports its version", tag{"compat"}, [] {
    expect(eq(std::string_view{zlibVersion()}.substr(0, 4), "1.3."));
}};

UTest zlib_round_trip{"a buffer is deflated and inflated again", tag{"compat"}, [] {
    const std::string text(2000, 'z');
    std::vector<Bytef> packed(compressBound(text.size()));
    uLongf packed_size = packed.size();
    expect(fatal(eq(compress(packed.data(), &packed_size, reinterpret_cast<const Bytef*>(text.data()), text.size()), Z_OK)));
    expect(lt(packed_size, text.size() / 10));
    std::string back(text.size(), '\0');
    uLongf back_size = back.size();
    expect(fatal(eq(uncompress(reinterpret_cast<Bytef*>(back.data()), &back_size, packed.data(), packed_size), Z_OK)));
    expect(eq(back, text));
}};
