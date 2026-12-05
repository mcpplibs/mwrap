// mcpplibs.mwrap.lz4.macros — the macros of <lz4.h>, <lz4hc.h> and <lz4frame.h> that are values
// or computations, under their original names in mcpplibs::mwrap::lz4::macros (a named module
// cannot export a macro). The two initializer macros are constants of their struct types, the
// two size macros constexpr functions. None has to stay a macro.
module;
#include <lz4.h>
#include <lz4hc.h>
#include <lz4frame.h>

namespace mwrap_lz4_capture {
inline constexpr auto value_LZ4F_BLOCK_CHECKSUM_SIZE = (LZ4F_BLOCK_CHECKSUM_SIZE);
inline constexpr auto value_LZ4F_BLOCK_HEADER_SIZE = (LZ4F_BLOCK_HEADER_SIZE);
inline constexpr auto value_LZ4F_CONTENT_CHECKSUM_SIZE = (LZ4F_CONTENT_CHECKSUM_SIZE);
inline constexpr auto value_LZ4F_HEADER_SIZE_MAX = (LZ4F_HEADER_SIZE_MAX);
inline constexpr auto value_LZ4F_HEADER_SIZE_MIN = (LZ4F_HEADER_SIZE_MIN);
inline constexpr LZ4F_frameInfo_t value_LZ4F_INIT_FRAMEINFO = LZ4F_INIT_FRAMEINFO;
inline constexpr LZ4F_preferences_t value_LZ4F_INIT_PREFERENCES = LZ4F_INIT_PREFERENCES;
inline constexpr auto value_LZ4F_MAGICNUMBER = (LZ4F_MAGICNUMBER);
inline constexpr auto value_LZ4F_MAGIC_SKIPPABLE_START = (LZ4F_MAGIC_SKIPPABLE_START);
inline constexpr auto value_LZ4F_MIN_SIZE_TO_KNOW_HEADER_LENGTH = (LZ4F_MIN_SIZE_TO_KNOW_HEADER_LENGTH);
inline constexpr auto value_LZ4F_VERSION = (LZ4F_VERSION);
inline constexpr auto value_LZ4HC_CLEVEL_DEFAULT = (LZ4HC_CLEVEL_DEFAULT);
inline constexpr auto value_LZ4HC_CLEVEL_MAX = (LZ4HC_CLEVEL_MAX);
inline constexpr auto value_LZ4HC_CLEVEL_MIN = (LZ4HC_CLEVEL_MIN);
inline constexpr auto value_LZ4HC_CLEVEL_OPT_MIN = (LZ4HC_CLEVEL_OPT_MIN);
inline constexpr auto value_LZ4HC_DICTIONARY_LOGSIZE = (LZ4HC_DICTIONARY_LOGSIZE);
inline constexpr auto value_LZ4HC_HASHTABLESIZE = (LZ4HC_HASHTABLESIZE);
inline constexpr auto value_LZ4HC_HASH_LOG = (LZ4HC_HASH_LOG);
inline constexpr auto value_LZ4HC_HASH_MASK = (LZ4HC_HASH_MASK);
inline constexpr auto value_LZ4HC_MAXD = (LZ4HC_MAXD);
inline constexpr auto value_LZ4HC_MAXD_MASK = (LZ4HC_MAXD_MASK);
inline constexpr auto value_LZ4_HASHLOG = (LZ4_HASHLOG);
inline constexpr auto value_LZ4_HASHTABLESIZE = (LZ4_HASHTABLESIZE);
inline constexpr auto value_LZ4_HASH_SIZE_U32 = (LZ4_HASH_SIZE_U32);
inline constexpr auto value_LZ4_MAX_INPUT_SIZE = (LZ4_MAX_INPUT_SIZE);
inline constexpr auto value_LZ4_MEMORY_USAGE = (LZ4_MEMORY_USAGE);
inline constexpr auto value_LZ4_MEMORY_USAGE_DEFAULT = (LZ4_MEMORY_USAGE_DEFAULT);
inline constexpr auto value_LZ4_MEMORY_USAGE_MAX = (LZ4_MEMORY_USAGE_MAX);
inline constexpr auto value_LZ4_MEMORY_USAGE_MIN = (LZ4_MEMORY_USAGE_MIN);
inline constexpr auto value_LZ4_STREAMDECODE_MINSIZE = (LZ4_STREAMDECODE_MINSIZE);
inline constexpr auto value_LZ4_STREAMHC_MINSIZE = (LZ4_STREAMHC_MINSIZE);
inline constexpr auto value_LZ4_STREAM_MINSIZE = (LZ4_STREAM_MINSIZE);
inline constexpr auto value_LZ4_VERSION_MAJOR = (LZ4_VERSION_MAJOR);
inline constexpr auto value_LZ4_VERSION_MINOR = (LZ4_VERSION_MINOR);
inline constexpr auto value_LZ4_VERSION_NUMBER = (LZ4_VERSION_NUMBER);
inline constexpr auto value_LZ4_VERSION_RELEASE = (LZ4_VERSION_RELEASE);
inline constexpr const char* value_LZ4_VERSION_STRING = LZ4_VERSION_STRING;
}  // namespace mwrap_lz4_capture

