#include <lmdb.h>

import std;
import mcpplibs.mwrap.lmdb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <lmdb.h> and module name the same entities", tag{"mix"}, [] {
    int major = 0, minor = 0, patch = 0;
    const char* ver = mdb_version(&major, &minor, &patch);
    expect(ver != nullptr);
    expect(eq(major, 1));
    expect(eq(minor, 0));
    expect(eq(patch, 2));
}};
