#include <gumbo.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.gumbo parses a minimal HTML document", tag{"compat"}, [] {
    GumboOutput* out = gumbo_parse("<div>hi</div>");
    expect(out != nullptr);
    expect(eq(out->root->v.element.tag, GUMBO_TAG_HTML));
    gumbo_destroy_output(&kGumboDefaultOptions, out);
}};
