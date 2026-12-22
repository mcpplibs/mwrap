#include <lmdb.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.lmdb reports version 1.0.2", tag{"compat"}, [] {
    int major = 0, minor = 0, patch = 0;
    const char* v = mdb_version(&major, &minor, &patch);
    expect(v != nullptr);
    expect(eq(major, 1));
    expect(eq(minor, 0));
    expect(eq(patch, 2));
}};
