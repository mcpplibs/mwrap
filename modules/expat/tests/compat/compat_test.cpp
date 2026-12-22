#include <expat.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.expat reports version 2.7.1", tag{"compat"}, [] {
    XML_Expat_Version v = XML_ExpatVersionInfo();
    expect(eq(v.major, 2));
    expect(eq(v.minor, 7));
    expect(eq(v.micro, 1));
}};
