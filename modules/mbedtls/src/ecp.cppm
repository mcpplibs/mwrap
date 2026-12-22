// mcpplibs.mwrap.mbedtls.ecp — elliptic curves: groups, points, key generation (<mbedtls/ecp.h>). Every exported name is the
// upstream global, unchanged; the macros are in the .macros module, re-exported here.
module;
#include <mbedtls/ecp.h>

export module mcpplibs.mwrap.mbedtls.ecp;

export import mcpplibs.mwrap.mbedtls.ecp.macros;

// types
export using ::mbedtls_ecp_curve_info;
export using ::mbedtls_ecp_curve_type;
export using ::mbedtls_ecp_group;
export using ::mbedtls_ecp_group_id;
export using ::mbedtls_ecp_keypair;
export using ::mbedtls_ecp_point;
export using ::mbedtls_ecp_restart_ctx;

// enumerators
export using ::MBEDTLS_ECP_DP_BP256R1;
export using ::MBEDTLS_ECP_DP_BP384R1;
export using ::MBEDTLS_ECP_DP_BP512R1;
export using ::MBEDTLS_ECP_DP_CURVE25519;
export using ::MBEDTLS_ECP_DP_CURVE448;
export using ::MBEDTLS_ECP_DP_NONE;
export using ::MBEDTLS_ECP_DP_SECP192K1;
export using ::MBEDTLS_ECP_DP_SECP192R1;
export using ::MBEDTLS_ECP_DP_SECP224K1;
export using ::MBEDTLS_ECP_DP_SECP224R1;
export using ::MBEDTLS_ECP_DP_SECP256K1;
export using ::MBEDTLS_ECP_DP_SECP256R1;
export using ::MBEDTLS_ECP_DP_SECP384R1;
export using ::MBEDTLS_ECP_DP_SECP521R1;

// functions
export using ::mbedtls_ecp_check_privkey;
export using ::mbedtls_ecp_check_pub_priv;
export using ::mbedtls_ecp_check_pubkey;
export using ::mbedtls_ecp_copy;
export using ::mbedtls_ecp_curve_info_from_grp_id;
export using ::mbedtls_ecp_curve_info_from_name;
export using ::mbedtls_ecp_curve_info_from_tls_id;
export using ::mbedtls_ecp_curve_list;
export using ::mbedtls_ecp_export;
export using ::mbedtls_ecp_gen_key;
export using ::mbedtls_ecp_gen_keypair;
export using ::mbedtls_ecp_gen_keypair_base;
export using ::mbedtls_ecp_gen_privkey;
export using ::mbedtls_ecp_get_type;
export using ::mbedtls_ecp_group_copy;
export using ::mbedtls_ecp_group_free;
export using ::mbedtls_ecp_group_init;
export using ::mbedtls_ecp_group_load;
export using ::mbedtls_ecp_grp_id_list;
export using ::mbedtls_ecp_is_zero;
export using ::mbedtls_ecp_keypair_calc_public;
export using ::mbedtls_ecp_keypair_free;
export using ::mbedtls_ecp_keypair_get_group_id;
export using ::mbedtls_ecp_keypair_init;
export using ::mbedtls_ecp_mul;
export using ::mbedtls_ecp_mul_restartable;
export using ::mbedtls_ecp_muladd;
export using ::mbedtls_ecp_muladd_restartable;
export using ::mbedtls_ecp_point_cmp;
export using ::mbedtls_ecp_point_free;
export using ::mbedtls_ecp_point_init;
export using ::mbedtls_ecp_point_read_binary;
export using ::mbedtls_ecp_point_read_string;
export using ::mbedtls_ecp_point_write_binary;
export using ::mbedtls_ecp_read_key;
export using ::mbedtls_ecp_self_test;
export using ::mbedtls_ecp_set_public_key;
export using ::mbedtls_ecp_set_zero;
export using ::mbedtls_ecp_tls_read_group;
export using ::mbedtls_ecp_tls_read_group_id;
export using ::mbedtls_ecp_tls_read_point;
export using ::mbedtls_ecp_tls_write_group;
export using ::mbedtls_ecp_tls_write_point;
export using ::mbedtls_ecp_write_key;
export using ::mbedtls_ecp_write_key_ext;
export using ::mbedtls_ecp_write_public_key;

// the static inline API (1), adapted: the same names and signatures in namespace
// mcpplibs::mwrap::mbedtls (an inline function of internal linkage cannot be exported), each
// calling upstream's inline body (ecp_inline.cpp)
export namespace mcpplibs::mwrap::mbedtls {
int mbedtls_ecp_group_a_is_minus_3(const mbedtls_ecp_group *grp);
}  // namespace mcpplibs::mwrap::mbedtls
