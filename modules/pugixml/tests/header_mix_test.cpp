// A unit that includes <pugixml.hpp> and imports the module: every #include before the first import. The header's
// macros are active here, so PUGIXML_VERSION is the header's, and the mapped constant cannot be named by that name.
#include <pugixml.hpp>
#include <mwrap/pugixml/macros.hpp>
import mcpplibs.mwrap.pugixml;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest pugixml_header_mix{"the header and the module name the same entities", tag{"header-mix"}, [] {
    pugi::xml_document document;
    pugi::xml_node root = document.append_child(PUGIXML_TEXT("root"));
    root.text().set(42);
    expect(eq(document.first_child().text().as_int(), 42));
    expect(eq(PUGIXML_VERSION, 1160));
}};
