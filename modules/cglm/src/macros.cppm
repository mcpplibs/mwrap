// mcpplibs.mwrap.cglm.macros — portable value, shuffle, and alias macros of <cglm/call.h> and
// <cglm/version.h>, under their original names in mcpplibs::mwrap::cglm::macros.
module;
#include <cglm/call.h>
#include <cglm/version.h>

namespace mwrap_cglm_capture {
#ifdef CGLM_ARM64
#define MWRAP_HAS_CGLM_ARM64 1
inline constexpr auto value_CGLM_ARM64 = (CGLM_ARM64);
#endif
#ifdef CGLM_AVX_FP
#define MWRAP_HAS_CGLM_AVX_FP 1
inline constexpr auto value_CGLM_AVX_FP = (CGLM_AVX_FP);
#endif
inline constexpr auto value_CGLM_CLIP_CONTROL_LH_BIT = (CGLM_CLIP_CONTROL_LH_BIT);
inline constexpr auto value_CGLM_CLIP_CONTROL_LH_NO = (CGLM_CLIP_CONTROL_LH_NO);
inline constexpr auto value_CGLM_CLIP_CONTROL_LH_ZO = (CGLM_CLIP_CONTROL_LH_ZO);
inline constexpr auto value_CGLM_CLIP_CONTROL_NO_BIT = (CGLM_CLIP_CONTROL_NO_BIT);
inline constexpr auto value_CGLM_CLIP_CONTROL_RH_BIT = (CGLM_CLIP_CONTROL_RH_BIT);
inline constexpr auto value_CGLM_CLIP_CONTROL_RH_NO = (CGLM_CLIP_CONTROL_RH_NO);
inline constexpr auto value_CGLM_CLIP_CONTROL_RH_ZO = (CGLM_CLIP_CONTROL_RH_ZO);
inline constexpr auto value_CGLM_CLIP_CONTROL_ZO_BIT = (CGLM_CLIP_CONTROL_ZO_BIT);
inline constexpr auto value_CGLM_CONFIG_CLIP_CONTROL = (CGLM_CONFIG_CLIP_CONTROL);
#ifdef CGLM_NEON_FP
#define MWRAP_HAS_CGLM_NEON_FP 1
inline constexpr auto value_CGLM_NEON_FP = (CGLM_NEON_FP);
#endif
#ifdef CGLM_SSE2_FP
#define MWRAP_HAS_CGLM_SSE2_FP 1
inline constexpr auto value_CGLM_SSE2_FP = (CGLM_SSE2_FP);
#endif
#ifdef CGLM_SSE_FP
#define MWRAP_HAS_CGLM_SSE_FP 1
inline constexpr auto value_CGLM_SSE_FP = (CGLM_SSE_FP);
#endif
inline constexpr auto value_CGLM_PI = (CGLM_PI);
inline constexpr auto value_CGLM_PI_2 = (CGLM_PI_2);
inline constexpr auto value_CGLM_PI_4 = (CGLM_PI_4);
inline constexpr auto value_CGLM_VERSION_MAJOR = (CGLM_VERSION_MAJOR);
inline constexpr auto value_CGLM_VERSION_MINOR = (CGLM_VERSION_MINOR);
inline constexpr auto value_CGLM_VERSION_PATCH = (CGLM_VERSION_PATCH);
inline constexpr auto value_GLM_1_PI = (GLM_1_PI);
inline constexpr auto value_GLM_1_PIf = (GLM_1_PIf);
inline constexpr auto value_GLM_1_TAU = (GLM_1_TAU);
inline constexpr auto value_GLM_1_TAUf = (GLM_1_TAUf);
inline constexpr auto value_GLM_2_PI = (GLM_2_PI);
inline constexpr auto value_GLM_2_PIf = (GLM_2_PIf);
inline constexpr auto value_GLM_2_SQRTPI = (GLM_2_SQRTPI);
inline constexpr auto value_GLM_2_SQRTPIf = (GLM_2_SQRTPIf);
inline constexpr auto value_GLM_2_SQRTTAUf = (GLM_2_SQRTTAUf);
inline constexpr auto value_GLM_2_TAU = (GLM_2_TAU);
inline constexpr auto value_GLM_2_TAUf = (GLM_2_TAUf);
inline constexpr auto value_GLM_E = (GLM_E);
inline constexpr auto value_GLM_Ef = (GLM_Ef);
inline constexpr auto value_GLM_FLT_EPSILON = (GLM_FLT_EPSILON);
inline constexpr auto value_GLM_LN10 = (GLM_LN10);
inline constexpr auto value_GLM_LN10f = (GLM_LN10f);
inline constexpr auto value_GLM_LN2 = (GLM_LN2);
inline constexpr auto value_GLM_LN2f = (GLM_LN2f);
inline constexpr auto value_GLM_LOG10E = (GLM_LOG10E);
inline constexpr auto value_GLM_LOG10Ef = (GLM_LOG10Ef);
inline constexpr auto value_GLM_LOG2E = (GLM_LOG2E);
inline constexpr auto value_GLM_LOG2Ef = (GLM_LOG2Ef);
inline constexpr auto value_GLM_PI = (GLM_PI);
inline constexpr auto value_GLM_PI_2 = (GLM_PI_2);
inline constexpr auto value_GLM_PI_2f = (GLM_PI_2f);
inline constexpr auto value_GLM_PI_4 = (GLM_PI_4);
inline constexpr auto value_GLM_PI_4f = (GLM_PI_4f);
inline constexpr auto value_GLM_PIf = (GLM_PIf);
inline constexpr auto value_GLM_SQRT1_2 = (GLM_SQRT1_2);
inline constexpr auto value_GLM_SQRT1_2f = (GLM_SQRT1_2f);
inline constexpr auto value_GLM_SQRT2 = (GLM_SQRT2);
inline constexpr auto value_GLM_SQRT2f = (GLM_SQRT2f);
inline constexpr auto value_GLM_SQRTTAU = (GLM_SQRTTAU);
inline constexpr auto value_GLM_TAU = (GLM_TAU);
inline constexpr auto value_GLM_TAU_2 = (GLM_TAU_2);
inline constexpr auto value_GLM_TAU_2f = (GLM_TAU_2f);
inline constexpr auto value_GLM_TAU_4 = (GLM_TAU_4);
inline constexpr auto value_GLM_TAU_4f = (GLM_TAU_4f);
inline constexpr auto value_GLM_TAUf = (GLM_TAUf);
}  // namespace mwrap_cglm_capture

