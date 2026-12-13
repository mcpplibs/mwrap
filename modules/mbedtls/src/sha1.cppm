// mcpplibs.mwrap.mbedtls.sha1 --- SHA-1 of <mbedtls/sha1.h> as a C++ module. Every
// exported name is the upstream entity of that header, unchanged, in the global
// namespace where upstream declares it. The implementation is compat.mbedtls.
// Generated once by tools/generate.py of the wrapper this came from; edited by hand here.
//
// Two forms, both measured with clang 23: an unscoped enum's enumerators reach
// an importer through `using enum`; an opaque handle (`typedef struct X X;`,
// its body in the library) is exported only by a `using` at namespace scope,
// not from inside the export block.
module;
#include <mbedtls/sha1.h>

export module mcpplibs.mwrap.mbedtls.sha1;

export {
using ::mbedtls_sha1_context;
using ::mbedtls_sha1;
using ::mbedtls_sha1_clone;
using ::mbedtls_sha1_finish;
using ::mbedtls_sha1_free;
using ::mbedtls_sha1_init;
using ::mbedtls_sha1_self_test;
using ::mbedtls_sha1_starts;
using ::mbedtls_sha1_update;
}
