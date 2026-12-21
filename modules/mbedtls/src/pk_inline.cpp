// The static inline functions of the module's headers, each calling upstream's body.
module;
#include <mbedtls/pk.h>

module mcpplibs.mwrap.mbedtls.pk;

namespace mcpplibs::mwrap::mbedtls {

size_t mbedtls_pk_get_len(const mbedtls_pk_context *ctx)
{
    return ::mbedtls_pk_get_len(ctx);
}

mbedtls_rsa_context* mbedtls_pk_rsa(const mbedtls_pk_context pk)
{
    return ::mbedtls_pk_rsa(pk);
}

mbedtls_ecp_keypair* mbedtls_pk_ec(const mbedtls_pk_context pk)
{
    return ::mbedtls_pk_ec(pk);
}

}  // namespace mcpplibs::mwrap::mbedtls
