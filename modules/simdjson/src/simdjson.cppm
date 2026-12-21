// mcpplibs.mwrap.simdjson — simdjson 5.3.0, the SIMD-accelerated C++ JSON parser, as a C++23
// module. Exports portable namespaces (`simdjson`, `simdjson::dom`, `simdjson::concepts`,
// `simdjson::constevalutil`) plus the `ondemand`, `builder` and `builtin` namespace aliases.
module;
#include <simdjson.h>

export module mcpplibs.mwrap.simdjson;

export import mcpplibs.mwrap.simdjson.macros;

export namespace simdjson {
// types
using ::simdjson::ErrorValues;
using ::simdjson::buffer_allocator;
using ::simdjson::custom_deserializable;
using ::simdjson::deserializable;
using ::simdjson::deserialize_tag;
using ::simdjson::error_code;
using ::simdjson::fractured_json_options;
using ::simdjson::has_custom_serialization;
using ::simdjson::implementation;
using ::simdjson::is_builtin_deserializable;
using ::simdjson::is_builtin_deserializable_v;
using ::simdjson::nothrow_custom_deserializable;
using ::simdjson::nothrow_deserializable;
using ::simdjson::nothrow_gettable;
using ::simdjson::nothrow_tag_invocable;
using ::simdjson::number_list_alignment;
using ::simdjson::padded_input;
#if SIMDJSON_HAS_PADDED_MEMORY_MAP
using ::simdjson::padded_memory_map;
#endif
using ::simdjson::padded_string;
using ::simdjson::padded_string_builder;
using ::simdjson::padded_string_view;
using ::simdjson::serialize_tag;
using ::simdjson::simdjson_error;
using ::simdjson::simdjson_result;
using ::simdjson::stage1_mode;
using ::simdjson::stream_format;
using ::simdjson::table_comma_placement;
using ::simdjson::tag_invocable;
// enumerators
using ::simdjson::BIGINT_ERROR;
using ::simdjson::CAPACITY;
using ::simdjson::DEPTH_ERROR;
using ::simdjson::EMPTY;
using ::simdjson::F_ATOM_ERROR;
using ::simdjson::INCOMPLETE_ARRAY_OR_OBJECT;
using ::simdjson::INCORRECT_TYPE;
using ::simdjson::INDEX_OUT_OF_BOUNDS;
using ::simdjson::INSUFFICIENT_PADDING;
using ::simdjson::INVALID_JSON_POINTER;
using ::simdjson::INVALID_URI_FRAGMENT;
using ::simdjson::IO_ERROR;
using ::simdjson::MEMALLOC;
using ::simdjson::NO_SUCH_FIELD;
using ::simdjson::NUMBER_ERROR;
using ::simdjson::NUMBER_OUT_OF_RANGE;
using ::simdjson::NUM_ERROR_CODES;
using ::simdjson::N_ATOM_ERROR;
using ::simdjson::OUT_OF_BOUNDS;
using ::simdjson::OUT_OF_CAPACITY;
using ::simdjson::OUT_OF_ORDER_ITERATION;
using ::simdjson::PARSER_IN_USE;
using ::simdjson::SCALAR_DOCUMENT_AS_VALUE;
using ::simdjson::SIMDJSON_VERSION_MAJOR;
using ::simdjson::SIMDJSON_VERSION_MINOR;
using ::simdjson::SIMDJSON_VERSION_REVISION;
using ::simdjson::STRING_ERROR;
using ::simdjson::SUCCESS;
using ::simdjson::TAPE_ERROR;
using ::simdjson::TRAILING_CONTENT;
using ::simdjson::T_ATOM_ERROR;
using ::simdjson::UNCLOSED_STRING;
using ::simdjson::UNESCAPED_CHARS;
using ::simdjson::UNEXPECTED_ERROR;
using ::simdjson::UNINITIALIZED;
using ::simdjson::UNKNOWN_FIELD;
using ::simdjson::UNSUPPORTED_ARCHITECTURE;
using ::simdjson::UTF8_ERROR;
// functions
using ::simdjson::builtin_implementation;
using ::simdjson::error_message;
using ::simdjson::fractured_json;
using ::simdjson::fractured_json_string;
using ::simdjson::get_active_implementation;
using ::simdjson::get_available_implementations;
using ::simdjson::get_next_key_and_json_path;
using ::simdjson::get_page_size;
using ::simdjson::is_fatal;
using ::simdjson::is_streaming;
using ::simdjson::json_path_to_pointer_conversion;
using ::simdjson::minify;
using ::simdjson::operator<<;
using ::simdjson::pad;
using ::simdjson::pad_with_reserve;
using ::simdjson::prettify;
using ::simdjson::slice_at;
using ::simdjson::tag_invoke;
using ::simdjson::to_json;
using ::simdjson::to_json_string;
using ::simdjson::to_string;
using ::simdjson::trim;
using ::simdjson::validate_utf8;
// variables
using ::simdjson::deserialize;
using ::simdjson::require_custom_serialization;
using ::simdjson::serialize;
// namespace aliases (C++23 exports namespace aliases directly, not via `using`)
namespace builder = ::simdjson::builder;
namespace builtin = ::simdjson::builtin;
namespace ondemand = ::simdjson::ondemand;
}

export namespace simdjson::concepts {
// types
using ::simdjson::concepts::appendable_containers;
using ::simdjson::concepts::constructible_from_string_view;
using ::simdjson::concepts::constructible_from_u8string_view;
using ::simdjson::concepts::container_but_not_string;
using ::simdjson::concepts::indexable_container;
using ::simdjson::concepts::is_pair;
using ::simdjson::concepts::optional_type;
using ::simdjson::concepts::returns_reference;
using ::simdjson::concepts::smart_pointer;
using ::simdjson::concepts::string_like;
using ::simdjson::concepts::string_view_keyed_map;
using ::simdjson::concepts::string_view_like;
// functions
using ::simdjson::concepts::emplace_one;
// variables
using ::simdjson::concepts::indexable_container_v;
}

