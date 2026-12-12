// The block format, plain and high-compression: a round trip through the module.
#include <cstring>
#include <vector>

import mcpplibs.mwrap.lz4;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::lz4::macros;

UTest lz4_block_test{"the lz4 block", tag{"block"}, [] {
    std::vector<char> input(64 * 1024);
    for (std::size_t i = 0; i < input.size(); ++i) input[i] = static_cast<char>("mwrap lz4 "[i % 10]);
    const int size = static_cast<int>(input.size());

    std::vector<char> packed(LZ4_compressBound(size));
    expect(eq(static_cast<int>(packed.size()), macros::LZ4_COMPRESSBOUND(size)));
    const int fast = LZ4_compress_default(input.data(), packed.data(), size, static_cast<int>(packed.size()));
    expect(!(fast <= 0 || fast >= size / 10));
    std::vector<char> back(input.size());
    expect(eq(LZ4_decompress_safe(packed.data(), back.data(), fast, size), size));
    expect(eq(std::memcmp(back.data(), input.data(), input.size()), 0));

    const int high = LZ4_compress_HC(input.data(), packed.data(), size, static_cast<int>(packed.size()),
                                     macros::LZ4HC_CLEVEL_MAX);
    expect(!(high <= 0 || high > fast));
    expect(eq(LZ4_decompress_safe(packed.data(), back.data(), high, size), size));
    expect(eq(std::memcmp(back.data(), input.data(), input.size()), 0));

    expect(eq(LZ4_versionNumber(), macros::LZ4_VERSION_NUMBER));
    expect(eq(std::strcmp(LZ4_versionString(), macros::LZ4_VERSION_STRING), 0));
}};
