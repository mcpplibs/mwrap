#include <gumbo.h>

import std;
import mcpplibs.mwrap.gumbo;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <gumbo.h> and module name the same entities", tag{"mix"}, [] {
    GumboOutput* out = gumbo_parse("<p>mix</p>");
    expect(out != nullptr);
    expect(eq(out->root->v.element.tag, GUMBO_TAG_HTML));
    gumbo_destroy_output(&kGumboDefaultOptions, out);
}};
