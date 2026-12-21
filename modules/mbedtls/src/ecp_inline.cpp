// The static inline functions of the module's headers, each calling upstream's body.
module;
#include <mbedtls/ecp.h>

module mcpplibs.mwrap.mbedtls.ecp;

namespace mcpplibs::mwrap::mbedtls {

int mbedtls_ecp_group_a_is_minus_3(const mbedtls_ecp_group *grp)
{
    return ::mbedtls_ecp_group_a_is_minus_3(grp);
}

}  // namespace mcpplibs::mwrap::mbedtls
