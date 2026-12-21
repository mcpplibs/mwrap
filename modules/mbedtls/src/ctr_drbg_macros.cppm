// mcpplibs.mwrap.mbedtls.ctr_drbg.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::mbedtls::ctr_drbg::macros (a named module cannot export a macro).
// The ones a TLS client and server, and a certificate writer, use: the error codes and the
// constants they pass. The rest of the headers' macros are not exported yet.
module;
#include <mbedtls/ctr_drbg.h>

namespace mwrap_mbedtls_ctr_drbg_capture {
inline constexpr auto value_MBEDTLS_ERR_CTR_DRBG_ENTROPY_SOURCE_FAILED = (MBEDTLS_ERR_CTR_DRBG_ENTROPY_SOURCE_FAILED);
inline constexpr auto value_MBEDTLS_ERR_CTR_DRBG_FILE_IO_ERROR = (MBEDTLS_ERR_CTR_DRBG_FILE_IO_ERROR);
inline constexpr auto value_MBEDTLS_ERR_CTR_DRBG_INPUT_TOO_BIG = (MBEDTLS_ERR_CTR_DRBG_INPUT_TOO_BIG);
inline constexpr auto value_MBEDTLS_ERR_CTR_DRBG_REQUEST_TOO_BIG = (MBEDTLS_ERR_CTR_DRBG_REQUEST_TOO_BIG);
}  // namespace mwrap_mbedtls_ctr_drbg_capture

#undef MBEDTLS_ERR_CTR_DRBG_ENTROPY_SOURCE_FAILED
#undef MBEDTLS_ERR_CTR_DRBG_FILE_IO_ERROR
#undef MBEDTLS_ERR_CTR_DRBG_INPUT_TOO_BIG
#undef MBEDTLS_ERR_CTR_DRBG_REQUEST_TOO_BIG

export module mcpplibs.mwrap.mbedtls.ctr_drbg.macros;

export namespace mcpplibs::mwrap::mbedtls::ctr_drbg::macros {
inline constexpr auto MBEDTLS_ERR_CTR_DRBG_ENTROPY_SOURCE_FAILED = mwrap_mbedtls_ctr_drbg_capture::value_MBEDTLS_ERR_CTR_DRBG_ENTROPY_SOURCE_FAILED;
inline constexpr auto MBEDTLS_ERR_CTR_DRBG_FILE_IO_ERROR = mwrap_mbedtls_ctr_drbg_capture::value_MBEDTLS_ERR_CTR_DRBG_FILE_IO_ERROR;
inline constexpr auto MBEDTLS_ERR_CTR_DRBG_INPUT_TOO_BIG = mwrap_mbedtls_ctr_drbg_capture::value_MBEDTLS_ERR_CTR_DRBG_INPUT_TOO_BIG;
inline constexpr auto MBEDTLS_ERR_CTR_DRBG_REQUEST_TOO_BIG = mwrap_mbedtls_ctr_drbg_capture::value_MBEDTLS_ERR_CTR_DRBG_REQUEST_TOO_BIG;
}  // namespace mcpplibs::mwrap::mbedtls::ctr_drbg::macros
