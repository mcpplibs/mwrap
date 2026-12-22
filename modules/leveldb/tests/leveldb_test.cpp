import std;
import mcpplibs.mwrap.leveldb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest leveldb_cpp_and_c_api{"leveldb supports C++ DB/WriteBatch/Iterator and C bindings", tag{"leveldb"}, [] {
    expect(eq(leveldb::kMajorVersion, 1));
    expect(eq(leveldb::kMinorVersion, 23));
    expect(eq(leveldb_major_version(), 1));
    expect(eq(leveldb_minor_version(), 23));

    auto dir = std::filesystem::temp_directory_path() / "mwrap_leveldb_test";
    std::filesystem::remove_all(dir);

    leveldb::Options opts;
    opts.create_if_missing = true;
    leveldb::DB* db = nullptr;
    expect(leveldb::DB::Open(opts, dir.string(), &db).ok());
    expect(db != nullptr);

    leveldb::WriteBatch batch;
    batch.Put("k1", "v1");
    batch.Put("k2", "v2");
    expect(db->Write(leveldb::WriteOptions{}, &batch).ok());

    std::string val;
    expect(db->Get(leveldb::ReadOptions{}, "k1", &val).ok());
    expect(eq(val, std::string{"v1"}));

    std::unique_ptr<leveldb::Iterator> it(db->NewIterator(leveldb::ReadOptions{}));
    int count = 0;
    for (it->SeekToFirst(); it->Valid(); it->Next()) {
        ++count;
    }
    expect(it->status().ok());
    expect(eq(count, 2));
    it.reset();
    delete db;

    // Reopen through C API and verify persisted value
    char* err = nullptr;
    leveldb_options_t* copts = leveldb_options_create();
    leveldb_t* cdb = leveldb_open(copts, dir.string().c_str(), &err);
    expect(err == nullptr);
    expect(cdb != nullptr);
    leveldb_readoptions_t* ropts = leveldb_readoptions_create();
    std::size_t vlen = 0;
    char* cval = leveldb_get(cdb, ropts, "k2", 2, &vlen, &err);
    expect(err == nullptr);
    expect(eq(std::string_view{cval, vlen}, std::string_view{"v2"}));
    leveldb_free(cval);
    leveldb_readoptions_destroy(ropts);
    leveldb_close(cdb);
    leveldb_options_destroy(copts);

    std::filesystem::remove_all(dir);
}};
