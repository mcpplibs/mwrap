// mcpplibs.mwrap.mbedtls.psa — the PSA Crypto API's initialisation, which TLS 1.3 needs before a handshake (<psa/crypto.h>). Every exported name is the
// upstream global, unchanged.
module;
#include <psa/crypto.h>

export module mcpplibs.mwrap.mbedtls.psa;


// functions
export using ::psa_crypto_init;
