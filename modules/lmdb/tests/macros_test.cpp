import std;
import mcpplibs.mwrap.lmdb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::lmdb::macros;

static_assert(MDB_VERSION_MAJOR == 1);
static_assert(MDB_VERSION_MINOR == 0);
static_assert(MDB_VERSION_PATCH == 2);
static_assert(MDB_VERSION_FULL == MDB_VERINT(1, 0, 2));
static_assert(MDB_SUCCESS == 0);

UTest lmdb_macros{"MDB_* constants and helpers are exported by mcpplibs.mwrap.lmdb.macros", tag{"macros"}, [] {
    expect(eq(MDB_NOTFOUND, -30798));
    expect(std::string_view{MDB_VERSION_STRING}.find("1.0.2") != std::string_view::npos);
    expect(MDB_CREATE != 0);
}};
