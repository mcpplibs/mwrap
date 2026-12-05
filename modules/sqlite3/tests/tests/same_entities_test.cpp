// The layer and the third-party module name the same entities: a program may use both, and a
// pointer from one is the other's type. (A consumer of the collection does not need this.)
#include <type_traits>

import mcpplibs.mwrap.sqlite3;
import sunrisepeak.mwrap.sqlite3;

static_assert(mcpplibs::mwrap::sqlite3::macros::SQLITE_DONE == sunrisepeak::mwrap::sqlite3::macros::SQLITE_DONE);
static_assert(&mcpplibs::mwrap::sqlite3::macros::SQLITE_DONE == &sunrisepeak::mwrap::sqlite3::macros::SQLITE_DONE);

int main() {
    using open_type = decltype(&sqlite3_open);
    static_assert(std::is_same_v<open_type, int (*)(const char*, sqlite3**)>);
    return sqlite3_libversion_number() == 3045003 ? 0 : 1;
}
