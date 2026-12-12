// A unit that includes <sqlite3.h> and imports the module: every #include comes before the
// first import (GCC refuses a header after an import that already declared its entities).
// The macros are the header's here; the module's types and functions are the same entities.
#include <sqlite3.h>
import mcpplibs.mwrap.sqlite3;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest sqlite3_header_mix{"the header and the module in one unit", tag{"header mix"}, [] {
    sqlite3* db = nullptr;
    expect(fatal(eq(sqlite3_open(":memory:", &db), SQLITE_OK)));
    int value = 0;
    const int rc = sqlite3_exec(db, "SELECT 6 * 7", [](void* out, int, char** row, char**) {
        *static_cast<int*>(out) = row[0][0] == '4' && row[0][1] == '2';
        return 0;
    }, &value, nullptr);
    sqlite3_close(db);
    expect(eq(rc, SQLITE_OK));
    expect(eq(value, 1));
}};
