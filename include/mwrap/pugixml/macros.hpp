// <mwrap/pugixml/macros.hpp> — the macro of <pugixml.hpp> that has to stay a macro, for a unit that imports
// mcpplibs.mwrap.pugixml. Include it before the first import.
//
// PUGIXML_TEXT pastes the `L` of a wide literal in front of its argument when PUGIXML_WCHAR_MODE is defined, and
// is its argument otherwise: a token paste, so it stays a macro. It is upstream's definition, unchanged (an
// identical redefinition, so a unit may include <pugixml.hpp> as well).
#ifndef MWRAP_PUGIXML_MACROS_HPP
#define MWRAP_PUGIXML_MACROS_HPP

#ifdef PUGIXML_WCHAR_MODE
#	define PUGIXML_TEXT(t) L ## t
#else
#	define PUGIXML_TEXT(t) t
#endif

#endif
