// mcpplibs.mwrap.pugixml.macros — the macros of <pugixml.hpp> that are values, under their original names in
// mcpplibs::mwrap::pugixml::macros (a named module cannot export a macro): the version, and the character type.
// PUGIXML_TEXT, a token paste, is in <mwrap/pugixml/macros.hpp>; the declaration spellings (PUGIXML_CLASS,
// PUGIXML_NOEXCEPT, ...) are skipped in surface.toml.
module;
#include <pugixml.hpp>

namespace mwrap_pugixml_capture {
inline constexpr auto value_PUGIXML_VERSION = (PUGIXML_VERSION);
using type_PUGIXML_CHAR = PUGIXML_CHAR;
}  // namespace mwrap_pugixml_capture

#undef PUGIXML_VERSION
#undef PUGIXML_CHAR

export module mcpplibs.mwrap.pugixml.macros;

export namespace mcpplibs::mwrap::pugixml::macros {
inline constexpr auto PUGIXML_VERSION = mwrap_pugixml_capture::value_PUGIXML_VERSION;
using PUGIXML_CHAR = mwrap_pugixml_capture::type_PUGIXML_CHAR;
}  // namespace mcpplibs::mwrap::pugixml::macros
