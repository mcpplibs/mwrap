// The zlib feature brings mcpplibs.mwrap.zlib, version 1.3.2: compress and inflate a buffer.
import mcpplibs.mwrap.zlib;

#include <cstring>

namespace macros = mcpplibs::mwrap::zlib::macros;

int main() {
    int failures = std::strncmp(zlibVersion(), "1.3.2", 5) != 0;
    const char text[] = "mwrap mwrap mwrap mwrap mwrap mwrap mwrap mwrap";
    unsigned char packed[128];
    uLongf packed_size = sizeof packed;
    failures += compress2(packed, &packed_size, reinterpret_cast<const Bytef*>(text), sizeof text,
                          macros::Z_BEST_COMPRESSION) != macros::Z_OK;
    char back[sizeof text];
    uLongf back_size = sizeof back;
    failures += uncompress(reinterpret_cast<Bytef*>(back), &back_size, packed, packed_size) != macros::Z_OK;
    failures += back_size != sizeof text || std::memcmp(back, text, sizeof text) != 0;
    return failures;
}