#undef CGLM_ARM64
#undef CGLM_AVX_FP
#undef CGLM_CLIP_CONTROL_LH_BIT
#undef CGLM_CLIP_CONTROL_LH_NO
#undef CGLM_CLIP_CONTROL_LH_ZO
#undef CGLM_CLIP_CONTROL_NO_BIT
#undef CGLM_CLIP_CONTROL_RH_BIT
#undef CGLM_CLIP_CONTROL_RH_NO
#undef CGLM_CLIP_CONTROL_RH_ZO
#undef CGLM_CLIP_CONTROL_ZO_BIT
#undef CGLM_CONFIG_CLIP_CONTROL
#undef CGLM_NEON_FP
#undef CGLM_SSE2_FP
#undef CGLM_SSE_FP
#undef CGLM_PI
#undef CGLM_PI_2
#undef CGLM_PI_4
#undef CGLM_VERSION_MAJOR
#undef CGLM_VERSION_MINOR
#undef CGLM_VERSION_PATCH
#undef GLM_1_PI
#undef GLM_1_PIf
#undef GLM_1_TAU
#undef GLM_1_TAUf
#undef GLM_2_PI
#undef GLM_2_PIf
#undef GLM_2_SQRTPI
#undef GLM_2_SQRTPIf
#undef GLM_2_SQRTTAUf
#undef GLM_2_TAU
#undef GLM_2_TAUf
#undef GLM_E
#undef GLM_Ef
#undef GLM_FLT_EPSILON
#undef GLM_LN10
#undef GLM_LN10f
#undef GLM_LN2
#undef GLM_LN2f
#undef GLM_LOG10E
#undef GLM_LOG10Ef
#undef GLM_LOG2E
#undef GLM_LOG2Ef
#undef GLM_PI
#undef GLM_PI_2
#undef GLM_PI_2f
#undef GLM_PI_4
#undef GLM_PI_4f
#undef GLM_PIf
#undef GLM_SQRT1_2
#undef GLM_SQRT1_2f
#undef GLM_SQRT2
#undef GLM_SQRT2f
#undef GLM_SQRTTAU
#undef GLM_TAU
#undef GLM_TAU_2
#undef GLM_TAU_2f
#undef GLM_TAU_4
#undef GLM_TAU_4f
#undef GLM_TAUf
#undef GLM_SHUFFLE2
#undef GLM_SHUFFLE3
#undef GLM_SHUFFLE4
#undef glmc_aabb2d_size
#undef glmc_mat3_dup
#undef glmc_mat4_dup
#undef glmc_mat4_udup
#undef glmc_vec3_flipsign
#undef glmc_vec3_flipsign_to
#undef glmc_vec3_inv
#undef glmc_vec3_inv_to
#undef glmc_vec3_step_uni
#undef glmc_vec4_dup
#undef glmc_vec4_dup3
#undef glmc_vec4_flipsign
#undef glmc_vec4_flipsign_to
#undef glmc_vec4_inv
#undef glmc_vec4_inv_to
#undef glmc_vec4_step_uni
#undef glmc_vec_dup

