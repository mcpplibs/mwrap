// compat.zstd through <zstd.h>: a buffer is compressed and restored.
#include <zstd.h>

#include <string>
#include <vector>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest zstd_round_trip{"a buffer is compressed and restored", tag{"compat"}, [] {
    const std::string text(5000, 's');
    std::vector<char> packed(ZSTD_compressBound(text.size()));
    const std::size_t size = ZSTD_compress(packed.data(), packed.size(), text.data(), text.size(), 3);
    expect(fatal(!ZSTD_isError(size)));
    expect(lt(size, text.size() / 10));
    std::string back(text.size(), '\0');
    expect(eq(ZSTD_decompress(back.data(), back.size(), packed.data(), size), text.size()));
    expect(eq(back, text));
}};
