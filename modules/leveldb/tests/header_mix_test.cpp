#include <leveldb/db.h>
#include <leveldb/c.h>

import std;
import mcpplibs.mwrap.leveldb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <leveldb/db.h>/<leveldb/c.h> and module name the same entities", tag{"mix"}, [] {
    expect(eq(leveldb::kMajorVersion, 1));
    expect(eq(leveldb_minor_version(), 23));
    leveldb::Slice s("mix");
    expect(eq(s.size(), std::size_t{3}));
}};
