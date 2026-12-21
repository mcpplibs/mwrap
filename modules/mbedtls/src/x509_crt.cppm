// mcpplibs.mwrap.mbedtls.x509_crt — X.509 certificates: parsing, verification and writing (<mbedtls/x509_crt.h>). Every exported name is the
// upstream global, unchanged; the macros are in the .macros module, re-exported here.
module;
#include <mbedtls/x509_crt.h>

export module mcpplibs.mwrap.mbedtls.x509_crt;

export import mcpplibs.mwrap.mbedtls.x509_crt.macros;

// types
export using ::mbedtls_x509_authority;
export using ::mbedtls_x509_bitstring;
export using ::mbedtls_x509_buf;
export using ::mbedtls_x509_crl;
export using ::mbedtls_x509_crl_entry;
export using ::mbedtls_x509_crt;
export using ::mbedtls_x509_crt_ca_cb_t;
export using ::mbedtls_x509_crt_ext_cb_t;
export using ::mbedtls_x509_crt_profile;
export using ::mbedtls_x509_crt_restart_ctx;
export using ::mbedtls_x509_crt_verify_chain;
export using ::mbedtls_x509_crt_verify_chain_item;
export using ::mbedtls_x509_name;
export using ::mbedtls_x509_san_list;
export using ::mbedtls_x509_san_other_name;
export using ::mbedtls_x509_sequence;
export using ::mbedtls_x509_subject_alternative_name;
export using ::mbedtls_x509_time;
export using ::mbedtls_x509write_cert;

// functions
export using ::mbedtls_x509_crl_free;
export using ::mbedtls_x509_crl_info;
export using ::mbedtls_x509_crl_init;
export using ::mbedtls_x509_crl_parse;
export using ::mbedtls_x509_crl_parse_der;
export using ::mbedtls_x509_crl_parse_file;
export using ::mbedtls_x509_crt_check_extended_key_usage;
export using ::mbedtls_x509_crt_check_key_usage;
export using ::mbedtls_x509_crt_free;
export using ::mbedtls_x509_crt_get_ca_istrue;
export using ::mbedtls_x509_crt_info;
export using ::mbedtls_x509_crt_init;
export using ::mbedtls_x509_crt_is_revoked;
export using ::mbedtls_x509_crt_parse;
export using ::mbedtls_x509_crt_parse_cn_inet_pton;
export using ::mbedtls_x509_crt_parse_der;
export using ::mbedtls_x509_crt_parse_der_nocopy;
export using ::mbedtls_x509_crt_parse_der_with_ext_cb;
export using ::mbedtls_x509_crt_parse_file;
export using ::mbedtls_x509_crt_parse_path;
export using ::mbedtls_x509_crt_verify;
export using ::mbedtls_x509_crt_verify_info;
export using ::mbedtls_x509_crt_verify_restartable;
export using ::mbedtls_x509_crt_verify_with_profile;
export using ::mbedtls_x509_dn_gets;
export using ::mbedtls_x509_free_subject_alt_name;
export using ::mbedtls_x509_parse_subject_alt_name;
export using ::mbedtls_x509_serial_gets;
export using ::mbedtls_x509_string_to_names;
export using ::mbedtls_x509_time_cmp;
export using ::mbedtls_x509_time_gmtime;
export using ::mbedtls_x509_time_is_future;
export using ::mbedtls_x509_time_is_past;
export using ::mbedtls_x509write_crt_der;
export using ::mbedtls_x509write_crt_free;
export using ::mbedtls_x509write_crt_init;
export using ::mbedtls_x509write_crt_pem;
export using ::mbedtls_x509write_crt_set_authority_key_identifier;
export using ::mbedtls_x509write_crt_set_basic_constraints;
export using ::mbedtls_x509write_crt_set_ext_key_usage;
export using ::mbedtls_x509write_crt_set_extension;
export using ::mbedtls_x509write_crt_set_issuer_key;
export using ::mbedtls_x509write_crt_set_issuer_name;
export using ::mbedtls_x509write_crt_set_key_usage;
export using ::mbedtls_x509write_crt_set_md_alg;
export using ::mbedtls_x509write_crt_set_ns_cert_type;
export using ::mbedtls_x509write_crt_set_serial;
export using ::mbedtls_x509write_crt_set_serial_raw;
export using ::mbedtls_x509write_crt_set_subject_alternative_name;
export using ::mbedtls_x509write_crt_set_subject_key;
export using ::mbedtls_x509write_crt_set_subject_key_identifier;
export using ::mbedtls_x509write_crt_set_subject_name;
export using ::mbedtls_x509write_crt_set_validity;
export using ::mbedtls_x509write_crt_set_version;

// variables
export using ::mbedtls_x509_crt_profile_default;
export using ::mbedtls_x509_crt_profile_next;
export using ::mbedtls_x509_crt_profile_none;
export using ::mbedtls_x509_crt_profile_suiteb;

// the static inline API (2), adapted: the same names and signatures in namespace
// mcpplibs::mwrap::mbedtls (an inline function of internal linkage cannot be exported), each
// calling upstream's inline body (x509_crt_inline.cpp)
export namespace mcpplibs::mwrap::mbedtls {
int mbedtls_x509_crt_has_ext_type(const mbedtls_x509_crt *ctx, int ext_type);
mbedtls_x509_name* mbedtls_x509_dn_get_next(mbedtls_x509_name *dn);
}  // namespace mcpplibs::mwrap::mbedtls
