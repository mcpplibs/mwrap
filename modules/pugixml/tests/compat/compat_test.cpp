// compat.pugixml through its headers: the parser is linked and called.
#include <pugixml.hpp>

#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest pugixml_compat_linked{"the library is linked", tag{"compat"}, [] {
    pugi::xml_document document;
    expect(fatal(eq(document.load_string("<a><b x='1'/><b x='2'/></a>").status, pugi::status_ok)));
    expect(eq(document.select_nodes("/a/b").size(), static_cast<std::size_t>(2)));
    expect(eq(std::string_view{document.child("a").last_child().attribute("x").value()}, std::string_view{"2"}));
    expect(eq(PUGIXML_VERSION, 1160));
}};
