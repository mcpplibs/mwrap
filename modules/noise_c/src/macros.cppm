// mcpplibs.mwrap.noise_c.macros — the macros of <noise/protocol.h> under their original names in
// mcpplibs::mwrap::noise_c::macros (a named module cannot export a macro): the algorithm, pattern, role, action and
// error identifiers and the limits as values; NOISE_ID, the NoiseBuffer setters and noise_new as functions with the
// macros' meaning, each argument read once (noise_new takes its type as a template argument: noise_new<T>()).
module;
#include <noise/protocol.h>

namespace mwrap_noise_c_capture {
inline constexpr auto value_NOISE_ACTION_COMPLETE = (NOISE_ACTION_COMPLETE);
inline constexpr auto value_NOISE_ACTION_FAILED = (NOISE_ACTION_FAILED);
inline constexpr auto value_NOISE_ACTION_NONE = (NOISE_ACTION_NONE);
inline constexpr auto value_NOISE_ACTION_READ_MESSAGE = (NOISE_ACTION_READ_MESSAGE);
inline constexpr auto value_NOISE_ACTION_SPLIT = (NOISE_ACTION_SPLIT);
inline constexpr auto value_NOISE_ACTION_WRITE_MESSAGE = (NOISE_ACTION_WRITE_MESSAGE);
inline constexpr auto value_NOISE_CIPHER_AESGCM = (NOISE_CIPHER_AESGCM);
inline constexpr auto value_NOISE_CIPHER_CATEGORY = (NOISE_CIPHER_CATEGORY);
inline constexpr auto value_NOISE_CIPHER_CHACHAPOLY = (NOISE_CIPHER_CHACHAPOLY);
inline constexpr auto value_NOISE_CIPHER_NONE = (NOISE_CIPHER_NONE);
inline constexpr auto value_NOISE_DH_CATEGORY = (NOISE_DH_CATEGORY);
inline constexpr auto value_NOISE_DH_CURVE25519 = (NOISE_DH_CURVE25519);
inline constexpr auto value_NOISE_DH_CURVE448 = (NOISE_DH_CURVE448);
inline constexpr auto value_NOISE_DH_NEWHOPE = (NOISE_DH_NEWHOPE);
inline constexpr auto value_NOISE_DH_NONE = (NOISE_DH_NONE);
inline constexpr auto value_NOISE_ERROR_INVALID_FORMAT = (NOISE_ERROR_INVALID_FORMAT);
inline constexpr auto value_NOISE_ERROR_INVALID_LENGTH = (NOISE_ERROR_INVALID_LENGTH);
inline constexpr auto value_NOISE_ERROR_INVALID_NONCE = (NOISE_ERROR_INVALID_NONCE);
inline constexpr auto value_NOISE_ERROR_INVALID_PARAM = (NOISE_ERROR_INVALID_PARAM);
inline constexpr auto value_NOISE_ERROR_INVALID_PRIVATE_KEY = (NOISE_ERROR_INVALID_PRIVATE_KEY);
inline constexpr auto value_NOISE_ERROR_INVALID_PUBLIC_KEY = (NOISE_ERROR_INVALID_PUBLIC_KEY);
inline constexpr auto value_NOISE_ERROR_INVALID_SIGNATURE = (NOISE_ERROR_INVALID_SIGNATURE);
inline constexpr auto value_NOISE_ERROR_INVALID_STATE = (NOISE_ERROR_INVALID_STATE);
inline constexpr auto value_NOISE_ERROR_LOCAL_KEY_REQUIRED = (NOISE_ERROR_LOCAL_KEY_REQUIRED);
inline constexpr auto value_NOISE_ERROR_MAC_FAILURE = (NOISE_ERROR_MAC_FAILURE);
inline constexpr auto value_NOISE_ERROR_NONE = (NOISE_ERROR_NONE);
inline constexpr auto value_NOISE_ERROR_NOT_APPLICABLE = (NOISE_ERROR_NOT_APPLICABLE);
inline constexpr auto value_NOISE_ERROR_NO_MEMORY = (NOISE_ERROR_NO_MEMORY);
inline constexpr auto value_NOISE_ERROR_PSK_REQUIRED = (NOISE_ERROR_PSK_REQUIRED);
inline constexpr auto value_NOISE_ERROR_REMOTE_KEY_REQUIRED = (NOISE_ERROR_REMOTE_KEY_REQUIRED);
inline constexpr auto value_NOISE_ERROR_SYSTEM = (NOISE_ERROR_SYSTEM);
inline constexpr auto value_NOISE_ERROR_UNKNOWN_ID = (NOISE_ERROR_UNKNOWN_ID);
inline constexpr auto value_NOISE_ERROR_UNKNOWN_NAME = (NOISE_ERROR_UNKNOWN_NAME);
inline constexpr auto value_NOISE_FINGERPRINT_BASIC = (NOISE_FINGERPRINT_BASIC);
inline constexpr auto value_NOISE_FINGERPRINT_FULL = (NOISE_FINGERPRINT_FULL);
inline constexpr auto value_NOISE_HASH_BLAKE2b = (NOISE_HASH_BLAKE2b);
inline constexpr auto value_NOISE_HASH_BLAKE2s = (NOISE_HASH_BLAKE2s);
inline constexpr auto value_NOISE_HASH_CATEGORY = (NOISE_HASH_CATEGORY);
inline constexpr auto value_NOISE_HASH_NONE = (NOISE_HASH_NONE);
inline constexpr auto value_NOISE_HASH_SHA256 = (NOISE_HASH_SHA256);
inline constexpr auto value_NOISE_HASH_SHA512 = (NOISE_HASH_SHA512);
inline constexpr auto value_NOISE_MAX_FINGERPRINT_LEN = (NOISE_MAX_FINGERPRINT_LEN);
inline constexpr auto value_NOISE_MAX_PAYLOAD_LEN = (NOISE_MAX_PAYLOAD_LEN);
inline constexpr auto value_NOISE_MAX_PROTOCOL_NAME = (NOISE_MAX_PROTOCOL_NAME);
inline constexpr auto value_NOISE_PADDING_RANDOM = (NOISE_PADDING_RANDOM);
inline constexpr auto value_NOISE_PADDING_ZERO = (NOISE_PADDING_ZERO);
inline constexpr auto value_NOISE_PATTERN_CATEGORY = (NOISE_PATTERN_CATEGORY);
inline constexpr auto value_NOISE_PATTERN_IK = (NOISE_PATTERN_IK);
inline constexpr auto value_NOISE_PATTERN_IK_HFS = (NOISE_PATTERN_IK_HFS);
inline constexpr auto value_NOISE_PATTERN_IK_NOIDH = (NOISE_PATTERN_IK_NOIDH);
inline constexpr auto value_NOISE_PATTERN_IK_NOIDH_HFS = (NOISE_PATTERN_IK_NOIDH_HFS);
inline constexpr auto value_NOISE_PATTERN_IN = (NOISE_PATTERN_IN);
inline constexpr auto value_NOISE_PATTERN_IN_HFS = (NOISE_PATTERN_IN_HFS);
inline constexpr auto value_NOISE_PATTERN_IX = (NOISE_PATTERN_IX);
inline constexpr auto value_NOISE_PATTERN_IX_HFS = (NOISE_PATTERN_IX_HFS);
inline constexpr auto value_NOISE_PATTERN_IX_NOIDH = (NOISE_PATTERN_IX_NOIDH);
inline constexpr auto value_NOISE_PATTERN_IX_NOIDH_HFS = (NOISE_PATTERN_IX_NOIDH_HFS);
inline constexpr auto value_NOISE_PATTERN_K = (NOISE_PATTERN_K);
inline constexpr auto value_NOISE_PATTERN_KK = (NOISE_PATTERN_KK);
inline constexpr auto value_NOISE_PATTERN_KK_HFS = (NOISE_PATTERN_KK_HFS);
inline constexpr auto value_NOISE_PATTERN_KN = (NOISE_PATTERN_KN);
inline constexpr auto value_NOISE_PATTERN_KN_HFS = (NOISE_PATTERN_KN_HFS);
inline constexpr auto value_NOISE_PATTERN_KX = (NOISE_PATTERN_KX);
inline constexpr auto value_NOISE_PATTERN_KX_HFS = (NOISE_PATTERN_KX_HFS);
inline constexpr auto value_NOISE_PATTERN_KX_NOIDH = (NOISE_PATTERN_KX_NOIDH);
inline constexpr auto value_NOISE_PATTERN_KX_NOIDH_HFS = (NOISE_PATTERN_KX_NOIDH_HFS);
inline constexpr auto value_NOISE_PATTERN_N = (NOISE_PATTERN_N);
inline constexpr auto value_NOISE_PATTERN_NK = (NOISE_PATTERN_NK);
inline constexpr auto value_NOISE_PATTERN_NK_HFS = (NOISE_PATTERN_NK_HFS);
inline constexpr auto value_NOISE_PATTERN_NN = (NOISE_PATTERN_NN);
inline constexpr auto value_NOISE_PATTERN_NN_HFS = (NOISE_PATTERN_NN_HFS);
inline constexpr auto value_NOISE_PATTERN_NONE = (NOISE_PATTERN_NONE);
inline constexpr auto value_NOISE_PATTERN_NX = (NOISE_PATTERN_NX);
inline constexpr auto value_NOISE_PATTERN_NX_HFS = (NOISE_PATTERN_NX_HFS);
inline constexpr auto value_NOISE_PATTERN_NX_NOIDH = (NOISE_PATTERN_NX_NOIDH);
inline constexpr auto value_NOISE_PATTERN_NX_NOIDH_HFS = (NOISE_PATTERN_NX_NOIDH_HFS);
inline constexpr auto value_NOISE_PATTERN_X = (NOISE_PATTERN_X);
inline constexpr auto value_NOISE_PATTERN_XK = (NOISE_PATTERN_XK);
inline constexpr auto value_NOISE_PATTERN_XK_HFS = (NOISE_PATTERN_XK_HFS);
inline constexpr auto value_NOISE_PATTERN_XN = (NOISE_PATTERN_XN);
inline constexpr auto value_NOISE_PATTERN_XN_HFS = (NOISE_PATTERN_XN_HFS);
inline constexpr auto value_NOISE_PATTERN_XX = (NOISE_PATTERN_XX);
inline constexpr auto value_NOISE_PATTERN_XX_FALLBACK = (NOISE_PATTERN_XX_FALLBACK);
inline constexpr auto value_NOISE_PATTERN_XX_FALLBACK_HFS = (NOISE_PATTERN_XX_FALLBACK_HFS);
inline constexpr auto value_NOISE_PATTERN_XX_HFS = (NOISE_PATTERN_XX_HFS);
inline constexpr auto value_NOISE_PATTERN_XX_NOIDH = (NOISE_PATTERN_XX_NOIDH);
inline constexpr auto value_NOISE_PATTERN_XX_NOIDH_HFS = (NOISE_PATTERN_XX_NOIDH_HFS);
inline constexpr auto value_NOISE_PATTERN_X_NOIDH = (NOISE_PATTERN_X_NOIDH);
inline constexpr auto value_NOISE_PREFIX_CATEGORY = (NOISE_PREFIX_CATEGORY);
inline constexpr auto value_NOISE_PREFIX_NONE = (NOISE_PREFIX_NONE);
inline constexpr auto value_NOISE_PREFIX_PSK = (NOISE_PREFIX_PSK);
inline constexpr auto value_NOISE_PREFIX_STANDARD = (NOISE_PREFIX_STANDARD);
inline constexpr auto value_NOISE_ROLE_INITIATOR = (NOISE_ROLE_INITIATOR);
inline constexpr auto value_NOISE_ROLE_RESPONDER = (NOISE_ROLE_RESPONDER);
inline constexpr auto value_NOISE_SIGN_CATEGORY = (NOISE_SIGN_CATEGORY);
inline constexpr auto value_NOISE_SIGN_ED25519 = (NOISE_SIGN_ED25519);
inline constexpr auto value_NOISE_SIGN_NONE = (NOISE_SIGN_NONE);
}  // namespace mwrap_noise_c_capture

