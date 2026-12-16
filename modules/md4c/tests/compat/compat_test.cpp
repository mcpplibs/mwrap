// compat.md4c through its headers, with the html feature: the parser and md4c-html are linked and called.
#include <md4c-html.h>

#include <string>
#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest parser_and_html{"the parser and renderer are linked", tag{"compat"}, [] {
    std::string out;
    const std::string_view md = "# Hi\n";
    const int rc = md_html(md.data(), static_cast<unsigned>(md.size()),
                           [](const MD_CHAR* s, MD_SIZE n, void* user) { static_cast<std::string*>(user)->append(s, n); },
                           &out, MD_DIALECT_COMMONMARK, 0);
    expect(eq(rc, 0));
    expect(eq(out, std::string{"<h1>Hi</h1>\n"}));
}};
