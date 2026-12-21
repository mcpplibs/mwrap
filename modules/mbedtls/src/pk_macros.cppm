// mcpplibs.mwrap.mbedtls.pk.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::mbedtls::pk::macros (a named module cannot export a macro).
// The ones a TLS client and server, and a certificate writer, use: the error codes and the
// constants they pass. The rest of the headers' macros are not exported yet.
module;
#include <mbedtls/pk.h>

namespace mwrap_mbedtls_pk_capture {
inline constexpr auto value_MBEDTLS_ERR_PK_ALLOC_FAILED = (MBEDTLS_ERR_PK_ALLOC_FAILED);
inline constexpr auto value_MBEDTLS_ERR_PK_BAD_INPUT_DATA = (MBEDTLS_ERR_PK_BAD_INPUT_DATA);
inline constexpr auto value_MBEDTLS_ERR_PK_BUFFER_TOO_SMALL = (MBEDTLS_ERR_PK_BUFFER_TOO_SMALL);
inline constexpr auto value_MBEDTLS_ERR_PK_FEATURE_UNAVAILABLE = (MBEDTLS_ERR_PK_FEATURE_UNAVAILABLE);
inline constexpr auto value_MBEDTLS_ERR_PK_FILE_IO_ERROR = (MBEDTLS_ERR_PK_FILE_IO_ERROR);
inline constexpr auto value_MBEDTLS_ERR_PK_INVALID_ALG = (MBEDTLS_ERR_PK_INVALID_ALG);
inline constexpr auto value_MBEDTLS_ERR_PK_INVALID_PUBKEY = (MBEDTLS_ERR_PK_INVALID_PUBKEY);
inline constexpr auto value_MBEDTLS_ERR_PK_KEY_INVALID_FORMAT = (MBEDTLS_ERR_PK_KEY_INVALID_FORMAT);
inline constexpr auto value_MBEDTLS_ERR_PK_KEY_INVALID_VERSION = (MBEDTLS_ERR_PK_KEY_INVALID_VERSION);
inline constexpr auto value_MBEDTLS_ERR_PK_PASSWORD_MISMATCH = (MBEDTLS_ERR_PK_PASSWORD_MISMATCH);
inline constexpr auto value_MBEDTLS_ERR_PK_PASSWORD_REQUIRED = (MBEDTLS_ERR_PK_PASSWORD_REQUIRED);
inline constexpr auto value_MBEDTLS_ERR_PK_SIG_LEN_MISMATCH = (MBEDTLS_ERR_PK_SIG_LEN_MISMATCH);
inline constexpr auto value_MBEDTLS_ERR_PK_TYPE_MISMATCH = (MBEDTLS_ERR_PK_TYPE_MISMATCH);
inline constexpr auto value_MBEDTLS_ERR_PK_UNKNOWN_NAMED_CURVE = (MBEDTLS_ERR_PK_UNKNOWN_NAMED_CURVE);
inline constexpr auto value_MBEDTLS_ERR_PK_UNKNOWN_PK_ALG = (MBEDTLS_ERR_PK_UNKNOWN_PK_ALG);
inline constexpr auto value_MBEDTLS_PK_SIGNATURE_MAX_SIZE = (MBEDTLS_PK_SIGNATURE_MAX_SIZE);
}  // namespace mwrap_mbedtls_pk_capture

#undef MBEDTLS_ERR_PK_ALLOC_FAILED
#undef MBEDTLS_ERR_PK_BAD_INPUT_DATA
#undef MBEDTLS_ERR_PK_BUFFER_TOO_SMALL
#undef MBEDTLS_ERR_PK_FEATURE_UNAVAILABLE
#undef MBEDTLS_ERR_PK_FILE_IO_ERROR
#undef MBEDTLS_ERR_PK_INVALID_ALG
#undef MBEDTLS_ERR_PK_INVALID_PUBKEY
#undef MBEDTLS_ERR_PK_KEY_INVALID_FORMAT
#undef MBEDTLS_ERR_PK_KEY_INVALID_VERSION
#undef MBEDTLS_ERR_PK_PASSWORD_MISMATCH
#undef MBEDTLS_ERR_PK_PASSWORD_REQUIRED
#undef MBEDTLS_ERR_PK_SIG_LEN_MISMATCH
#undef MBEDTLS_ERR_PK_TYPE_MISMATCH
#undef MBEDTLS_ERR_PK_UNKNOWN_NAMED_CURVE
#undef MBEDTLS_ERR_PK_UNKNOWN_PK_ALG
#undef MBEDTLS_PK_SIGNATURE_MAX_SIZE

export module mcpplibs.mwrap.mbedtls.pk.macros;

export namespace mcpplibs::mwrap::mbedtls::pk::macros {
inline constexpr auto MBEDTLS_ERR_PK_ALLOC_FAILED = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_ALLOC_FAILED;
inline constexpr auto MBEDTLS_ERR_PK_BAD_INPUT_DATA = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_BAD_INPUT_DATA;
inline constexpr auto MBEDTLS_ERR_PK_BUFFER_TOO_SMALL = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_BUFFER_TOO_SMALL;
inline constexpr auto MBEDTLS_ERR_PK_FEATURE_UNAVAILABLE = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_FEATURE_UNAVAILABLE;
inline constexpr auto MBEDTLS_ERR_PK_FILE_IO_ERROR = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_FILE_IO_ERROR;
inline constexpr auto MBEDTLS_ERR_PK_INVALID_ALG = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_INVALID_ALG;
inline constexpr auto MBEDTLS_ERR_PK_INVALID_PUBKEY = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_INVALID_PUBKEY;
inline constexpr auto MBEDTLS_ERR_PK_KEY_INVALID_FORMAT = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_KEY_INVALID_FORMAT;
inline constexpr auto MBEDTLS_ERR_PK_KEY_INVALID_VERSION = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_KEY_INVALID_VERSION;
inline constexpr auto MBEDTLS_ERR_PK_PASSWORD_MISMATCH = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_PASSWORD_MISMATCH;
inline constexpr auto MBEDTLS_ERR_PK_PASSWORD_REQUIRED = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_PASSWORD_REQUIRED;
inline constexpr auto MBEDTLS_ERR_PK_SIG_LEN_MISMATCH = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_SIG_LEN_MISMATCH;
inline constexpr auto MBEDTLS_ERR_PK_TYPE_MISMATCH = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_TYPE_MISMATCH;
inline constexpr auto MBEDTLS_ERR_PK_UNKNOWN_NAMED_CURVE = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_UNKNOWN_NAMED_CURVE;
inline constexpr auto MBEDTLS_ERR_PK_UNKNOWN_PK_ALG = mwrap_mbedtls_pk_capture::value_MBEDTLS_ERR_PK_UNKNOWN_PK_ALG;
inline constexpr auto MBEDTLS_PK_SIGNATURE_MAX_SIZE = mwrap_mbedtls_pk_capture::value_MBEDTLS_PK_SIGNATURE_MAX_SIZE;
}  // namespace mcpplibs::mwrap::mbedtls::pk::macros
