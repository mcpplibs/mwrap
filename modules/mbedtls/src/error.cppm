// mcpplibs.mwrap.mbedtls.error — error codes as text (<mbedtls/error.h>). Every exported name is the
// upstream global, unchanged.
module;
#include <mbedtls/error.h>

export module mcpplibs.mwrap.mbedtls.error;


// functions
export using ::mbedtls_high_level_strerr;
export using ::mbedtls_low_level_strerr;
export using ::mbedtls_strerror;