#undef NOISE_ACTION_COMPLETE
#undef NOISE_ACTION_FAILED
#undef NOISE_ACTION_NONE
#undef NOISE_ACTION_READ_MESSAGE
#undef NOISE_ACTION_SPLIT
#undef NOISE_ACTION_WRITE_MESSAGE
#undef NOISE_CIPHER_AESGCM
#undef NOISE_CIPHER_CATEGORY
#undef NOISE_CIPHER_CHACHAPOLY
#undef NOISE_CIPHER_NONE
#undef NOISE_DH_CATEGORY
#undef NOISE_DH_CURVE25519
#undef NOISE_DH_CURVE448
#undef NOISE_DH_NEWHOPE
#undef NOISE_DH_NONE
#undef NOISE_ERROR_INVALID_FORMAT
#undef NOISE_ERROR_INVALID_LENGTH
#undef NOISE_ERROR_INVALID_NONCE
#undef NOISE_ERROR_INVALID_PARAM
#undef NOISE_ERROR_INVALID_PRIVATE_KEY
#undef NOISE_ERROR_INVALID_PUBLIC_KEY
#undef NOISE_ERROR_INVALID_SIGNATURE
#undef NOISE_ERROR_INVALID_STATE
#undef NOISE_ERROR_LOCAL_KEY_REQUIRED
#undef NOISE_ERROR_MAC_FAILURE
#undef NOISE_ERROR_NONE
#undef NOISE_ERROR_NOT_APPLICABLE
#undef NOISE_ERROR_NO_MEMORY
#undef NOISE_ERROR_PSK_REQUIRED
#undef NOISE_ERROR_REMOTE_KEY_REQUIRED
#undef NOISE_ERROR_SYSTEM
#undef NOISE_ERROR_UNKNOWN_ID
#undef NOISE_ERROR_UNKNOWN_NAME
#undef NOISE_FINGERPRINT_BASIC
#undef NOISE_FINGERPRINT_FULL
#undef NOISE_HASH_BLAKE2b
#undef NOISE_HASH_BLAKE2s
#undef NOISE_HASH_CATEGORY
#undef NOISE_HASH_NONE
#undef NOISE_HASH_SHA256
#undef NOISE_HASH_SHA512
#undef NOISE_MAX_FINGERPRINT_LEN
#undef NOISE_MAX_PAYLOAD_LEN
#undef NOISE_MAX_PROTOCOL_NAME
#undef NOISE_PADDING_RANDOM
#undef NOISE_PADDING_ZERO
#undef NOISE_PATTERN_CATEGORY
#undef NOISE_PATTERN_IK
#undef NOISE_PATTERN_IK_HFS
#undef NOISE_PATTERN_IK_NOIDH
#undef NOISE_PATTERN_IK_NOIDH_HFS
#undef NOISE_PATTERN_IN
#undef NOISE_PATTERN_IN_HFS
#undef NOISE_PATTERN_IX
#undef NOISE_PATTERN_IX_HFS
#undef NOISE_PATTERN_IX_NOIDH
#undef NOISE_PATTERN_IX_NOIDH_HFS
#undef NOISE_PATTERN_K
#undef NOISE_PATTERN_KK
#undef NOISE_PATTERN_KK_HFS
#undef NOISE_PATTERN_KN
#undef NOISE_PATTERN_KN_HFS
#undef NOISE_PATTERN_KX
#undef NOISE_PATTERN_KX_HFS
#undef NOISE_PATTERN_KX_NOIDH
#undef NOISE_PATTERN_KX_NOIDH_HFS
#undef NOISE_PATTERN_N
#undef NOISE_PATTERN_NK
#undef NOISE_PATTERN_NK_HFS
#undef NOISE_PATTERN_NN
#undef NOISE_PATTERN_NN_HFS
#undef NOISE_PATTERN_NONE
#undef NOISE_PATTERN_NX
#undef NOISE_PATTERN_NX_HFS
#undef NOISE_PATTERN_NX_NOIDH
#undef NOISE_PATTERN_NX_NOIDH_HFS
#undef NOISE_PATTERN_X
#undef NOISE_PATTERN_XK
#undef NOISE_PATTERN_XK_HFS
#undef NOISE_PATTERN_XN
#undef NOISE_PATTERN_XN_HFS
#undef NOISE_PATTERN_XX
#undef NOISE_PATTERN_XX_FALLBACK
#undef NOISE_PATTERN_XX_FALLBACK_HFS
#undef NOISE_PATTERN_XX_HFS
#undef NOISE_PATTERN_XX_NOIDH
#undef NOISE_PATTERN_XX_NOIDH_HFS
#undef NOISE_PATTERN_X_NOIDH
#undef NOISE_PREFIX_CATEGORY
#undef NOISE_PREFIX_NONE
#undef NOISE_PREFIX_PSK
#undef NOISE_PREFIX_STANDARD
#undef NOISE_ROLE_INITIATOR
#undef NOISE_ROLE_RESPONDER
#undef NOISE_SIGN_CATEGORY
#undef NOISE_SIGN_ED25519
#undef NOISE_SIGN_NONE
#undef NOISE_ID
#undef noise_buffer_init
#undef noise_buffer_set_output
#undef noise_buffer_set_input
#undef noise_buffer_set_inout
#undef noise_new

