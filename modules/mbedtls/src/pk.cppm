// mcpplibs.mwrap.mbedtls.pk — public-key contexts: parsing, writing and signing keys (<mbedtls/pk.h>). Every exported name is the
// upstream global, unchanged; the macros are in the .macros module, re-exported here.
module;
#include <mbedtls/pk.h>

export module mcpplibs.mwrap.mbedtls.pk;

export import mcpplibs.mwrap.mbedtls.pk.macros;

// types
export using ::mbedtls_pk_context;
export using ::mbedtls_pk_debug_item;
export using ::mbedtls_pk_debug_type;
export using ::mbedtls_pk_info_t;
export using ::mbedtls_pk_restart_ctx;
export using ::mbedtls_pk_rsa_alt_decrypt_func;
export using ::mbedtls_pk_rsa_alt_key_len_func;
export using ::mbedtls_pk_rsa_alt_sign_func;
export using ::mbedtls_pk_rsassa_pss_options;
export using ::mbedtls_pk_type_t;

// enumerators
export using ::MBEDTLS_PK_DEBUG_ECP;
export using ::MBEDTLS_PK_DEBUG_MPI;
export using ::MBEDTLS_PK_DEBUG_NONE;
export using ::MBEDTLS_PK_DEBUG_PSA_EC;
export using ::MBEDTLS_PK_ECDSA;
export using ::MBEDTLS_PK_ECKEY;
export using ::MBEDTLS_PK_ECKEY_DH;
export using ::MBEDTLS_PK_NONE;
export using ::MBEDTLS_PK_OPAQUE;
export using ::MBEDTLS_PK_RSA;
export using ::MBEDTLS_PK_RSASSA_PSS;
export using ::MBEDTLS_PK_RSA_ALT;

// functions
export using ::mbedtls_pk_can_do;
export using ::mbedtls_pk_check_pair;
export using ::mbedtls_pk_copy_from_psa;
export using ::mbedtls_pk_copy_public_from_psa;
export using ::mbedtls_pk_debug;
export using ::mbedtls_pk_decrypt;
export using ::mbedtls_pk_encrypt;
export using ::mbedtls_pk_free;
export using ::mbedtls_pk_get_bitlen;
export using ::mbedtls_pk_get_name;
export using ::mbedtls_pk_get_psa_attributes;
export using ::mbedtls_pk_get_type;
export using ::mbedtls_pk_import_into_psa;
export using ::mbedtls_pk_info_from_type;
export using ::mbedtls_pk_init;
export using ::mbedtls_pk_parse_key;
export using ::mbedtls_pk_parse_keyfile;
export using ::mbedtls_pk_parse_public_key;
export using ::mbedtls_pk_parse_public_keyfile;
export using ::mbedtls_pk_parse_subpubkey;
export using ::mbedtls_pk_setup;
export using ::mbedtls_pk_setup_rsa_alt;
export using ::mbedtls_pk_sign;
export using ::mbedtls_pk_sign_ext;
export using ::mbedtls_pk_sign_restartable;
export using ::mbedtls_pk_verify;
export using ::mbedtls_pk_verify_ext;
export using ::mbedtls_pk_verify_restartable;
export using ::mbedtls_pk_write_key_der;
export using ::mbedtls_pk_write_key_pem;
export using ::mbedtls_pk_write_pubkey;
export using ::mbedtls_pk_write_pubkey_der;
export using ::mbedtls_pk_write_pubkey_pem;

// the static inline API (3), adapted: the same names and signatures in namespace
// mcpplibs::mwrap::mbedtls (an inline function of internal linkage cannot be exported), each
// calling upstream's inline body (pk_inline.cpp)
export namespace mcpplibs::mwrap::mbedtls {
size_t mbedtls_pk_get_len(const mbedtls_pk_context *ctx);
mbedtls_rsa_context* mbedtls_pk_rsa(const mbedtls_pk_context pk);
mbedtls_ecp_keypair* mbedtls_pk_ec(const mbedtls_pk_context pk);
}  // namespace mcpplibs::mwrap::mbedtls
