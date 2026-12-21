// mcpplibs.mwrap.mbedtls.ctr_drbg — the CTR_DRBG random generator (<mbedtls/ctr_drbg.h>). Every exported name is the
// upstream global, unchanged; the macros are in the .macros module, re-exported here.
module;
#include <mbedtls/ctr_drbg.h>

export module mcpplibs.mwrap.mbedtls.ctr_drbg;

export import mcpplibs.mwrap.mbedtls.ctr_drbg.macros;

// types
export using ::mbedtls_ctr_drbg_context;

// functions
export using ::mbedtls_ctr_drbg_free;
export using ::mbedtls_ctr_drbg_init;
export using ::mbedtls_ctr_drbg_random;
export using ::mbedtls_ctr_drbg_random_with_add;
export using ::mbedtls_ctr_drbg_reseed;
export using ::mbedtls_ctr_drbg_seed;
export using ::mbedtls_ctr_drbg_self_test;
export using ::mbedtls_ctr_drbg_set_entropy_len;
export using ::mbedtls_ctr_drbg_set_nonce_len;
export using ::mbedtls_ctr_drbg_set_prediction_resistance;
export using ::mbedtls_ctr_drbg_set_reseed_interval;
export using ::mbedtls_ctr_drbg_update;
export using ::mbedtls_ctr_drbg_update_seed_file;
export using ::mbedtls_ctr_drbg_write_seed_file;