export module mcpplibs.mwrap.cglm.macros;

export namespace mcpplibs::mwrap::cglm::macros {
#ifdef MWRAP_HAS_CGLM_ARM64
inline constexpr auto CGLM_ARM64 = mwrap_cglm_capture::value_CGLM_ARM64;
#undef MWRAP_HAS_CGLM_ARM64
#endif
#ifdef MWRAP_HAS_CGLM_AVX_FP
inline constexpr auto CGLM_AVX_FP = mwrap_cglm_capture::value_CGLM_AVX_FP;
#undef MWRAP_HAS_CGLM_AVX_FP
#endif
inline constexpr auto CGLM_CLIP_CONTROL_LH_BIT = mwrap_cglm_capture::value_CGLM_CLIP_CONTROL_LH_BIT;
inline constexpr auto CGLM_CLIP_CONTROL_LH_NO = mwrap_cglm_capture::value_CGLM_CLIP_CONTROL_LH_NO;
inline constexpr auto CGLM_CLIP_CONTROL_LH_ZO = mwrap_cglm_capture::value_CGLM_CLIP_CONTROL_LH_ZO;
inline constexpr auto CGLM_CLIP_CONTROL_NO_BIT = mwrap_cglm_capture::value_CGLM_CLIP_CONTROL_NO_BIT;
inline constexpr auto CGLM_CLIP_CONTROL_RH_BIT = mwrap_cglm_capture::value_CGLM_CLIP_CONTROL_RH_BIT;
inline constexpr auto CGLM_CLIP_CONTROL_RH_NO = mwrap_cglm_capture::value_CGLM_CLIP_CONTROL_RH_NO;
inline constexpr auto CGLM_CLIP_CONTROL_RH_ZO = mwrap_cglm_capture::value_CGLM_CLIP_CONTROL_RH_ZO;
inline constexpr auto CGLM_CLIP_CONTROL_ZO_BIT = mwrap_cglm_capture::value_CGLM_CLIP_CONTROL_ZO_BIT;
inline constexpr auto CGLM_CONFIG_CLIP_CONTROL = mwrap_cglm_capture::value_CGLM_CONFIG_CLIP_CONTROL;
#ifdef MWRAP_HAS_CGLM_NEON_FP
inline constexpr auto CGLM_NEON_FP = mwrap_cglm_capture::value_CGLM_NEON_FP;
#undef MWRAP_HAS_CGLM_NEON_FP
#endif
#ifdef MWRAP_HAS_CGLM_SSE2_FP
inline constexpr auto CGLM_SSE2_FP = mwrap_cglm_capture::value_CGLM_SSE2_FP;
#undef MWRAP_HAS_CGLM_SSE2_FP
#endif
#ifdef MWRAP_HAS_CGLM_SSE_FP
inline constexpr auto CGLM_SSE_FP = mwrap_cglm_capture::value_CGLM_SSE_FP;
#undef MWRAP_HAS_CGLM_SSE_FP
#endif
inline constexpr auto CGLM_PI = mwrap_cglm_capture::value_CGLM_PI;
inline constexpr auto CGLM_PI_2 = mwrap_cglm_capture::value_CGLM_PI_2;
inline constexpr auto CGLM_PI_4 = mwrap_cglm_capture::value_CGLM_PI_4;
inline constexpr auto CGLM_VERSION_MAJOR = mwrap_cglm_capture::value_CGLM_VERSION_MAJOR;
inline constexpr auto CGLM_VERSION_MINOR = mwrap_cglm_capture::value_CGLM_VERSION_MINOR;
inline constexpr auto CGLM_VERSION_PATCH = mwrap_cglm_capture::value_CGLM_VERSION_PATCH;
inline constexpr auto GLM_1_PI = mwrap_cglm_capture::value_GLM_1_PI;
inline constexpr auto GLM_1_PIf = mwrap_cglm_capture::value_GLM_1_PIf;
inline constexpr auto GLM_1_TAU = mwrap_cglm_capture::value_GLM_1_TAU;
inline constexpr auto GLM_1_TAUf = mwrap_cglm_capture::value_GLM_1_TAUf;
inline constexpr auto GLM_2_PI = mwrap_cglm_capture::value_GLM_2_PI;
inline constexpr auto GLM_2_PIf = mwrap_cglm_capture::value_GLM_2_PIf;
inline constexpr auto GLM_2_SQRTPI = mwrap_cglm_capture::value_GLM_2_SQRTPI;
inline constexpr auto GLM_2_SQRTPIf = mwrap_cglm_capture::value_GLM_2_SQRTPIf;
inline constexpr auto GLM_2_SQRTTAUf = mwrap_cglm_capture::value_GLM_2_SQRTTAUf;
inline constexpr auto GLM_2_TAU = mwrap_cglm_capture::value_GLM_2_TAU;
inline constexpr auto GLM_2_TAUf = mwrap_cglm_capture::value_GLM_2_TAUf;
inline constexpr auto GLM_E = mwrap_cglm_capture::value_GLM_E;
inline constexpr auto GLM_Ef = mwrap_cglm_capture::value_GLM_Ef;
inline constexpr auto GLM_FLT_EPSILON = mwrap_cglm_capture::value_GLM_FLT_EPSILON;
inline constexpr auto GLM_LN10 = mwrap_cglm_capture::value_GLM_LN10;
inline constexpr auto GLM_LN10f = mwrap_cglm_capture::value_GLM_LN10f;
inline constexpr auto GLM_LN2 = mwrap_cglm_capture::value_GLM_LN2;
inline constexpr auto GLM_LN2f = mwrap_cglm_capture::value_GLM_LN2f;
inline constexpr auto GLM_LOG10E = mwrap_cglm_capture::value_GLM_LOG10E;
inline constexpr auto GLM_LOG10Ef = mwrap_cglm_capture::value_GLM_LOG10Ef;
inline constexpr auto GLM_LOG2E = mwrap_cglm_capture::value_GLM_LOG2E;
inline constexpr auto GLM_LOG2Ef = mwrap_cglm_capture::value_GLM_LOG2Ef;
inline constexpr auto GLM_PI = mwrap_cglm_capture::value_GLM_PI;
inline constexpr auto GLM_PI_2 = mwrap_cglm_capture::value_GLM_PI_2;
inline constexpr auto GLM_PI_2f = mwrap_cglm_capture::value_GLM_PI_2f;
inline constexpr auto GLM_PI_4 = mwrap_cglm_capture::value_GLM_PI_4;
inline constexpr auto GLM_PI_4f = mwrap_cglm_capture::value_GLM_PI_4f;
inline constexpr auto GLM_PIf = mwrap_cglm_capture::value_GLM_PIf;
inline constexpr auto GLM_SQRT1_2 = mwrap_cglm_capture::value_GLM_SQRT1_2;
inline constexpr auto GLM_SQRT1_2f = mwrap_cglm_capture::value_GLM_SQRT1_2f;
inline constexpr auto GLM_SQRT2 = mwrap_cglm_capture::value_GLM_SQRT2;
inline constexpr auto GLM_SQRT2f = mwrap_cglm_capture::value_GLM_SQRT2f;
inline constexpr auto GLM_SQRTTAU = mwrap_cglm_capture::value_GLM_SQRTTAU;
inline constexpr auto GLM_TAU = mwrap_cglm_capture::value_GLM_TAU;
inline constexpr auto GLM_TAU_2 = mwrap_cglm_capture::value_GLM_TAU_2;
inline constexpr auto GLM_TAU_2f = mwrap_cglm_capture::value_GLM_TAU_2f;
inline constexpr auto GLM_TAU_4 = mwrap_cglm_capture::value_GLM_TAU_4;
inline constexpr auto GLM_TAU_4f = mwrap_cglm_capture::value_GLM_TAU_4f;
inline constexpr auto GLM_TAUf = mwrap_cglm_capture::value_GLM_TAUf;

inline constexpr int GLM_SHUFFLE2(int y, int x) noexcept { return (y << 2) | x; }
inline constexpr int GLM_SHUFFLE3(int z, int y, int x) noexcept { return (z << 4) | (y << 2) | x; }
inline constexpr int GLM_SHUFFLE4(int z, int y, int x, int w) noexcept { return (z << 6) | (y << 4) | (x << 2) | w; }

inline float glmc_aabb2d_size(vec2 aabb[2]) { return ::glmc_aabb2d_diag(aabb); }
inline void glmc_mat3_dup(mat3 mat, mat3 dest) { ::glmc_mat3_copy(mat, dest); }
inline void glmc_mat4_dup(mat4 mat, mat4 dest) { ::glmc_mat4_copy(mat, dest); }
inline void glmc_mat4_udup(mat4 mat, mat4 dest) { ::glmc_mat4_ucopy(mat, dest); }
inline void glmc_vec3_flipsign(vec3 v) { ::glmc_vec3_negate(v); }
inline void glmc_vec3_flipsign_to(vec3 v, vec3 dest) { ::glmc_vec3_negate_to(v, dest); }
inline void glmc_vec3_inv(vec3 v) { ::glmc_vec3_negate(v); }
inline void glmc_vec3_inv_to(vec3 v, vec3 dest) { ::glmc_vec3_negate_to(v, dest); }
inline void glmc_vec3_step_uni(float edge, vec3 x, vec3 dest) { ::glmc_vec3_steps(edge, x, dest); }
inline void glmc_vec4_dup(vec4 v, vec4 dest) { ::glmc_vec4_copy(v, dest); }
inline void glmc_vec4_dup3(vec4 v, vec3 dest) { ::glmc_vec4_copy3(v, dest); }
inline void glmc_vec4_flipsign(vec4 v) { ::glmc_vec4_negate(v); }
inline void glmc_vec4_flipsign_to(vec4 v, vec4 dest) { ::glmc_vec4_negate_to(v, dest); }
inline void glmc_vec4_inv(vec4 v) { ::glmc_vec4_negate(v); }
inline void glmc_vec4_inv_to(vec4 v, vec4 dest) { ::glmc_vec4_negate_to(v, dest); }
inline void glmc_vec4_step_uni(float edge, vec4 x, vec4 dest) { ::glmc_vec4_steps(edge, x, dest); }
inline void glmc_vec_dup(vec3 v, vec3 dest) { ::glmc_vec3_copy(v, dest); }
}  // namespace mcpplibs::mwrap::cglm::macros
