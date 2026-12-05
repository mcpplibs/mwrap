// The naming layer: SQLite through mcpplibs.mwrap.sqlite3 only. The third-party module is
// not imported here, and its names are not needed: the types, functions and constants are
// the collection's (the constants in mcpplibs::mwrap::sqlite3::macros).
import mcpplibs.mwrap.sqlite3;

#include <cstring>

namespace macros = mcpplibs::mwrap::sqlite3::macros;

static_assert(macros::SQLITE_OK == 0 && macros::SQLITE_ROW == 100);
static_assert(macros::SQLITE_VERSION_NUMBER == 3045003);
static_assert(macros::SQLITE_STATIC == nullptr);

int main() {
    int failures = 0;
    sqlite3* db = nullptr;
    failures += sqlite3_open(":memory:", &db) != macros::SQLITE_OK;
    sqlite3_exec(db, "CREATE TABLE t(k TEXT, v REAL)", nullptr, nullptr, nullptr);

    sqlite3_stmt* insert = nullptr;
    sqlite3_prepare_v2(db, "INSERT INTO t VALUES(?, ?)", -1, &insert, nullptr);
    char key[] = "pi";
    sqlite3_bind_text(insert, 1, key, -1, macros::SQLITE_TRANSIENT);
    key[0] = 'X';  // SQLITE_TRANSIENT made SQLite copy the text before this
    sqlite3_bind_double(insert, 2, 3.25);
    failures += sqlite3_step(insert) != macros::SQLITE_DONE;
    sqlite3_finalize(insert);

    sqlite3_stmt* query = nullptr;
    sqlite3_prepare_v2(db, "SELECT k, v FROM t", -1, &query, nullptr);
    failures += sqlite3_step(query) != macros::SQLITE_ROW;
    failures += std::strcmp(reinterpret_cast<const char*>(sqlite3_column_text(query, 0)), "pi") != 0;
    failures += sqlite3_column_double(query, 1) != 3.25;
    sqlite3_finalize(query);

    failures += std::strcmp(macros::SQLITE_VERSION, sqlite3_libversion()) != 0;
    failures += sqlite3_close(db) != macros::SQLITE_OK;
    return failures;
}
