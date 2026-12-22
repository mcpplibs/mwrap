// mcpplibs.mwrap.expat.macros — portable value constants and helper aliases of <expat.h>,
// under their original names in mcpplibs::mwrap::expat::macros (no macros.hpp needed).
module;
#include <expat.h>

namespace mwrap_expat_capture {
inline constexpr auto value_XML_FALSE = (XML_FALSE);
inline constexpr auto value_XML_MAJOR_VERSION = (XML_MAJOR_VERSION);
inline constexpr auto value_XML_MICRO_VERSION = (XML_MICRO_VERSION);
inline constexpr auto value_XML_MINOR_VERSION = (XML_MINOR_VERSION);
inline constexpr auto value_XML_TRUE = (XML_TRUE);
}  // namespace mwrap_expat_capture

#undef XML_FALSE
#undef XML_GetErrorByteIndex
#undef XML_GetErrorColumnNumber
#undef XML_GetErrorLineNumber
#undef XML_GetUserData
#undef XML_MAJOR_VERSION
#undef XML_MICRO_VERSION
#undef XML_MINOR_VERSION
#undef XML_TRUE

export module mcpplibs.mwrap.expat.macros;

export namespace mcpplibs::mwrap::expat::macros {
inline constexpr auto XML_FALSE = mwrap_expat_capture::value_XML_FALSE;
inline constexpr auto XML_MAJOR_VERSION = mwrap_expat_capture::value_XML_MAJOR_VERSION;
inline constexpr auto XML_MICRO_VERSION = mwrap_expat_capture::value_XML_MICRO_VERSION;
inline constexpr auto XML_MINOR_VERSION = mwrap_expat_capture::value_XML_MINOR_VERSION;
inline constexpr auto XML_TRUE = mwrap_expat_capture::value_XML_TRUE;

inline XML_Index XML_GetErrorByteIndex(XML_Parser parser) {
    return ::XML_GetCurrentByteIndex(parser);
}

inline XML_Size XML_GetErrorColumnNumber(XML_Parser parser) {
    return ::XML_GetCurrentColumnNumber(parser);
}

inline XML_Size XML_GetErrorLineNumber(XML_Parser parser) {
    return ::XML_GetCurrentLineNumber(parser);
}

inline void *XML_GetUserData(XML_Parser parser) {
    return *reinterpret_cast<void **>(parser);
}
}  // namespace mcpplibs::mwrap::expat::macros