#undef LZ4F_BLOCK_CHECKSUM_SIZE
#undef LZ4F_BLOCK_HEADER_SIZE
#undef LZ4F_CONTENT_CHECKSUM_SIZE
#undef LZ4F_HEADER_SIZE_MAX
#undef LZ4F_HEADER_SIZE_MIN
#undef LZ4F_INIT_FRAMEINFO
#undef LZ4F_INIT_PREFERENCES
#undef LZ4F_MAGICNUMBER
#undef LZ4F_MAGIC_SKIPPABLE_START
#undef LZ4F_MIN_SIZE_TO_KNOW_HEADER_LENGTH
#undef LZ4F_VERSION
#undef LZ4HC_CLEVEL_DEFAULT
#undef LZ4HC_CLEVEL_MAX
#undef LZ4HC_CLEVEL_MIN
#undef LZ4HC_CLEVEL_OPT_MIN
#undef LZ4HC_DICTIONARY_LOGSIZE
#undef LZ4HC_HASHTABLESIZE
#undef LZ4HC_HASH_LOG
#undef LZ4HC_HASH_MASK
#undef LZ4HC_MAXD
#undef LZ4HC_MAXD_MASK
#undef LZ4_HASHLOG
#undef LZ4_HASHTABLESIZE
#undef LZ4_HASH_SIZE_U32
#undef LZ4_MAX_INPUT_SIZE
#undef LZ4_MEMORY_USAGE
#undef LZ4_MEMORY_USAGE_DEFAULT
#undef LZ4_MEMORY_USAGE_MAX
#undef LZ4_MEMORY_USAGE_MIN
#undef LZ4_STREAMDECODE_MINSIZE
#undef LZ4_STREAMHC_MINSIZE
#undef LZ4_STREAM_MINSIZE
#undef LZ4_VERSION_MAJOR
#undef LZ4_VERSION_MINOR
#undef LZ4_VERSION_NUMBER
#undef LZ4_VERSION_RELEASE
#undef LZ4_VERSION_STRING
#undef LZ4_COMPRESSBOUND
#undef LZ4_DECODER_RING_BUFFER_SIZE

export module mcpplibs.mwrap.lz4.macros;

