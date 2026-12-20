// The mapped macros (the version and the character type, under mcpplibs::mwrap::pugixml::macros) and PUGIXML_TEXT
// from <mwrap/pugixml/macros.hpp>, included before the import.
#include <mwrap/pugixml/macros.hpp>
#include <string_view>
#include <type_traits>
import mcpplibs.mwrap.pugixml;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::pugixml::macros;

static_assert(macros::PUGIXML_VERSION == 1160);
static_assert(std::is_same_v<macros::PUGIXML_CHAR, char>);
static_assert(std::is_same_v<macros::PUGIXML_CHAR, pugi::char_t>);

UTest pugixml_macros{"the pugixml macros", tag{"macros"}, [] {
    pugi::xml_document document;
    expect(fatal(eq(document.load_string(PUGIXML_TEXT("<v n='3'/>")).status, pugi::status_ok)));
    expect(eq(document.child(PUGIXML_TEXT("v")).attribute(PUGIXML_TEXT("n")).as_int(), 3));
    expect(eq(std::string_view{PUGIXML_TEXT("x")}, std::string_view{"x"}));
}};
