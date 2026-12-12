// A database in memory: create, insert with bound parameters, query, through the module.
#include <cstring>
#include <string>

import mcpplibs.mwrap.sqlite3;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::sqlite3::macros;

UTest sqlite3_query_test{"the sqlite3 query", tag{"query"}, [] {
    sqlite3* db = nullptr;
    expect(eq(sqlite3_open_v2(":memory:", &db, macros::SQLITE_OPEN_READWRITE | macros::SQLITE_OPEN_CREATE, nullptr), macros::SQLITE_OK));
    expect(eq(sqlite3_exec(db, "CREATE TABLE lib(name TEXT, stars INTEGER)", nullptr, nullptr, nullptr), macros::SQLITE_OK));

    sqlite3_stmt* insert = nullptr;
    expect(eq(sqlite3_prepare_v2(db, "INSERT INTO lib VALUES(?1, ?2)", -1, &insert, nullptr), macros::SQLITE_OK));
    const char* names[] = {"zlib", "lz4", "sqlite"};
    for (int i = 0; i < 3; ++i) {
        std::string name = names[i];  // freed before the step: SQLITE_TRANSIENT makes SQLite copy it
        sqlite3_bind_text(insert, 1, name.c_str(), -1, macros::SQLITE_TRANSIENT);
        sqlite3_bind_int64(insert, 2, 1000 * (i + 1));
        expect(eq(sqlite3_step(insert), macros::SQLITE_DONE));
        sqlite3_reset(insert);
    }
    sqlite3_finalize(insert);
    expect(!(sqlite3_changes(db) != 1 || sqlite3_last_insert_rowid(db) != 3));

    sqlite3_stmt* query = nullptr;
    sqlite3_prepare_v2(db, "SELECT name, stars FROM lib WHERE stars > ?1 ORDER BY stars DESC", -1, &query, nullptr);
    sqlite3_bind_int(query, 1, 1500);
    int rows = 0;
    while (sqlite3_step(query) == macros::SQLITE_ROW) {
        expect(eq(sqlite3_column_type(query, 1), macros::SQLITE_INTEGER));
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(query, 0));
        expect(eq(std::strcmp(name, rows == 0 ? "sqlite" : "lz4"), 0));
        ++rows;
    }
    sqlite3_finalize(query);
    expect(eq(rows, 2));

    expect(eq(sqlite3_exec(db, "SELECT * FROM missing", nullptr, nullptr, nullptr), macros::SQLITE_ERROR));
    expect(ne(std::strstr(sqlite3_errmsg(db), "no such table"), nullptr));
    expect(eq(sqlite3_close(db), macros::SQLITE_OK));
}};
