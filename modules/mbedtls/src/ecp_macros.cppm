// mcpplibs.mwrap.mbedtls.ecp.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::mbedtls::ecp::macros (a named module cannot export a macro).
// The ones a TLS client and server, and a certificate writer, use: the error codes and the
// constants they pass. The rest of the headers' macros are not exported yet.
module;
#include <mbedtls/ecp.h>

namespace mwrap_mbedtls_ecp_capture {
inline constexpr auto value_MBEDTLS_ERR_ECP_ALLOC_FAILED = (MBEDTLS_ERR_ECP_ALLOC_FAILED);
inline constexpr auto value_MBEDTLS_ERR_ECP_BAD_INPUT_DATA = (MBEDTLS_ERR_ECP_BAD_INPUT_DATA);
inline constexpr auto value_MBEDTLS_ERR_ECP_BUFFER_TOO_SMALL = (MBEDTLS_ERR_ECP_BUFFER_TOO_SMALL);
inline constexpr auto value_MBEDTLS_ERR_ECP_FEATURE_UNAVAILABLE = (MBEDTLS_ERR_ECP_FEATURE_UNAVAILABLE);
inline constexpr auto value_MBEDTLS_ERR_ECP_INVALID_KEY = (MBEDTLS_ERR_ECP_INVALID_KEY);
inline constexpr auto value_MBEDTLS_ERR_ECP_IN_PROGRESS = (MBEDTLS_ERR_ECP_IN_PROGRESS);
inline constexpr auto value_MBEDTLS_ERR_ECP_RANDOM_FAILED = (MBEDTLS_ERR_ECP_RANDOM_FAILED);
inline constexpr auto value_MBEDTLS_ERR_ECP_SIG_LEN_MISMATCH = (MBEDTLS_ERR_ECP_SIG_LEN_MISMATCH);
inline constexpr auto value_MBEDTLS_ERR_ECP_VERIFY_FAILED = (MBEDTLS_ERR_ECP_VERIFY_FAILED);
}  // namespace mwrap_mbedtls_ecp_capture

#undef MBEDTLS_ERR_ECP_ALLOC_FAILED
#undef MBEDTLS_ERR_ECP_BAD_INPUT_DATA
#undef MBEDTLS_ERR_ECP_BUFFER_TOO_SMALL
#undef MBEDTLS_ERR_ECP_FEATURE_UNAVAILABLE
#undef MBEDTLS_ERR_ECP_INVALID_KEY
#undef MBEDTLS_ERR_ECP_IN_PROGRESS
#undef MBEDTLS_ERR_ECP_RANDOM_FAILED
#undef MBEDTLS_ERR_ECP_SIG_LEN_MISMATCH
#undef MBEDTLS_ERR_ECP_VERIFY_FAILED

export module mcpplibs.mwrap.mbedtls.ecp.macros;

export namespace mcpplibs::mwrap::mbedtls::ecp::macros {
inline constexpr auto MBEDTLS_ERR_ECP_ALLOC_FAILED = mwrap_mbedtls_ecp_capture::value_MBEDTLS_ERR_ECP_ALLOC_FAILED;
inline constexpr auto MBEDTLS_ERR_ECP_BAD_INPUT_DATA = mwrap_mbedtls_ecp_capture::value_MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
inline constexpr auto MBEDTLS_ERR_ECP_BUFFER_TOO_SMALL = mwrap_mbedtls_ecp_capture::value_MBEDTLS_ERR_ECP_BUFFER_TOO_SMALL;
inline constexpr auto MBEDTLS_ERR_ECP_FEATURE_UNAVAILABLE = mwrap_mbedtls_ecp_capture::value_MBEDTLS_ERR_ECP_FEATURE_UNAVAILABLE;
inline constexpr auto MBEDTLS_ERR_ECP_INVALID_KEY = mwrap_mbedtls_ecp_capture::value_MBEDTLS_ERR_ECP_INVALID_KEY;
inline constexpr auto MBEDTLS_ERR_ECP_IN_PROGRESS = mwrap_mbedtls_ecp_capture::value_MBEDTLS_ERR_ECP_IN_PROGRESS;
inline constexpr auto MBEDTLS_ERR_ECP_RANDOM_FAILED = mwrap_mbedtls_ecp_capture::value_MBEDTLS_ERR_ECP_RANDOM_FAILED;
inline constexpr auto MBEDTLS_ERR_ECP_SIG_LEN_MISMATCH = mwrap_mbedtls_ecp_capture::value_MBEDTLS_ERR_ECP_SIG_LEN_MISMATCH;
inline constexpr auto MBEDTLS_ERR_ECP_VERIFY_FAILED = mwrap_mbedtls_ecp_capture::value_MBEDTLS_ERR_ECP_VERIFY_FAILED;
}  // namespace mcpplibs::mwrap::mbedtls::ecp::macros
