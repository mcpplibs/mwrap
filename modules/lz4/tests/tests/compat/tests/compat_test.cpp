// compat.lz4 through <lz4.h>: a block is compressed and restored.
#include <lz4.h>

#include <string>
#include <vector>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest lz4_block_round_trip{"a block is compressed and restored", tag{"compat"}, [] {
    const std::string text(4000, 'l');
    std::vector<char> packed(static_cast<std::size_t>(LZ4_compressBound(static_cast<int>(text.size()))));
    const int size = LZ4_compress_default(text.data(), packed.data(), static_cast<int>(text.size()), static_cast<int>(packed.size()));
    expect(fatal(gt(size, 0)));
    expect(lt(size, 100));
    std::string back(text.size(), '\0');
    expect(eq(LZ4_decompress_safe(packed.data(), back.data(), size, static_cast<int>(back.size())), static_cast<int>(text.size())));
    expect(eq(back, text));
}};
