// The static inline functions of the module's headers, each calling upstream's body.
module;
#include <mbedtls/ssl.h>

module mcpplibs.mwrap.mbedtls.ssl;

namespace mcpplibs::mwrap::mbedtls {

int mbedtls_ssl_conf_get_endpoint(const mbedtls_ssl_config *conf)
{
    return ::mbedtls_ssl_conf_get_endpoint(conf);
}

const mbedtls_ssl_config* mbedtls_ssl_context_get_config(const mbedtls_ssl_context *ssl)
{
    return ::mbedtls_ssl_context_get_config(ssl);
}

void mbedtls_ssl_conf_cert_cb(mbedtls_ssl_config *conf, mbedtls_ssl_hs_cb_t f_cert_cb)
{
    return ::mbedtls_ssl_conf_cert_cb(conf, f_cert_cb);
}

int mbedtls_ssl_session_get_ticket_creation_time(mbedtls_ssl_session *session, mbedtls_ms_time_t *ticket_creation_time)
{
    return ::mbedtls_ssl_session_get_ticket_creation_time(session, ticket_creation_time);
}

void mbedtls_ssl_conf_set_user_data_p(mbedtls_ssl_config *conf, void *p)
{
    return ::mbedtls_ssl_conf_set_user_data_p(conf, p);
}

void mbedtls_ssl_conf_set_user_data_n(mbedtls_ssl_config *conf, uintptr_t n)
{
    return ::mbedtls_ssl_conf_set_user_data_n(conf, n);
}

void* mbedtls_ssl_conf_get_user_data_p(mbedtls_ssl_config *conf)
{
    return ::mbedtls_ssl_conf_get_user_data_p(conf);
}

uintptr_t mbedtls_ssl_conf_get_user_data_n(mbedtls_ssl_config *conf)
{
    return ::mbedtls_ssl_conf_get_user_data_n(conf);
}

void mbedtls_ssl_set_user_data_p(mbedtls_ssl_context *ssl, void *p)
{
    return ::mbedtls_ssl_set_user_data_p(ssl, p);
}

void mbedtls_ssl_set_user_data_n(mbedtls_ssl_context *ssl, uintptr_t n)
{
    return ::mbedtls_ssl_set_user_data_n(ssl, n);
}

void* mbedtls_ssl_get_user_data_p(mbedtls_ssl_context *ssl)
{
    return ::mbedtls_ssl_get_user_data_p(ssl);
}

uintptr_t mbedtls_ssl_get_user_data_n(mbedtls_ssl_context *ssl)
{
    return ::mbedtls_ssl_get_user_data_n(ssl);
}

void mbedtls_ssl_conf_dn_hints(mbedtls_ssl_config *conf, const mbedtls_x509_crt *crt)
{
    return ::mbedtls_ssl_conf_dn_hints(conf, crt);
}

const char* mbedtls_ssl_get_hostname(mbedtls_ssl_context *ssl)
{
    return ::mbedtls_ssl_get_hostname(ssl);
}

void mbedtls_ssl_conf_max_tls_version(mbedtls_ssl_config *conf, mbedtls_ssl_protocol_version tls_version)
{
    return ::mbedtls_ssl_conf_max_tls_version(conf, tls_version);
}

void mbedtls_ssl_conf_min_tls_version(mbedtls_ssl_config *conf, mbedtls_ssl_protocol_version tls_version)
{
    return ::mbedtls_ssl_conf_min_tls_version(conf, tls_version);
}

mbedtls_ssl_protocol_version mbedtls_ssl_get_version_number(const mbedtls_ssl_context *ssl)
{
    return ::mbedtls_ssl_get_version_number(ssl);
}

int mbedtls_ssl_is_handshake_over(mbedtls_ssl_context *ssl)
{
    return ::mbedtls_ssl_is_handshake_over(ssl);
}

const char* mbedtls_ssl_ciphersuite_get_name(const mbedtls_ssl_ciphersuite_t *info)
{
    return ::mbedtls_ssl_ciphersuite_get_name(info);
}

int mbedtls_ssl_ciphersuite_get_id(const mbedtls_ssl_ciphersuite_t *info)
{
    return ::mbedtls_ssl_ciphersuite_get_id(info);
}

}  // namespace mcpplibs::mwrap::mbedtls
