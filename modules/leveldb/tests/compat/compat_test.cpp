#include <leveldb/db.h>
#include <leveldb/c.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.leveldb opens a database and reads back a value", tag{"compat"}, [] {
    expect(eq(leveldb_major_version(), 1));
    auto dir = std::filesystem::temp_directory_path() / "mwrap_leveldb_compat_test";
    std::filesystem::remove_all(dir);
    leveldb::Options opts;
    opts.create_if_missing = true;
    leveldb::DB* db = nullptr;
    expect(leveldb::DB::Open(opts, dir.string(), &db).ok());
    expect(db->Put(leveldb::WriteOptions{}, "a", "b").ok());
    std::string val;
    expect(db->Get(leveldb::ReadOptions{}, "a", &val).ok());
    expect(eq(val, std::string{"b"}));
    delete db;
    std::filesystem::remove_all(dir);
}};
