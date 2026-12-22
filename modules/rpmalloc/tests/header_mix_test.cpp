#include <rpmalloc.h>

import std;
import mcpplibs.mwrap.rpmalloc;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <rpmalloc.h> and module name the same entities", tag{"mix"}, [] {
    expect(eq(rpmalloc_initialize(nullptr), 0));
    void* p = rpmalloc(48);
    expect(p != nullptr);
    rpfree(p);
    rpmalloc_finalize();
}};
