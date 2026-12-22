// mcpplibs.mwrap.mbedtls.entropy — the entropy collector (<mbedtls/entropy.h>). Every exported name is the
// upstream global, unchanged; the macros are in the .macros module, re-exported here.
module;
#include <mbedtls/entropy.h>

export module mcpplibs.mwrap.mbedtls.entropy;

export import mcpplibs.mwrap.mbedtls.entropy.macros;

// types
export using ::mbedtls_entropy_context;
export using ::mbedtls_entropy_f_source_ptr;
export using ::mbedtls_entropy_source_state;

// functions
export using ::mbedtls_entropy_add_source;
export using ::mbedtls_entropy_free;
export using ::mbedtls_entropy_func;
export using ::mbedtls_entropy_gather;
export using ::mbedtls_entropy_init;
export using ::mbedtls_entropy_self_test;
export using ::mbedtls_entropy_update_manual;
export using ::mbedtls_entropy_update_seed_file;
export using ::mbedtls_entropy_write_seed_file;
