#include <rpmalloc.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.rpmalloc allocates and frees a block", tag{"compat"}, [] {
    expect(eq(rpmalloc_initialize(nullptr), 0));
    void* p = rpmalloc(64);
    expect(p != nullptr);
    expect(rpmalloc_usable_size(p) >= 64);
    rpfree(p);
    rpmalloc_finalize();
}};
