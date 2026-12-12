// The constants of <sqlite3.h> under mcpplibs::mwrap::sqlite3::macros.
#include <cstring>

import mcpplibs.mwrap.sqlite3;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::sqlite3::macros;

static_assert(macros::SQLITE_OK == 0 && macros::SQLITE_ROW == 100 && macros::SQLITE_DONE == 101);
static_assert(macros::SQLITE_IOERR_READ == (macros::SQLITE_IOERR | (1 << 8)));
static_assert(macros::SQLITE_VERSION_NUMBER == 3045003);
static_assert(macros::SQLITE_STATIC == nullptr);
static_assert(macros::SQLITE_TEXT == macros::SQLITE3_TEXT);

UTest sqlite3_macros_test{"the sqlite3 macros", tag{"macros"}, [] {
    expect(eq(std::strcmp(macros::SQLITE_VERSION, sqlite3_libversion()), 0));
    expect(eq(std::strcmp(macros::SQLITE_SOURCE_ID, sqlite3_sourceid()), 0));
    expect(eq(sqlite3_libversion_number(), macros::SQLITE_VERSION_NUMBER));
    expect(eq(macros::SQLITE_TRANSIENT, reinterpret_cast<sqlite3_destructor_type>(-1)));
    expect(ne(sqlite3_threadsafe(), 0));
}};
