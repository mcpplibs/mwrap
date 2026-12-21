// mcpplibs.mwrap.mbedtls.entropy.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::mbedtls::entropy::macros (a named module cannot export a macro).
// The ones a TLS client and server, and a certificate writer, use: the error codes and the
// constants they pass. The rest of the headers' macros are not exported yet.
module;
#include <mbedtls/entropy.h>

namespace mwrap_mbedtls_entropy_capture {
inline constexpr auto value_MBEDTLS_ERR_ENTROPY_FILE_IO_ERROR = (MBEDTLS_ERR_ENTROPY_FILE_IO_ERROR);
inline constexpr auto value_MBEDTLS_ERR_ENTROPY_MAX_SOURCES = (MBEDTLS_ERR_ENTROPY_MAX_SOURCES);
inline constexpr auto value_MBEDTLS_ERR_ENTROPY_NO_SOURCES_DEFINED = (MBEDTLS_ERR_ENTROPY_NO_SOURCES_DEFINED);
inline constexpr auto value_MBEDTLS_ERR_ENTROPY_NO_STRONG_SOURCE = (MBEDTLS_ERR_ENTROPY_NO_STRONG_SOURCE);
inline constexpr auto value_MBEDTLS_ERR_ENTROPY_SOURCE_FAILED = (MBEDTLS_ERR_ENTROPY_SOURCE_FAILED);
}  // namespace mwrap_mbedtls_entropy_capture

#undef MBEDTLS_ERR_ENTROPY_FILE_IO_ERROR
#undef MBEDTLS_ERR_ENTROPY_MAX_SOURCES
#undef MBEDTLS_ERR_ENTROPY_NO_SOURCES_DEFINED
#undef MBEDTLS_ERR_ENTROPY_NO_STRONG_SOURCE
#undef MBEDTLS_ERR_ENTROPY_SOURCE_FAILED

export module mcpplibs.mwrap.mbedtls.entropy.macros;

export namespace mcpplibs::mwrap::mbedtls::entropy::macros {
inline constexpr auto MBEDTLS_ERR_ENTROPY_FILE_IO_ERROR = mwrap_mbedtls_entropy_capture::value_MBEDTLS_ERR_ENTROPY_FILE_IO_ERROR;
inline constexpr auto MBEDTLS_ERR_ENTROPY_MAX_SOURCES = mwrap_mbedtls_entropy_capture::value_MBEDTLS_ERR_ENTROPY_MAX_SOURCES;
inline constexpr auto MBEDTLS_ERR_ENTROPY_NO_SOURCES_DEFINED = mwrap_mbedtls_entropy_capture::value_MBEDTLS_ERR_ENTROPY_NO_SOURCES_DEFINED;
inline constexpr auto MBEDTLS_ERR_ENTROPY_NO_STRONG_SOURCE = mwrap_mbedtls_entropy_capture::value_MBEDTLS_ERR_ENTROPY_NO_STRONG_SOURCE;
inline constexpr auto MBEDTLS_ERR_ENTROPY_SOURCE_FAILED = mwrap_mbedtls_entropy_capture::value_MBEDTLS_ERR_ENTROPY_SOURCE_FAILED;
}  // namespace mcpplibs::mwrap::mbedtls::entropy::macros
