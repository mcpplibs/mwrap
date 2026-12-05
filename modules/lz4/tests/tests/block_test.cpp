// The block format, plain and high-compression: a round trip through the module.
#include <cstring>
#include <vector>

import mcpplibs.mwrap.lz4;

namespace macros = mcpplibs::mwrap::lz4::macros;

int main() {
    int failures = 0;
    std::vector<char> input(64 * 1024);
    for (std::size_t i = 0; i < input.size(); ++i) input[i] = static_cast<char>("mwrap lz4 "[i % 10]);
    const int size = static_cast<int>(input.size());

    std::vector<char> packed(LZ4_compressBound(size));
    failures += static_cast<int>(packed.size()) != macros::LZ4_COMPRESSBOUND(size);
    const int fast = LZ4_compress_default(input.data(), packed.data(), size, static_cast<int>(packed.size()));
    failures += fast <= 0 || fast >= size / 10;
    std::vector<char> back(input.size());
    failures += LZ4_decompress_safe(packed.data(), back.data(), fast, size) != size;
    failures += std::memcmp(back.data(), input.data(), input.size()) != 0;

    const int high = LZ4_compress_HC(input.data(), packed.data(), size, static_cast<int>(packed.size()),
                                     macros::LZ4HC_CLEVEL_MAX);
    failures += high <= 0 || high > fast;
    failures += LZ4_decompress_safe(packed.data(), back.data(), high, size) != size;
    failures += std::memcmp(back.data(), input.data(), input.size()) != 0;

    failures += LZ4_versionNumber() != macros::LZ4_VERSION_NUMBER;
    failures += std::strcmp(LZ4_versionString(), macros::LZ4_VERSION_STRING) != 0;
    return failures;
}