export module mcpplibs.mwrap.noise_c.macros;

export namespace mcpplibs::mwrap::noise_c::macros {
inline constexpr auto NOISE_ACTION_COMPLETE = mwrap_noise_c_capture::value_NOISE_ACTION_COMPLETE;
inline constexpr auto NOISE_ACTION_FAILED = mwrap_noise_c_capture::value_NOISE_ACTION_FAILED;
inline constexpr auto NOISE_ACTION_NONE = mwrap_noise_c_capture::value_NOISE_ACTION_NONE;
inline constexpr auto NOISE_ACTION_READ_MESSAGE = mwrap_noise_c_capture::value_NOISE_ACTION_READ_MESSAGE;
inline constexpr auto NOISE_ACTION_SPLIT = mwrap_noise_c_capture::value_NOISE_ACTION_SPLIT;
inline constexpr auto NOISE_ACTION_WRITE_MESSAGE = mwrap_noise_c_capture::value_NOISE_ACTION_WRITE_MESSAGE;
inline constexpr auto NOISE_CIPHER_AESGCM = mwrap_noise_c_capture::value_NOISE_CIPHER_AESGCM;
inline constexpr auto NOISE_CIPHER_CATEGORY = mwrap_noise_c_capture::value_NOISE_CIPHER_CATEGORY;
inline constexpr auto NOISE_CIPHER_CHACHAPOLY = mwrap_noise_c_capture::value_NOISE_CIPHER_CHACHAPOLY;
inline constexpr auto NOISE_CIPHER_NONE = mwrap_noise_c_capture::value_NOISE_CIPHER_NONE;
inline constexpr auto NOISE_DH_CATEGORY = mwrap_noise_c_capture::value_NOISE_DH_CATEGORY;
inline constexpr auto NOISE_DH_CURVE25519 = mwrap_noise_c_capture::value_NOISE_DH_CURVE25519;
inline constexpr auto NOISE_DH_CURVE448 = mwrap_noise_c_capture::value_NOISE_DH_CURVE448;
inline constexpr auto NOISE_DH_NEWHOPE = mwrap_noise_c_capture::value_NOISE_DH_NEWHOPE;
inline constexpr auto NOISE_DH_NONE = mwrap_noise_c_capture::value_NOISE_DH_NONE;
inline constexpr auto NOISE_ERROR_INVALID_FORMAT = mwrap_noise_c_capture::value_NOISE_ERROR_INVALID_FORMAT;
inline constexpr auto NOISE_ERROR_INVALID_LENGTH = mwrap_noise_c_capture::value_NOISE_ERROR_INVALID_LENGTH;
inline constexpr auto NOISE_ERROR_INVALID_NONCE = mwrap_noise_c_capture::value_NOISE_ERROR_INVALID_NONCE;
inline constexpr auto NOISE_ERROR_INVALID_PARAM = mwrap_noise_c_capture::value_NOISE_ERROR_INVALID_PARAM;
inline constexpr auto NOISE_ERROR_INVALID_PRIVATE_KEY = mwrap_noise_c_capture::value_NOISE_ERROR_INVALID_PRIVATE_KEY;
inline constexpr auto NOISE_ERROR_INVALID_PUBLIC_KEY = mwrap_noise_c_capture::value_NOISE_ERROR_INVALID_PUBLIC_KEY;
inline constexpr auto NOISE_ERROR_INVALID_SIGNATURE = mwrap_noise_c_capture::value_NOISE_ERROR_INVALID_SIGNATURE;
inline constexpr auto NOISE_ERROR_INVALID_STATE = mwrap_noise_c_capture::value_NOISE_ERROR_INVALID_STATE;
inline constexpr auto NOISE_ERROR_LOCAL_KEY_REQUIRED = mwrap_noise_c_capture::value_NOISE_ERROR_LOCAL_KEY_REQUIRED;
inline constexpr auto NOISE_ERROR_MAC_FAILURE = mwrap_noise_c_capture::value_NOISE_ERROR_MAC_FAILURE;
inline constexpr auto NOISE_ERROR_NONE = mwrap_noise_c_capture::value_NOISE_ERROR_NONE;
inline constexpr auto NOISE_ERROR_NOT_APPLICABLE = mwrap_noise_c_capture::value_NOISE_ERROR_NOT_APPLICABLE;
inline constexpr auto NOISE_ERROR_NO_MEMORY = mwrap_noise_c_capture::value_NOISE_ERROR_NO_MEMORY;
inline constexpr auto NOISE_ERROR_PSK_REQUIRED = mwrap_noise_c_capture::value_NOISE_ERROR_PSK_REQUIRED;
inline constexpr auto NOISE_ERROR_REMOTE_KEY_REQUIRED = mwrap_noise_c_capture::value_NOISE_ERROR_REMOTE_KEY_REQUIRED;
inline constexpr auto NOISE_ERROR_SYSTEM = mwrap_noise_c_capture::value_NOISE_ERROR_SYSTEM;
inline constexpr auto NOISE_ERROR_UNKNOWN_ID = mwrap_noise_c_capture::value_NOISE_ERROR_UNKNOWN_ID;
inline constexpr auto NOISE_ERROR_UNKNOWN_NAME = mwrap_noise_c_capture::value_NOISE_ERROR_UNKNOWN_NAME;
inline constexpr auto NOISE_FINGERPRINT_BASIC = mwrap_noise_c_capture::value_NOISE_FINGERPRINT_BASIC;
inline constexpr auto NOISE_FINGERPRINT_FULL = mwrap_noise_c_capture::value_NOISE_FINGERPRINT_FULL;
inline constexpr auto NOISE_HASH_BLAKE2b = mwrap_noise_c_capture::value_NOISE_HASH_BLAKE2b;
inline constexpr auto NOISE_HASH_BLAKE2s = mwrap_noise_c_capture::value_NOISE_HASH_BLAKE2s;
inline constexpr auto NOISE_HASH_CATEGORY = mwrap_noise_c_capture::value_NOISE_HASH_CATEGORY;
inline constexpr auto NOISE_HASH_NONE = mwrap_noise_c_capture::value_NOISE_HASH_NONE;
inline constexpr auto NOISE_HASH_SHA256 = mwrap_noise_c_capture::value_NOISE_HASH_SHA256;
inline constexpr auto NOISE_HASH_SHA512 = mwrap_noise_c_capture::value_NOISE_HASH_SHA512;
inline constexpr auto NOISE_MAX_FINGERPRINT_LEN = mwrap_noise_c_capture::value_NOISE_MAX_FINGERPRINT_LEN;
inline constexpr auto NOISE_MAX_PAYLOAD_LEN = mwrap_noise_c_capture::value_NOISE_MAX_PAYLOAD_LEN;
inline constexpr auto NOISE_MAX_PROTOCOL_NAME = mwrap_noise_c_capture::value_NOISE_MAX_PROTOCOL_NAME;
inline constexpr auto NOISE_PADDING_RANDOM = mwrap_noise_c_capture::value_NOISE_PADDING_RANDOM;
inline constexpr auto NOISE_PADDING_ZERO = mwrap_noise_c_capture::value_NOISE_PADDING_ZERO;
inline constexpr auto NOISE_PATTERN_CATEGORY = mwrap_noise_c_capture::value_NOISE_PATTERN_CATEGORY;
inline constexpr auto NOISE_PATTERN_IK = mwrap_noise_c_capture::value_NOISE_PATTERN_IK;
inline constexpr auto NOISE_PATTERN_IK_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_IK_HFS;
inline constexpr auto NOISE_PATTERN_IK_NOIDH = mwrap_noise_c_capture::value_NOISE_PATTERN_IK_NOIDH;
inline constexpr auto NOISE_PATTERN_IK_NOIDH_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_IK_NOIDH_HFS;
inline constexpr auto NOISE_PATTERN_IN = mwrap_noise_c_capture::value_NOISE_PATTERN_IN;
inline constexpr auto NOISE_PATTERN_IN_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_IN_HFS;
inline constexpr auto NOISE_PATTERN_IX = mwrap_noise_c_capture::value_NOISE_PATTERN_IX;
inline constexpr auto NOISE_PATTERN_IX_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_IX_HFS;
inline constexpr auto NOISE_PATTERN_IX_NOIDH = mwrap_noise_c_capture::value_NOISE_PATTERN_IX_NOIDH;
inline constexpr auto NOISE_PATTERN_IX_NOIDH_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_IX_NOIDH_HFS;
inline constexpr auto NOISE_PATTERN_K = mwrap_noise_c_capture::value_NOISE_PATTERN_K;
inline constexpr auto NOISE_PATTERN_KK = mwrap_noise_c_capture::value_NOISE_PATTERN_KK;
inline constexpr auto NOISE_PATTERN_KK_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_KK_HFS;
inline constexpr auto NOISE_PATTERN_KN = mwrap_noise_c_capture::value_NOISE_PATTERN_KN;
inline constexpr auto NOISE_PATTERN_KN_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_KN_HFS;
inline constexpr auto NOISE_PATTERN_KX = mwrap_noise_c_capture::value_NOISE_PATTERN_KX;
inline constexpr auto NOISE_PATTERN_KX_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_KX_HFS;
inline constexpr auto NOISE_PATTERN_KX_NOIDH = mwrap_noise_c_capture::value_NOISE_PATTERN_KX_NOIDH;
inline constexpr auto NOISE_PATTERN_KX_NOIDH_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_KX_NOIDH_HFS;
inline constexpr auto NOISE_PATTERN_N = mwrap_noise_c_capture::value_NOISE_PATTERN_N;
inline constexpr auto NOISE_PATTERN_NK = mwrap_noise_c_capture::value_NOISE_PATTERN_NK;
inline constexpr auto NOISE_PATTERN_NK_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_NK_HFS;
inline constexpr auto NOISE_PATTERN_NN = mwrap_noise_c_capture::value_NOISE_PATTERN_NN;
inline constexpr auto NOISE_PATTERN_NN_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_NN_HFS;
inline constexpr auto NOISE_PATTERN_NONE = mwrap_noise_c_capture::value_NOISE_PATTERN_NONE;
inline constexpr auto NOISE_PATTERN_NX = mwrap_noise_c_capture::value_NOISE_PATTERN_NX;
inline constexpr auto NOISE_PATTERN_NX_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_NX_HFS;
inline constexpr auto NOISE_PATTERN_NX_NOIDH = mwrap_noise_c_capture::value_NOISE_PATTERN_NX_NOIDH;
inline constexpr auto NOISE_PATTERN_NX_NOIDH_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_NX_NOIDH_HFS;
inline constexpr auto NOISE_PATTERN_X = mwrap_noise_c_capture::value_NOISE_PATTERN_X;
inline constexpr auto NOISE_PATTERN_XK = mwrap_noise_c_capture::value_NOISE_PATTERN_XK;
inline constexpr auto NOISE_PATTERN_XK_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_XK_HFS;
inline constexpr auto NOISE_PATTERN_XN = mwrap_noise_c_capture::value_NOISE_PATTERN_XN;
inline constexpr auto NOISE_PATTERN_XN_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_XN_HFS;
inline constexpr auto NOISE_PATTERN_XX = mwrap_noise_c_capture::value_NOISE_PATTERN_XX;
inline constexpr auto NOISE_PATTERN_XX_FALLBACK = mwrap_noise_c_capture::value_NOISE_PATTERN_XX_FALLBACK;
inline constexpr auto NOISE_PATTERN_XX_FALLBACK_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_XX_FALLBACK_HFS;
inline constexpr auto NOISE_PATTERN_XX_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_XX_HFS;
inline constexpr auto NOISE_PATTERN_XX_NOIDH = mwrap_noise_c_capture::value_NOISE_PATTERN_XX_NOIDH;
inline constexpr auto NOISE_PATTERN_XX_NOIDH_HFS = mwrap_noise_c_capture::value_NOISE_PATTERN_XX_NOIDH_HFS;
inline constexpr auto NOISE_PATTERN_X_NOIDH = mwrap_noise_c_capture::value_NOISE_PATTERN_X_NOIDH;
inline constexpr auto NOISE_PREFIX_CATEGORY = mwrap_noise_c_capture::value_NOISE_PREFIX_CATEGORY;
inline constexpr auto NOISE_PREFIX_NONE = mwrap_noise_c_capture::value_NOISE_PREFIX_NONE;
inline constexpr auto NOISE_PREFIX_PSK = mwrap_noise_c_capture::value_NOISE_PREFIX_PSK;
inline constexpr auto NOISE_PREFIX_STANDARD = mwrap_noise_c_capture::value_NOISE_PREFIX_STANDARD;
inline constexpr auto NOISE_ROLE_INITIATOR = mwrap_noise_c_capture::value_NOISE_ROLE_INITIATOR;
inline constexpr auto NOISE_ROLE_RESPONDER = mwrap_noise_c_capture::value_NOISE_ROLE_RESPONDER;
inline constexpr auto NOISE_SIGN_CATEGORY = mwrap_noise_c_capture::value_NOISE_SIGN_CATEGORY;
inline constexpr auto NOISE_SIGN_ED25519 = mwrap_noise_c_capture::value_NOISE_SIGN_ED25519;
inline constexpr auto NOISE_SIGN_NONE = mwrap_noise_c_capture::value_NOISE_SIGN_NONE;

// An identifier from a category letter and a number, as the constants are made.
constexpr int NOISE_ID(char ch, int num) noexcept {
    return (static_cast<int>(ch) << 8) | num;
}

// A buffer: none; to write into (`len` bytes free); to read (`len` bytes); `len` of `max` bytes in place.
inline void noise_buffer_init(NoiseBuffer& buffer) noexcept {
    buffer.data = nullptr, buffer.size = 0, buffer.max_size = 0;
}
inline void noise_buffer_set_output(NoiseBuffer& buffer, uint8_t* ptr, size_t len) noexcept {
    buffer.data = ptr, buffer.size = 0, buffer.max_size = len;
}
inline void noise_buffer_set_input(NoiseBuffer& buffer, uint8_t* ptr, size_t len) noexcept {
    buffer.data = ptr, buffer.size = len, buffer.max_size = len;
}
inline void noise_buffer_set_inout(NoiseBuffer& buffer, uint8_t* ptr, size_t len, size_t max) noexcept {
    buffer.data = ptr, buffer.size = len, buffer.max_size = max;
}

// An object of type T from Noise-C's allocator: zeroed, but for its first size_t, which holds its size (Noise-C's
// objects begin with one); noise_free(object, sizeof(T)) frees it.
template <class T>
T* noise_new() noexcept {
    return static_cast<T*>(noise_new_object(sizeof(T)));
}
}  // namespace mcpplibs::mwrap::noise_c::macros