export namespace mcpplibs::mwrap::lz4::macros {
inline constexpr auto LZ4F_BLOCK_CHECKSUM_SIZE = mwrap_lz4_capture::value_LZ4F_BLOCK_CHECKSUM_SIZE;
inline constexpr auto LZ4F_BLOCK_HEADER_SIZE = mwrap_lz4_capture::value_LZ4F_BLOCK_HEADER_SIZE;
inline constexpr auto LZ4F_CONTENT_CHECKSUM_SIZE = mwrap_lz4_capture::value_LZ4F_CONTENT_CHECKSUM_SIZE;
inline constexpr auto LZ4F_HEADER_SIZE_MAX = mwrap_lz4_capture::value_LZ4F_HEADER_SIZE_MAX;
inline constexpr auto LZ4F_HEADER_SIZE_MIN = mwrap_lz4_capture::value_LZ4F_HEADER_SIZE_MIN;
inline constexpr LZ4F_frameInfo_t LZ4F_INIT_FRAMEINFO = mwrap_lz4_capture::value_LZ4F_INIT_FRAMEINFO;
inline constexpr LZ4F_preferences_t LZ4F_INIT_PREFERENCES = mwrap_lz4_capture::value_LZ4F_INIT_PREFERENCES;
inline constexpr auto LZ4F_MAGICNUMBER = mwrap_lz4_capture::value_LZ4F_MAGICNUMBER;
inline constexpr auto LZ4F_MAGIC_SKIPPABLE_START = mwrap_lz4_capture::value_LZ4F_MAGIC_SKIPPABLE_START;
inline constexpr auto LZ4F_MIN_SIZE_TO_KNOW_HEADER_LENGTH = mwrap_lz4_capture::value_LZ4F_MIN_SIZE_TO_KNOW_HEADER_LENGTH;
inline constexpr auto LZ4F_VERSION = mwrap_lz4_capture::value_LZ4F_VERSION;
inline constexpr auto LZ4HC_CLEVEL_DEFAULT = mwrap_lz4_capture::value_LZ4HC_CLEVEL_DEFAULT;
inline constexpr auto LZ4HC_CLEVEL_MAX = mwrap_lz4_capture::value_LZ4HC_CLEVEL_MAX;
inline constexpr auto LZ4HC_CLEVEL_MIN = mwrap_lz4_capture::value_LZ4HC_CLEVEL_MIN;
inline constexpr auto LZ4HC_CLEVEL_OPT_MIN = mwrap_lz4_capture::value_LZ4HC_CLEVEL_OPT_MIN;
inline constexpr auto LZ4HC_DICTIONARY_LOGSIZE = mwrap_lz4_capture::value_LZ4HC_DICTIONARY_LOGSIZE;
inline constexpr auto LZ4HC_HASHTABLESIZE = mwrap_lz4_capture::value_LZ4HC_HASHTABLESIZE;
inline constexpr auto LZ4HC_HASH_LOG = mwrap_lz4_capture::value_LZ4HC_HASH_LOG;
inline constexpr auto LZ4HC_HASH_MASK = mwrap_lz4_capture::value_LZ4HC_HASH_MASK;
inline constexpr auto LZ4HC_MAXD = mwrap_lz4_capture::value_LZ4HC_MAXD;
inline constexpr auto LZ4HC_MAXD_MASK = mwrap_lz4_capture::value_LZ4HC_MAXD_MASK;
inline constexpr auto LZ4_HASHLOG = mwrap_lz4_capture::value_LZ4_HASHLOG;
inline constexpr auto LZ4_HASHTABLESIZE = mwrap_lz4_capture::value_LZ4_HASHTABLESIZE;
inline constexpr auto LZ4_HASH_SIZE_U32 = mwrap_lz4_capture::value_LZ4_HASH_SIZE_U32;
inline constexpr auto LZ4_MAX_INPUT_SIZE = mwrap_lz4_capture::value_LZ4_MAX_INPUT_SIZE;
inline constexpr auto LZ4_MEMORY_USAGE = mwrap_lz4_capture::value_LZ4_MEMORY_USAGE;
inline constexpr auto LZ4_MEMORY_USAGE_DEFAULT = mwrap_lz4_capture::value_LZ4_MEMORY_USAGE_DEFAULT;
inline constexpr auto LZ4_MEMORY_USAGE_MAX = mwrap_lz4_capture::value_LZ4_MEMORY_USAGE_MAX;
inline constexpr auto LZ4_MEMORY_USAGE_MIN = mwrap_lz4_capture::value_LZ4_MEMORY_USAGE_MIN;
inline constexpr auto LZ4_STREAMDECODE_MINSIZE = mwrap_lz4_capture::value_LZ4_STREAMDECODE_MINSIZE;
inline constexpr auto LZ4_STREAMHC_MINSIZE = mwrap_lz4_capture::value_LZ4_STREAMHC_MINSIZE;
inline constexpr auto LZ4_STREAM_MINSIZE = mwrap_lz4_capture::value_LZ4_STREAM_MINSIZE;
inline constexpr auto LZ4_VERSION_MAJOR = mwrap_lz4_capture::value_LZ4_VERSION_MAJOR;
inline constexpr auto LZ4_VERSION_MINOR = mwrap_lz4_capture::value_LZ4_VERSION_MINOR;
inline constexpr auto LZ4_VERSION_NUMBER = mwrap_lz4_capture::value_LZ4_VERSION_NUMBER;
inline constexpr auto LZ4_VERSION_RELEASE = mwrap_lz4_capture::value_LZ4_VERSION_RELEASE;
inline constexpr const char* LZ4_VERSION_STRING = mwrap_lz4_capture::value_LZ4_VERSION_STRING;

// The size macros as constexpr functions, usable where the macros are (array bounds,
// static_assert). Upstream's expressions, with the argument evaluated once.
constexpr int LZ4_COMPRESSBOUND(int isize) {
    return static_cast<unsigned>(isize) > static_cast<unsigned>(LZ4_MAX_INPUT_SIZE) ? 0 : isize + (isize / 255) + 16;
}
constexpr int LZ4_DECODER_RING_BUFFER_SIZE(int maxBlockSize) { return 65536 + 14 + maxBlockSize; }
}  // namespace mcpplibs::mwrap::lz4::macros
