#include <rapidcsv.h>

import std;
import mcpplibs.mwrap.rapidcsv;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <rapidcsv.h> and module name the same rapidcsv entities", tag{"header mix"}, [] {
    std::istringstream in{"k,v\nx,42\n"};
    rapidcsv::Document doc{in};
    expect(eq(doc.GetCell<int>("v", 0), 42));
}};
