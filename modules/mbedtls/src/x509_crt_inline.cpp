// The static inline functions of the module's headers, each calling upstream's body.
module;
#include <mbedtls/x509_crt.h>

module mcpplibs.mwrap.mbedtls.x509_crt;

namespace mcpplibs::mwrap::mbedtls {

int mbedtls_x509_crt_has_ext_type(const mbedtls_x509_crt *ctx, int ext_type)
{
    return ::mbedtls_x509_crt_has_ext_type(ctx, ext_type);
}

mbedtls_x509_name* mbedtls_x509_dn_get_next(mbedtls_x509_name *dn)
{
    return ::mbedtls_x509_dn_get_next(dn);
}

}  // namespace mcpplibs::mwrap::mbedtls
