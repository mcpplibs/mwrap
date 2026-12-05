// The zstd feature brings mcpplibs.mwrap.zstd, version 1.5.7: a one-shot round trip.
import mcpplibs.mwrap.zstd;

#include <cstring>
#include <vector>

int main() {
    int failures = ZSTD_versionNumber() != 10507;
    const char text[] = "mwrap zstd mwrap zstd mwrap zstd mwrap zstd mwrap zstd";
    std::vector<char> packed(ZSTD_compressBound(sizeof text));
    const std::size_t size = ZSTD_compress(packed.data(), packed.size(), text, sizeof text, 19);
    failures += ZSTD_isError(size) != 0;
    char back[sizeof text];
    failures += ZSTD_decompress(back, sizeof back, packed.data(), size) != sizeof text;
    failures += std::memcmp(back, text, sizeof text) != 0;
    return failures;
}
