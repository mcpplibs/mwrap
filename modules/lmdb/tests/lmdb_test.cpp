import std;
import mcpplibs.mwrap.lmdb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::lmdb::macros;

UTest lmdb_version_and_errors{"mdb_version and mdb_strerror return expected metadata", tag{"meta"}, [] {
    int major = 0, minor = 0, patch = 0;
    const char* ver = mdb_version(&major, &minor, &patch);
    expect(ver != nullptr);
    expect(eq(major, MDB_VERSION_MAJOR));
    expect(eq(minor, MDB_VERSION_MINOR));
    expect(eq(patch, MDB_VERSION_PATCH));
    expect(std::string_view{mdb_strerror(MDB_NOTFOUND)}.find("No matching key/data pair found") != std::string_view::npos);
    expect(std::string_view{mdb_strerror(MDB_SUCCESS)}.find("Success") != std::string_view::npos);
}};

UTest lmdb_crud_and_cursor{"put, get, overwrite, delete and cursor iteration in a temp env", tag{"crud"}, [] {
    auto dir = std::filesystem::temp_directory_path() / "mwrap_lmdb_crud_test";
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir);
    const std::string path = dir.string();

    MDB_env* env = nullptr;
    expect(eq(mdb_env_create(&env), MDB_SUCCESS));
    expect(eq(mdb_env_set_maxdbs(env, 4), MDB_SUCCESS));
    expect(eq(mdb_env_set_mapsize(env, 1024 * 1024), MDB_SUCCESS));
    expect(eq(mdb_env_open(env, path.c_str(), 0, 0664), MDB_SUCCESS));

    MDB_txn* txn = nullptr;
    MDB_dbi dbi = 0;
    expect(eq(mdb_txn_begin(env, nullptr, 0, &txn), MDB_SUCCESS));
    expect(eq(mdb_dbi_open(txn, "kv", MDB_CREATE, &dbi), MDB_SUCCESS));

    auto put = [&](std::string_view k, std::string_view v, unsigned flags = 0) {
        MDB_val mk{k.size(), const_cast<char*>(k.data())};
        MDB_val mv{v.size(), const_cast<char*>(v.data())};
        return mdb_put(txn, dbi, &mk, &mv, flags);
    };
    expect(eq(put("alpha", "1"), MDB_SUCCESS));
    expect(eq(put("beta", "2"), MDB_SUCCESS));
    expect(eq(put("alpha", "999", MDB_NOOVERWRITE), MDB_KEYEXIST));
    expect(eq(mdb_txn_commit(txn), MDB_SUCCESS));

    // Read back with cursor
    expect(eq(mdb_txn_begin(env, nullptr, MDB_RDONLY, &txn), MDB_SUCCESS));
    MDB_cursor* cur = nullptr;
    expect(eq(mdb_cursor_open(txn, dbi, &cur), MDB_SUCCESS));
    MDB_val k{}, v{};
    std::vector<std::pair<std::string, std::string>> rows;
    int rc = mdb_cursor_get(cur, &k, &v, MDB_FIRST);
    while (rc == MDB_SUCCESS) {
        rows.emplace_back(std::string(static_cast<char*>(k.mv_data), k.mv_size),
                          std::string(static_cast<char*>(v.mv_data), v.mv_size));
        rc = mdb_cursor_get(cur, &k, &v, MDB_NEXT);
    }
    expect(eq(rc, MDB_NOTFOUND));
    expect(eq(rows.size(), std::size_t{2}));
    expect(eq(rows[0].first, std::string{"alpha"}));
    expect(eq(rows[0].second, std::string{"1"}));
    expect(eq(rows[1].first, std::string{"beta"}));
    expect(eq(rows[1].second, std::string{"2"}));

    MDB_stat st{};
    expect(eq(mdb_stat(txn, dbi, &st), MDB_SUCCESS));
    expect(eq(st.ms_entries, std::size_t{2}));
    mdb_cursor_close(cur);
    mdb_txn_abort(txn);

    // Delete key
    expect(eq(mdb_txn_begin(env, nullptr, 0, &txn), MDB_SUCCESS));
    MDB_val dk{5, const_cast<char*>("alpha")};
    expect(eq(mdb_del(txn, dbi, &dk, nullptr), MDB_SUCCESS));
    MDB_val gv{};
    expect(eq(mdb_get(txn, dbi, &dk, &gv), MDB_NOTFOUND));
    expect(eq(mdb_txn_commit(txn), MDB_SUCCESS));

    mdb_dbi_close(env, dbi);
    mdb_env_close(env);
    std::filesystem::remove_all(dir);
}};

UTest lmdb_dupsort{"MDB_DUPSORT stores multiple sorted values per key", tag{"dupsort"}, [] {
    auto dir = std::filesystem::temp_directory_path() / "mwrap_lmdb_dup_test";
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir);
    const std::string path = (dir / "dup.mdb").string();
    MDB_env* env = nullptr;
    expect(eq(mdb_env_create(&env), MDB_SUCCESS));
    expect(eq(mdb_env_set_maxdbs(env, 2), MDB_SUCCESS));
    expect(eq(mdb_env_set_mapsize(env, 1024 * 1024), MDB_SUCCESS));
    expect(eq(mdb_env_open(env, path.c_str(), MDB_NOSUBDIR, 0664), MDB_SUCCESS));

    MDB_txn* txn = nullptr;
    MDB_dbi dbi = 0;
    expect(eq(mdb_txn_begin(env, nullptr, 0, &txn), MDB_SUCCESS));
    expect(eq(mdb_open(txn, "dups", MDB_CREATE | MDB_DUPSORT, &dbi), MDB_SUCCESS));

    for (std::string_view val : {"cherry", "apple", "banana"}) {
        MDB_val mk{1, const_cast<char*>("k")};
        MDB_val mv{val.size(), const_cast<char*>(val.data())};
        expect(eq(mdb_put(txn, dbi, &mk, &mv, MDB_NODUPDATA), MDB_SUCCESS));
    }
    MDB_cursor* cur = nullptr;
    expect(eq(mdb_cursor_open(txn, dbi, &cur), MDB_SUCCESS));
    MDB_val mk{1, const_cast<char*>("k")}, mv{};
    expect(eq(mdb_cursor_get(cur, &mk, &mv, MDB_SET), MDB_SUCCESS));
    std::size_t count = 0;
    expect(eq(mdb_cursor_count(cur, &count), MDB_SUCCESS));
    expect(eq(count, std::size_t{3}));
    expect(eq(std::string_view(static_cast<char*>(mv.mv_data), mv.mv_size), std::string_view{"apple"}));
    mdb_cursor_close(cur);
    mdb_txn_abort(txn);
    mdb_close(env, dbi);
    mdb_env_close(env);
    std::filesystem::remove_all(dir);
}};