export namespace simdjson::constevalutil {
// types
using ::simdjson::constevalutil::fixed_string;
using ::simdjson::constevalutil::quoted_escaped_text;
using ::simdjson::constevalutil::string_constant;
// functions
using ::simdjson::constevalutil::consteval_to_quoted_escaped;
using ::simdjson::constevalutil::make_static_string;
using ::simdjson::constevalutil::padded_key_length;
using ::simdjson::constevalutil::padded_static_string_size;
using ::simdjson::constevalutil::static_string_size;
// variables
using ::simdjson::constevalutil::is_fixed_string;
using ::simdjson::constevalutil::static_string;
}

export namespace simdjson::dom {
// types
using ::simdjson::dom::array;
using ::simdjson::dom::document;
using ::simdjson::dom::document_stream;
using ::simdjson::dom::element;
using ::simdjson::dom::element_type;
using ::simdjson::dom::key_value_pair;
using ::simdjson::dom::object;
using ::simdjson::dom::parser;
#ifdef SIMDJSON_THREADS_ENABLED
using ::simdjson::dom::stage1_worker;
#endif
// functions
using ::simdjson::dom::is_pointer_well_formed;
using ::simdjson::dom::operator<<;
using ::simdjson::dom::set_bounded_batch;
}

// Export the active builtin implementation namespace (resolved via SIMDJSON_BUILTIN_IMPLEMENTATION
// on each target architecture) so the `simdjson::builtin`, `simdjson::ondemand` and
// `simdjson::builder` aliases expose their declarations without including <simdjson.h>.
export namespace simdjson::SIMDJSON_BUILTIN_IMPLEMENTATION {
using ::simdjson::builtin::dom_parser_implementation;
using ::simdjson::builtin::implementation;
using ::simdjson::builtin::implementation_simdjson_result_base;
using ::simdjson::builtin::number_type;
using ::simdjson::builtin::open_container;
using ::simdjson::builtin::operator<<;
}

export namespace simdjson::SIMDJSON_BUILTIN_IMPLEMENTATION::ondemand {
using ::simdjson::ondemand::array;
using ::simdjson::ondemand::array_iterator;
using ::simdjson::ondemand::array_range;
using ::simdjson::ondemand::array_range_iterator;
using ::simdjson::ondemand::depth_t;
using ::simdjson::ondemand::document;
using ::simdjson::ondemand::document_reference;
using ::simdjson::ondemand::document_stream;
using ::simdjson::ondemand::end_batch_before_invalid_tail;
using ::simdjson::ondemand::field;
using ::simdjson::ondemand::for_each_result;
using ::simdjson::ondemand::get_key_value_range;
using ::simdjson::ondemand::get_range;
using ::simdjson::ondemand::is_pointer_well_formed;
using ::simdjson::ondemand::json_iterator;
using ::simdjson::ondemand::json_type;
using ::simdjson::ondemand::key_selector;
using ::simdjson::ondemand::key_selector_type;
using ::simdjson::ondemand::narrow_integer;
using ::simdjson::ondemand::number;
using ::simdjson::ondemand::number_type;
using ::simdjson::ondemand::object;
using ::simdjson::ondemand::object_iterator;
using ::simdjson::ondemand::object_position;
using ::simdjson::ondemand::object_range;
using ::simdjson::ondemand::object_range_iterator;
using ::simdjson::ondemand::operator!=;
using ::simdjson::ondemand::operator<<;
using ::simdjson::ondemand::operator==;
using ::simdjson::ondemand::parser;
using ::simdjson::ondemand::raw_json_string;
using ::simdjson::ondemand::stream_documents_are_well_formed;
using ::simdjson::ondemand::token_iterator;
using ::simdjson::ondemand::token_position;
using ::simdjson::ondemand::value;
using ::simdjson::ondemand::value_iterator;
}

export namespace simdjson::SIMDJSON_BUILTIN_IMPLEMENTATION::builder {
using ::simdjson::builder::compile_time_formattable;
using ::simdjson::builder::integer_array;
using ::simdjson::builder::key_value_text;
using ::simdjson::builder::quoted_key_text;
using ::simdjson::builder::string_builder;
}

// Constants of internal linkage in <simdjson.h> (constexpr, not inline), re-exported with their
// types and values under mcpplibs::mwrap::simdjson without exposing the TU-local originals.
export namespace mcpplibs::mwrap::simdjson {
inline constexpr std::size_t DEFAULT_MAX_DEPTH = 1024;
inline constexpr std::size_t SIMDJSON_MAXSIZE_BYTES = 0xFFFFFFFF;
inline constexpr std::size_t SIMDJSON_MAX_DEPTH = SIMDJSON_MAXSIZE_BYTES / 2;
inline constexpr std::size_t SIMDJSON_PADDING = 64;
}  // namespace mcpplibs::mwrap::simdjson
static_assert(mcpplibs::mwrap::simdjson::DEFAULT_MAX_DEPTH == ::simdjson::DEFAULT_MAX_DEPTH);
static_assert(mcpplibs::mwrap::simdjson::SIMDJSON_MAXSIZE_BYTES == ::simdjson::SIMDJSON_MAXSIZE_BYTES);
static_assert(mcpplibs::mwrap::simdjson::SIMDJSON_MAX_DEPTH == ::simdjson::SIMDJSON_MAX_DEPTH);
static_assert(mcpplibs::mwrap::simdjson::SIMDJSON_PADDING == ::simdjson::SIMDJSON_PADDING);
