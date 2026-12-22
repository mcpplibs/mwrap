// mcpplibs.mwrap.eigen.macros — portable version, math, and tuning constants from <Eigen/Dense>,
// under their original names in mcpplibs::mwrap::eigen::macros (a named module cannot export a
// macro). Internal compiler/OS/arch/code-generation macros are listed under [skip] in surface.toml.
module;
#include <Eigen/Dense>

namespace mwrap_eigen_capture {
#ifdef EIGEN_DEFAULT_DENSE_INDEX_TYPE
#define MWRAP_HAS_EIGEN_DEFAULT_DENSE_INDEX_TYPE 1
using type_EIGEN_DEFAULT_DENSE_INDEX_TYPE = EIGEN_DEFAULT_DENSE_INDEX_TYPE;
#endif
#ifdef EIGEN_ARCH_DEFAULT_NUMBER_OF_REGISTERS
#define MWRAP_HAS_EIGEN_ARCH_DEFAULT_NUMBER_OF_REGISTERS 1
inline constexpr auto value_EIGEN_ARCH_DEFAULT_NUMBER_OF_REGISTERS = (EIGEN_ARCH_DEFAULT_NUMBER_OF_REGISTERS);
#endif
#ifdef EIGEN_BUILD_VERSION
#define MWRAP_HAS_EIGEN_BUILD_VERSION 1
inline constexpr auto value_EIGEN_BUILD_VERSION = (EIGEN_BUILD_VERSION);
#endif
inline constexpr auto value_EIGEN_CACHEFRIENDLY_PRODUCT_THRESHOLD = (EIGEN_CACHEFRIENDLY_PRODUCT_THRESHOLD);
#ifdef EIGEN_DEFAULT_ALIGN_BYTES
#define MWRAP_HAS_EIGEN_DEFAULT_ALIGN_BYTES 1
inline constexpr auto value_EIGEN_DEFAULT_ALIGN_BYTES = (EIGEN_DEFAULT_ALIGN_BYTES);
#endif
#ifdef EIGEN_DEFAULT_MATRIX_STORAGE_ORDER_OPTION
#define MWRAP_HAS_EIGEN_DEFAULT_MATRIX_STORAGE_ORDER_OPTION 1
inline constexpr auto value_EIGEN_DEFAULT_MATRIX_STORAGE_ORDER_OPTION = (EIGEN_DEFAULT_MATRIX_STORAGE_ORDER_OPTION);
#endif
inline constexpr auto value_EIGEN_FAST_MATH = (EIGEN_FAST_MATH);
inline constexpr auto value_EIGEN_GEMM_TO_COEFFBASED_THRESHOLD = (EIGEN_GEMM_TO_COEFFBASED_THRESHOLD);
#ifdef EIGEN_IDEAL_MAX_ALIGN_BYTES
#define MWRAP_HAS_EIGEN_IDEAL_MAX_ALIGN_BYTES 1
inline constexpr auto value_EIGEN_IDEAL_MAX_ALIGN_BYTES = (EIGEN_IDEAL_MAX_ALIGN_BYTES);
#endif
inline constexpr auto value_EIGEN_LN2 = (EIGEN_LN2);
inline constexpr auto value_EIGEN_LOG2E = (EIGEN_LOG2E);
inline constexpr auto value_EIGEN_MAJOR_VERSION = (EIGEN_MAJOR_VERSION);
#ifdef EIGEN_MAX_ALIGN_BYTES
#define MWRAP_HAS_EIGEN_MAX_ALIGN_BYTES 1
inline constexpr auto value_EIGEN_MAX_ALIGN_BYTES = (EIGEN_MAX_ALIGN_BYTES);
#endif
inline constexpr auto value_EIGEN_MAX_CPP_VER = (EIGEN_MAX_CPP_VER);
#ifdef EIGEN_MAX_STATIC_ALIGN_BYTES
#define MWRAP_HAS_EIGEN_MAX_STATIC_ALIGN_BYTES 1
inline constexpr auto value_EIGEN_MAX_STATIC_ALIGN_BYTES = (EIGEN_MAX_STATIC_ALIGN_BYTES);
#endif
inline constexpr auto value_EIGEN_MINOR_VERSION = (EIGEN_MINOR_VERSION);
#ifdef EIGEN_MIN_ALIGN_BYTES
#define MWRAP_HAS_EIGEN_MIN_ALIGN_BYTES 1
inline constexpr auto value_EIGEN_MIN_ALIGN_BYTES = (EIGEN_MIN_ALIGN_BYTES);
#endif
inline constexpr auto value_EIGEN_PATCH_VERSION = (EIGEN_PATCH_VERSION);
inline constexpr auto value_EIGEN_PI = (EIGEN_PI);
#ifdef EIGEN_PRERELEASE_VERSION
#define MWRAP_HAS_EIGEN_PRERELEASE_VERSION 1
inline constexpr auto value_EIGEN_PRERELEASE_VERSION = (EIGEN_PRERELEASE_VERSION);
#endif
inline constexpr auto value_EIGEN_STACK_ALLOCATION_LIMIT = (EIGEN_STACK_ALLOCATION_LIMIT);
#ifdef EIGEN_TUNE_TRIANGULAR_PANEL_WIDTH
#define MWRAP_HAS_EIGEN_TUNE_TRIANGULAR_PANEL_WIDTH 1
inline constexpr auto value_EIGEN_TUNE_TRIANGULAR_PANEL_WIDTH = (EIGEN_TUNE_TRIANGULAR_PANEL_WIDTH);
#endif
inline constexpr auto value_EIGEN_UNALIGNED_VECTORIZE = (EIGEN_UNALIGNED_VECTORIZE);
inline constexpr auto value_EIGEN_UNROLLING_LIMIT = (EIGEN_UNROLLING_LIMIT);
#ifdef EIGEN_USE_CUSTOM_PLAIN_ASSERT
#define MWRAP_HAS_EIGEN_USE_CUSTOM_PLAIN_ASSERT 1
inline constexpr auto value_EIGEN_USE_CUSTOM_PLAIN_ASSERT = (EIGEN_USE_CUSTOM_PLAIN_ASSERT);
#endif
inline constexpr auto value_EIGEN_VERSION_STRING = (EIGEN_VERSION_STRING);
inline constexpr auto value_EIGEN_WORLD_VERSION = (EIGEN_WORLD_VERSION);
}  // namespace mwrap_eigen_capture

