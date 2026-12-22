#include <expat.h>

import std;
import mcpplibs.mwrap.expat;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <expat.h> and module name the same entities", tag{"mix"}, [] {
    XML_Expat_Version v = XML_ExpatVersionInfo();
    expect(eq(v.major, 2));
    expect(eq(v.minor, 7));
    expect(eq(v.micro, 1));
}};
