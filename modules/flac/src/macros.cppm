// mcpplibs.mwrap.flac.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::flac::macros (a named module cannot export a macro).
// Review every line: a macro that is not a constant expression needs `inline const`, one
// that is not a value at all moves to [skip] in surface.toml with its reason.
module;
#ifndef FLAC__NO_DLL
#define FLAC__NO_DLL
#endif
#include <FLAC/all.h>
#include <FLAC/assert.h>
#include <FLAC/callback.h>
#include <FLAC/export.h>
#include <FLAC/format.h>
#include <FLAC/metadata.h>
#include <FLAC/ordinals.h>
#include <FLAC/stream_decoder.h>
#include <FLAC/stream_encoder.h>

namespace mwrap_flac_capture {
inline constexpr auto value_FLAC_API_VERSION_AGE = (FLAC_API_VERSION_AGE);
inline constexpr auto value_FLAC_API_VERSION_CURRENT = (FLAC_API_VERSION_CURRENT);
inline constexpr auto value_FLAC_API_VERSION_REVISION = (FLAC_API_VERSION_REVISION);
inline constexpr auto value_FLAC__MAX_BITS_PER_SAMPLE = (FLAC__MAX_BITS_PER_SAMPLE);
inline constexpr auto value_FLAC__MAX_BLOCK_SIZE = (FLAC__MAX_BLOCK_SIZE);
inline constexpr auto value_FLAC__MAX_CHANNELS = (FLAC__MAX_CHANNELS);
inline constexpr auto value_FLAC__MAX_FIXED_ORDER = (FLAC__MAX_FIXED_ORDER);
inline constexpr auto value_FLAC__MAX_LPC_ORDER = (FLAC__MAX_LPC_ORDER);
inline constexpr auto value_FLAC__MAX_METADATA_TYPE_CODE = (FLAC__MAX_METADATA_TYPE_CODE);
inline constexpr auto value_FLAC__MAX_QLP_COEFF_PRECISION = (FLAC__MAX_QLP_COEFF_PRECISION);
inline constexpr auto value_FLAC__MAX_RICE_PARTITION_ORDER = (FLAC__MAX_RICE_PARTITION_ORDER);
inline constexpr auto value_FLAC__MAX_SAMPLE_RATE = (FLAC__MAX_SAMPLE_RATE);
inline constexpr auto value_FLAC__MIN_BITS_PER_SAMPLE = (FLAC__MIN_BITS_PER_SAMPLE);
inline constexpr auto value_FLAC__MIN_BLOCK_SIZE = (FLAC__MIN_BLOCK_SIZE);
inline constexpr auto value_FLAC__MIN_QLP_COEFF_PRECISION = (FLAC__MIN_QLP_COEFF_PRECISION);
inline constexpr auto value_FLAC__REFERENCE_CODEC_MAX_BITS_PER_SAMPLE = (FLAC__REFERENCE_CODEC_MAX_BITS_PER_SAMPLE);
inline constexpr auto value_FLAC__STREAM_DECODER_GET_LINK_LENGTHS_INVALID = (FLAC__STREAM_DECODER_GET_LINK_LENGTHS_INVALID);
inline constexpr auto value_FLAC__STREAM_DECODER_GET_LINK_LENGTHS_MEMORY_ALLOCATION_ERROR = (FLAC__STREAM_DECODER_GET_LINK_LENGTHS_MEMORY_ALLOCATION_ERROR);
inline constexpr auto value_FLAC__STREAM_DECODER_GET_LINK_LENGTHS_NOT_INDEXED = (FLAC__STREAM_DECODER_GET_LINK_LENGTHS_NOT_INDEXED);
inline constexpr auto value_FLAC__STREAM_ENCODER_SET_NUM_THREADS_ALREADY_INITIALIZED = (FLAC__STREAM_ENCODER_SET_NUM_THREADS_ALREADY_INITIALIZED);
inline constexpr auto value_FLAC__STREAM_ENCODER_SET_NUM_THREADS_NOT_COMPILED_WITH_MULTITHREADING_ENABLED = (FLAC__STREAM_ENCODER_SET_NUM_THREADS_NOT_COMPILED_WITH_MULTITHREADING_ENABLED);
inline constexpr auto value_FLAC__STREAM_ENCODER_SET_NUM_THREADS_OK = (FLAC__STREAM_ENCODER_SET_NUM_THREADS_OK);
inline constexpr auto value_FLAC__STREAM_ENCODER_SET_NUM_THREADS_TOO_MANY_THREADS = (FLAC__STREAM_ENCODER_SET_NUM_THREADS_TOO_MANY_THREADS);
inline constexpr auto value_FLAC__STREAM_METADATA_HEADER_LENGTH = (FLAC__STREAM_METADATA_HEADER_LENGTH);
inline constexpr auto value_FLAC__STREAM_METADATA_SEEKPOINT_LENGTH = (FLAC__STREAM_METADATA_SEEKPOINT_LENGTH);
inline constexpr auto value_FLAC__STREAM_METADATA_STREAMINFO_LENGTH = (FLAC__STREAM_METADATA_STREAMINFO_LENGTH);
inline constexpr auto value_FLAC__STREAM_SYNC_LENGTH = (FLAC__STREAM_SYNC_LENGTH);
inline constexpr auto value_FLAC__SUBSET_MAX_BLOCK_SIZE_48000HZ = (FLAC__SUBSET_MAX_BLOCK_SIZE_48000HZ);
inline constexpr auto value_FLAC__SUBSET_MAX_LPC_ORDER_48000HZ = (FLAC__SUBSET_MAX_LPC_ORDER_48000HZ);
inline constexpr auto value_FLAC__SUBSET_MAX_RICE_PARTITION_ORDER = (FLAC__SUBSET_MAX_RICE_PARTITION_ORDER);
}  // namespace mwrap_flac_capture