#undef EIGEN_DEFAULT_DENSE_INDEX_TYPE
#undef EIGEN_ARCH_DEFAULT_NUMBER_OF_REGISTERS
#undef EIGEN_BUILD_VERSION
#undef EIGEN_CACHEFRIENDLY_PRODUCT_THRESHOLD
#undef EIGEN_DEFAULT_ALIGN_BYTES
#undef EIGEN_DEFAULT_MATRIX_STORAGE_ORDER_OPTION
#undef EIGEN_FAST_MATH
#undef EIGEN_GEMM_TO_COEFFBASED_THRESHOLD
#undef EIGEN_IDEAL_MAX_ALIGN_BYTES
#undef EIGEN_LN2
#undef EIGEN_LOG2E
#undef EIGEN_MAJOR_VERSION
#undef EIGEN_MAX_ALIGN_BYTES
#undef EIGEN_MAX_CPP_VER
#undef EIGEN_MAX_STATIC_ALIGN_BYTES
#undef EIGEN_MINOR_VERSION
#undef EIGEN_MIN_ALIGN_BYTES
#undef EIGEN_PATCH_VERSION
#undef EIGEN_PI
#undef EIGEN_PRERELEASE_VERSION
#undef EIGEN_STACK_ALLOCATION_LIMIT
#undef EIGEN_TUNE_TRIANGULAR_PANEL_WIDTH
#undef EIGEN_UNALIGNED_VECTORIZE
#undef EIGEN_UNROLLING_LIMIT
#undef EIGEN_USE_CUSTOM_PLAIN_ASSERT
#undef EIGEN_VERSION_STRING
#undef EIGEN_WORLD_VERSION
#undef EIGEN_VERSION_AT_LEAST

