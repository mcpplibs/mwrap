// mcpplibs.mwrap.msgpack_c.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::msgpack_c::macros (a named module cannot export a macro).
module;
#include <msgpack.h>
#include <msgpack/fbuffer.h>

namespace mwrap_msgpack_c_capture {
inline constexpr auto value_MSGPACK_SBUFFER_INIT_SIZE = (MSGPACK_SBUFFER_INIT_SIZE);
inline constexpr auto value_MSGPACK_UNPACKER_INIT_BUFFER_SIZE = (MSGPACK_UNPACKER_INIT_BUFFER_SIZE);
inline constexpr auto value_MSGPACK_UNPACKER_RESERVE_SIZE = (MSGPACK_UNPACKER_RESERVE_SIZE);
inline constexpr const char* value_MSGPACK_VERSION = (MSGPACK_VERSION);
inline constexpr auto value_MSGPACK_VERSION_MAJOR = (MSGPACK_VERSION_MAJOR);
inline constexpr auto value_MSGPACK_VERSION_MINOR = (MSGPACK_VERSION_MINOR);
inline constexpr auto value_MSGPACK_VERSION_REVISION = (MSGPACK_VERSION_REVISION);
inline constexpr auto value_MSGPACK_VREFBUFFER_CHUNK_SIZE = (MSGPACK_VREFBUFFER_CHUNK_SIZE);
inline constexpr auto value_MSGPACK_VREFBUFFER_REF_SIZE = (MSGPACK_VREFBUFFER_REF_SIZE);
inline constexpr auto value_MSGPACK_ZONE_ALIGN = (MSGPACK_ZONE_ALIGN);
inline constexpr auto value_MSGPACK_ZONE_CHUNK_SIZE = (MSGPACK_ZONE_CHUNK_SIZE);
}  // namespace mwrap_msgpack_c_capture

#undef MSGPACK_SBUFFER_INIT_SIZE
#undef MSGPACK_UNPACKER_INIT_BUFFER_SIZE
#undef MSGPACK_UNPACKER_RESERVE_SIZE
#undef MSGPACK_VERSION
#undef MSGPACK_VERSION_MAJOR
#undef MSGPACK_VERSION_MINOR
#undef MSGPACK_VERSION_REVISION
#undef MSGPACK_VREFBUFFER_CHUNK_SIZE
#undef MSGPACK_VREFBUFFER_REF_SIZE
#undef MSGPACK_ZONE_ALIGN
#undef MSGPACK_ZONE_CHUNK_SIZE

export module mcpplibs.mwrap.msgpack_c.macros;

export namespace mcpplibs::mwrap::msgpack_c::macros {
inline constexpr auto MSGPACK_SBUFFER_INIT_SIZE = mwrap_msgpack_c_capture::value_MSGPACK_SBUFFER_INIT_SIZE;
inline constexpr auto MSGPACK_UNPACKER_INIT_BUFFER_SIZE = mwrap_msgpack_c_capture::value_MSGPACK_UNPACKER_INIT_BUFFER_SIZE;
inline constexpr auto MSGPACK_UNPACKER_RESERVE_SIZE = mwrap_msgpack_c_capture::value_MSGPACK_UNPACKER_RESERVE_SIZE;
inline constexpr const char* MSGPACK_VERSION = mwrap_msgpack_c_capture::value_MSGPACK_VERSION;
inline constexpr auto MSGPACK_VERSION_MAJOR = mwrap_msgpack_c_capture::value_MSGPACK_VERSION_MAJOR;
inline constexpr auto MSGPACK_VERSION_MINOR = mwrap_msgpack_c_capture::value_MSGPACK_VERSION_MINOR;
inline constexpr auto MSGPACK_VERSION_REVISION = mwrap_msgpack_c_capture::value_MSGPACK_VERSION_REVISION;
inline constexpr auto MSGPACK_VREFBUFFER_CHUNK_SIZE = mwrap_msgpack_c_capture::value_MSGPACK_VREFBUFFER_CHUNK_SIZE;
inline constexpr auto MSGPACK_VREFBUFFER_REF_SIZE = mwrap_msgpack_c_capture::value_MSGPACK_VREFBUFFER_REF_SIZE;
inline constexpr auto MSGPACK_ZONE_ALIGN = mwrap_msgpack_c_capture::value_MSGPACK_ZONE_ALIGN;
inline constexpr auto MSGPACK_ZONE_CHUNK_SIZE = mwrap_msgpack_c_capture::value_MSGPACK_ZONE_CHUNK_SIZE;
}  // namespace mcpplibs::mwrap::msgpack_c::macros