#undef FLAC_API_VERSION_AGE
#undef FLAC_API_VERSION_CURRENT
#undef FLAC_API_VERSION_REVISION
#undef FLAC__MAX_BITS_PER_SAMPLE
#undef FLAC__MAX_BLOCK_SIZE
#undef FLAC__MAX_CHANNELS
#undef FLAC__MAX_FIXED_ORDER
#undef FLAC__MAX_LPC_ORDER
#undef FLAC__MAX_METADATA_TYPE_CODE
#undef FLAC__MAX_QLP_COEFF_PRECISION
#undef FLAC__MAX_RICE_PARTITION_ORDER
#undef FLAC__MAX_SAMPLE_RATE
#undef FLAC__MIN_BITS_PER_SAMPLE
#undef FLAC__MIN_BLOCK_SIZE
#undef FLAC__MIN_QLP_COEFF_PRECISION
#undef FLAC__REFERENCE_CODEC_MAX_BITS_PER_SAMPLE
#undef FLAC__STREAM_DECODER_GET_LINK_LENGTHS_INVALID
#undef FLAC__STREAM_DECODER_GET_LINK_LENGTHS_MEMORY_ALLOCATION_ERROR
#undef FLAC__STREAM_DECODER_GET_LINK_LENGTHS_NOT_INDEXED
#undef FLAC__STREAM_ENCODER_SET_NUM_THREADS_ALREADY_INITIALIZED
#undef FLAC__STREAM_ENCODER_SET_NUM_THREADS_NOT_COMPILED_WITH_MULTITHREADING_ENABLED
#undef FLAC__STREAM_ENCODER_SET_NUM_THREADS_OK
#undef FLAC__STREAM_ENCODER_SET_NUM_THREADS_TOO_MANY_THREADS
#undef FLAC__STREAM_METADATA_HEADER_LENGTH
#undef FLAC__STREAM_METADATA_SEEKPOINT_LENGTH
#undef FLAC__STREAM_METADATA_STREAMINFO_LENGTH
#undef FLAC__STREAM_SYNC_LENGTH
#undef FLAC__SUBSET_MAX_BLOCK_SIZE_48000HZ
#undef FLAC__SUBSET_MAX_LPC_ORDER_48000HZ
#undef FLAC__SUBSET_MAX_RICE_PARTITION_ORDER

export module mcpplibs.mwrap.flac.macros;