export module mcpplibs.mwrap.eigen.macros;

export namespace mcpplibs::mwrap::eigen::macros {
#ifdef MWRAP_HAS_EIGEN_DEFAULT_DENSE_INDEX_TYPE
using EIGEN_DEFAULT_DENSE_INDEX_TYPE = mwrap_eigen_capture::type_EIGEN_DEFAULT_DENSE_INDEX_TYPE;
#undef MWRAP_HAS_EIGEN_DEFAULT_DENSE_INDEX_TYPE
#endif
#ifdef MWRAP_HAS_EIGEN_ARCH_DEFAULT_NUMBER_OF_REGISTERS
inline constexpr auto EIGEN_ARCH_DEFAULT_NUMBER_OF_REGISTERS = mwrap_eigen_capture::value_EIGEN_ARCH_DEFAULT_NUMBER_OF_REGISTERS;
#undef MWRAP_HAS_EIGEN_ARCH_DEFAULT_NUMBER_OF_REGISTERS
#endif
#ifdef MWRAP_HAS_EIGEN_BUILD_VERSION
inline constexpr auto EIGEN_BUILD_VERSION = mwrap_eigen_capture::value_EIGEN_BUILD_VERSION;
#undef MWRAP_HAS_EIGEN_BUILD_VERSION
#endif
inline constexpr auto EIGEN_CACHEFRIENDLY_PRODUCT_THRESHOLD = mwrap_eigen_capture::value_EIGEN_CACHEFRIENDLY_PRODUCT_THRESHOLD;
#ifdef MWRAP_HAS_EIGEN_DEFAULT_ALIGN_BYTES
inline constexpr auto EIGEN_DEFAULT_ALIGN_BYTES = mwrap_eigen_capture::value_EIGEN_DEFAULT_ALIGN_BYTES;
#undef MWRAP_HAS_EIGEN_DEFAULT_ALIGN_BYTES
#endif
#ifdef MWRAP_HAS_EIGEN_DEFAULT_MATRIX_STORAGE_ORDER_OPTION
inline constexpr auto EIGEN_DEFAULT_MATRIX_STORAGE_ORDER_OPTION = mwrap_eigen_capture::value_EIGEN_DEFAULT_MATRIX_STORAGE_ORDER_OPTION;
#undef MWRAP_HAS_EIGEN_DEFAULT_MATRIX_STORAGE_ORDER_OPTION
#endif
inline constexpr auto EIGEN_FAST_MATH = mwrap_eigen_capture::value_EIGEN_FAST_MATH;
inline constexpr auto EIGEN_GEMM_TO_COEFFBASED_THRESHOLD = mwrap_eigen_capture::value_EIGEN_GEMM_TO_COEFFBASED_THRESHOLD;
#ifdef MWRAP_HAS_EIGEN_IDEAL_MAX_ALIGN_BYTES
inline constexpr auto EIGEN_IDEAL_MAX_ALIGN_BYTES = mwrap_eigen_capture::value_EIGEN_IDEAL_MAX_ALIGN_BYTES;
#undef MWRAP_HAS_EIGEN_IDEAL_MAX_ALIGN_BYTES
#endif
inline constexpr auto EIGEN_LN2 = mwrap_eigen_capture::value_EIGEN_LN2;
inline constexpr auto EIGEN_LOG2E = mwrap_eigen_capture::value_EIGEN_LOG2E;
inline constexpr auto EIGEN_MAJOR_VERSION = mwrap_eigen_capture::value_EIGEN_MAJOR_VERSION;
#ifdef MWRAP_HAS_EIGEN_MAX_ALIGN_BYTES
inline constexpr auto EIGEN_MAX_ALIGN_BYTES = mwrap_eigen_capture::value_EIGEN_MAX_ALIGN_BYTES;
#undef MWRAP_HAS_EIGEN_MAX_ALIGN_BYTES
#endif
inline constexpr auto EIGEN_MAX_CPP_VER = mwrap_eigen_capture::value_EIGEN_MAX_CPP_VER;
#ifdef MWRAP_HAS_EIGEN_MAX_STATIC_ALIGN_BYTES
inline constexpr auto EIGEN_MAX_STATIC_ALIGN_BYTES = mwrap_eigen_capture::value_EIGEN_MAX_STATIC_ALIGN_BYTES;
#undef MWRAP_HAS_EIGEN_MAX_STATIC_ALIGN_BYTES
#endif
inline constexpr auto EIGEN_MINOR_VERSION = mwrap_eigen_capture::value_EIGEN_MINOR_VERSION;
#ifdef MWRAP_HAS_EIGEN_MIN_ALIGN_BYTES
inline constexpr auto EIGEN_MIN_ALIGN_BYTES = mwrap_eigen_capture::value_EIGEN_MIN_ALIGN_BYTES;
#undef MWRAP_HAS_EIGEN_MIN_ALIGN_BYTES
#endif
inline constexpr auto EIGEN_PATCH_VERSION = mwrap_eigen_capture::value_EIGEN_PATCH_VERSION;
inline constexpr auto EIGEN_PI = mwrap_eigen_capture::value_EIGEN_PI;
#ifdef MWRAP_HAS_EIGEN_PRERELEASE_VERSION
inline constexpr auto EIGEN_PRERELEASE_VERSION = mwrap_eigen_capture::value_EIGEN_PRERELEASE_VERSION;
#undef MWRAP_HAS_EIGEN_PRERELEASE_VERSION
#endif
inline constexpr auto EIGEN_STACK_ALLOCATION_LIMIT = mwrap_eigen_capture::value_EIGEN_STACK_ALLOCATION_LIMIT;
#ifdef MWRAP_HAS_EIGEN_TUNE_TRIANGULAR_PANEL_WIDTH
inline constexpr auto EIGEN_TUNE_TRIANGULAR_PANEL_WIDTH = mwrap_eigen_capture::value_EIGEN_TUNE_TRIANGULAR_PANEL_WIDTH;
#undef MWRAP_HAS_EIGEN_TUNE_TRIANGULAR_PANEL_WIDTH
#endif
inline constexpr auto EIGEN_UNALIGNED_VECTORIZE = mwrap_eigen_capture::value_EIGEN_UNALIGNED_VECTORIZE;
inline constexpr auto EIGEN_UNROLLING_LIMIT = mwrap_eigen_capture::value_EIGEN_UNROLLING_LIMIT;
#ifdef MWRAP_HAS_EIGEN_USE_CUSTOM_PLAIN_ASSERT
inline constexpr auto EIGEN_USE_CUSTOM_PLAIN_ASSERT = mwrap_eigen_capture::value_EIGEN_USE_CUSTOM_PLAIN_ASSERT;
#undef MWRAP_HAS_EIGEN_USE_CUSTOM_PLAIN_ASSERT
#endif
inline constexpr auto EIGEN_VERSION_STRING = mwrap_eigen_capture::value_EIGEN_VERSION_STRING;
inline constexpr auto EIGEN_WORLD_VERSION = mwrap_eigen_capture::value_EIGEN_WORLD_VERSION;

inline constexpr bool EIGEN_VERSION_AT_LEAST(int x, int y, int z) noexcept {
    return EIGEN_MAJOR_VERSION > x ||
           (EIGEN_MAJOR_VERSION >= x && (EIGEN_MINOR_VERSION > y || (EIGEN_MINOR_VERSION >= y && EIGEN_PATCH_VERSION >= z)));
}
}  // namespace mcpplibs::mwrap::eigen::macros