export namespace mcpplibs::mwrap::flac::macros {
inline constexpr auto FLAC_API_VERSION_AGE = mwrap_flac_capture::value_FLAC_API_VERSION_AGE;
inline constexpr auto FLAC_API_VERSION_CURRENT = mwrap_flac_capture::value_FLAC_API_VERSION_CURRENT;
inline constexpr auto FLAC_API_VERSION_REVISION = mwrap_flac_capture::value_FLAC_API_VERSION_REVISION;
inline constexpr auto FLAC__MAX_BITS_PER_SAMPLE = mwrap_flac_capture::value_FLAC__MAX_BITS_PER_SAMPLE;
inline constexpr auto FLAC__MAX_BLOCK_SIZE = mwrap_flac_capture::value_FLAC__MAX_BLOCK_SIZE;
inline constexpr auto FLAC__MAX_CHANNELS = mwrap_flac_capture::value_FLAC__MAX_CHANNELS;
inline constexpr auto FLAC__MAX_FIXED_ORDER = mwrap_flac_capture::value_FLAC__MAX_FIXED_ORDER;
inline constexpr auto FLAC__MAX_LPC_ORDER = mwrap_flac_capture::value_FLAC__MAX_LPC_ORDER;
inline constexpr auto FLAC__MAX_METADATA_TYPE_CODE = mwrap_flac_capture::value_FLAC__MAX_METADATA_TYPE_CODE;
inline constexpr auto FLAC__MAX_QLP_COEFF_PRECISION = mwrap_flac_capture::value_FLAC__MAX_QLP_COEFF_PRECISION;
inline constexpr auto FLAC__MAX_RICE_PARTITION_ORDER = mwrap_flac_capture::value_FLAC__MAX_RICE_PARTITION_ORDER;
inline constexpr auto FLAC__MAX_SAMPLE_RATE = mwrap_flac_capture::value_FLAC__MAX_SAMPLE_RATE;
inline constexpr auto FLAC__MIN_BITS_PER_SAMPLE = mwrap_flac_capture::value_FLAC__MIN_BITS_PER_SAMPLE;
inline constexpr auto FLAC__MIN_BLOCK_SIZE = mwrap_flac_capture::value_FLAC__MIN_BLOCK_SIZE;
inline constexpr auto FLAC__MIN_QLP_COEFF_PRECISION = mwrap_flac_capture::value_FLAC__MIN_QLP_COEFF_PRECISION;
inline constexpr auto FLAC__REFERENCE_CODEC_MAX_BITS_PER_SAMPLE = mwrap_flac_capture::value_FLAC__REFERENCE_CODEC_MAX_BITS_PER_SAMPLE;
inline constexpr auto FLAC__STREAM_DECODER_GET_LINK_LENGTHS_INVALID = mwrap_flac_capture::value_FLAC__STREAM_DECODER_GET_LINK_LENGTHS_INVALID;
inline constexpr auto FLAC__STREAM_DECODER_GET_LINK_LENGTHS_MEMORY_ALLOCATION_ERROR = mwrap_flac_capture::value_FLAC__STREAM_DECODER_GET_LINK_LENGTHS_MEMORY_ALLOCATION_ERROR;
inline constexpr auto FLAC__STREAM_DECODER_GET_LINK_LENGTHS_NOT_INDEXED = mwrap_flac_capture::value_FLAC__STREAM_DECODER_GET_LINK_LENGTHS_NOT_INDEXED;
inline constexpr auto FLAC__STREAM_ENCODER_SET_NUM_THREADS_ALREADY_INITIALIZED = mwrap_flac_capture::value_FLAC__STREAM_ENCODER_SET_NUM_THREADS_ALREADY_INITIALIZED;
inline constexpr auto FLAC__STREAM_ENCODER_SET_NUM_THREADS_NOT_COMPILED_WITH_MULTITHREADING_ENABLED = mwrap_flac_capture::value_FLAC__STREAM_ENCODER_SET_NUM_THREADS_NOT_COMPILED_WITH_MULTITHREADING_ENABLED;
inline constexpr auto FLAC__STREAM_ENCODER_SET_NUM_THREADS_OK = mwrap_flac_capture::value_FLAC__STREAM_ENCODER_SET_NUM_THREADS_OK;
inline constexpr auto FLAC__STREAM_ENCODER_SET_NUM_THREADS_TOO_MANY_THREADS = mwrap_flac_capture::value_FLAC__STREAM_ENCODER_SET_NUM_THREADS_TOO_MANY_THREADS;
inline constexpr auto FLAC__STREAM_METADATA_HEADER_LENGTH = mwrap_flac_capture::value_FLAC__STREAM_METADATA_HEADER_LENGTH;
inline constexpr auto FLAC__STREAM_METADATA_SEEKPOINT_LENGTH = mwrap_flac_capture::value_FLAC__STREAM_METADATA_SEEKPOINT_LENGTH;
inline constexpr auto FLAC__STREAM_METADATA_STREAMINFO_LENGTH = mwrap_flac_capture::value_FLAC__STREAM_METADATA_STREAMINFO_LENGTH;
inline constexpr auto FLAC__STREAM_SYNC_LENGTH = mwrap_flac_capture::value_FLAC__STREAM_SYNC_LENGTH;
inline constexpr auto FLAC__SUBSET_MAX_BLOCK_SIZE_48000HZ = mwrap_flac_capture::value_FLAC__SUBSET_MAX_BLOCK_SIZE_48000HZ;
inline constexpr auto FLAC__SUBSET_MAX_LPC_ORDER_48000HZ = mwrap_flac_capture::value_FLAC__SUBSET_MAX_LPC_ORDER_48000HZ;
inline constexpr auto FLAC__SUBSET_MAX_RICE_PARTITION_ORDER = mwrap_flac_capture::value_FLAC__SUBSET_MAX_RICE_PARTITION_ORDER;
}  // namespace mcpplibs::mwrap::flac::macros
