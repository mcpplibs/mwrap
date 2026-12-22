// mcpplibs.mwrap.pcre2 — PCRE2 8-bit Perl-compatible regular expressions, as a C module.
// Every exported name is the upstream global, unchanged; PCRE2_* constants, type aliases,
// and unsuffixed 8-bit aliases live in mcpplibs.mwrap.pcre2.macros, re-exported here.
module;
#define PCRE2_CODE_UNIT_WIDTH 8
#ifndef PCRE2_STATIC
#define PCRE2_STATIC
#endif
#include <pcre2.h>

export module mcpplibs.mwrap.pcre2;

export import mcpplibs.mwrap.pcre2.macros;

// types (8-bit)
export using ::PCRE2_SPTR8;
export using ::PCRE2_UCHAR8;
export using ::pcre2_callout_block_8;
export using ::pcre2_callout_enumerate_block_8;
export using ::pcre2_code_8;
export using ::pcre2_compile_context_8;
export using ::pcre2_convert_context_8;
export using ::pcre2_general_context_8;
export using ::pcre2_jit_callback_8;
export using ::pcre2_jit_stack_8;
export using ::pcre2_match_context_8;
export using ::pcre2_match_data_8;
export using ::pcre2_real_code_8;
export using ::pcre2_real_compile_context_8;
export using ::pcre2_real_convert_context_8;
export using ::pcre2_real_general_context_8;
export using ::pcre2_real_jit_stack_8;
export using ::pcre2_real_match_context_8;
export using ::pcre2_real_match_data_8;
export using ::pcre2_substitute_callout_block_8;

// functions (8-bit)
export using ::pcre2_callout_enumerate_8;
export using ::pcre2_code_copy_8;
export using ::pcre2_code_copy_with_tables_8;
export using ::pcre2_code_free_8;
export using ::pcre2_compile_8;
export using ::pcre2_compile_context_copy_8;
export using ::pcre2_compile_context_create_8;
export using ::pcre2_compile_context_free_8;
export using ::pcre2_config_8;
export using ::pcre2_convert_context_copy_8;
export using ::pcre2_convert_context_create_8;
export using ::pcre2_convert_context_free_8;
export using ::pcre2_converted_pattern_free_8;
export using ::pcre2_dfa_match_8;
export using ::pcre2_general_context_copy_8;
export using ::pcre2_general_context_create_8;
export using ::pcre2_general_context_free_8;
export using ::pcre2_get_error_message_8;
export using ::pcre2_get_mark_8;
export using ::pcre2_get_match_data_heapframes_size_8;
export using ::pcre2_get_match_data_size_8;
export using ::pcre2_get_ovector_count_8;
export using ::pcre2_get_ovector_pointer_8;
export using ::pcre2_get_startchar_8;
export using ::pcre2_jit_compile_8;
export using ::pcre2_jit_free_unused_memory_8;
export using ::pcre2_jit_match_8;
export using ::pcre2_jit_stack_assign_8;
export using ::pcre2_jit_stack_create_8;
export using ::pcre2_jit_stack_free_8;
export using ::pcre2_maketables_8;
export using ::pcre2_maketables_free_8;
export using ::pcre2_match_8;
export using ::pcre2_match_context_copy_8;
export using ::pcre2_match_context_create_8;
export using ::pcre2_match_context_free_8;
export using ::pcre2_match_data_create_8;
export using ::pcre2_match_data_create_from_pattern_8;
export using ::pcre2_match_data_free_8;
export using ::pcre2_pattern_convert_8;
export using ::pcre2_pattern_info_8;
export using ::pcre2_serialize_decode_8;
export using ::pcre2_serialize_encode_8;
export using ::pcre2_serialize_free_8;
export using ::pcre2_serialize_get_number_of_codes_8;
export using ::pcre2_set_bsr_8;
export using ::pcre2_set_callout_8;
export using ::pcre2_set_character_tables_8;
export using ::pcre2_set_compile_extra_options_8;
export using ::pcre2_set_compile_recursion_guard_8;
export using ::pcre2_set_depth_limit_8;
export using ::pcre2_set_glob_escape_8;
export using ::pcre2_set_glob_separator_8;
export using ::pcre2_set_heap_limit_8;
export using ::pcre2_set_match_limit_8;
export using ::pcre2_set_max_pattern_compiled_length_8;
export using ::pcre2_set_max_pattern_length_8;
export using ::pcre2_set_max_varlookbehind_8;
export using ::pcre2_set_newline_8;
export using ::pcre2_set_offset_limit_8;
export using ::pcre2_set_parens_nest_limit_8;
export using ::pcre2_set_recursion_limit_8;
export using ::pcre2_set_recursion_memory_management_8;
export using ::pcre2_set_substitute_callout_8;
export using ::pcre2_substitute_8;
export using ::pcre2_substring_copy_byname_8;
export using ::pcre2_substring_copy_bynumber_8;
export using ::pcre2_substring_free_8;
export using ::pcre2_substring_get_byname_8;
export using ::pcre2_substring_get_bynumber_8;
export using ::pcre2_substring_length_byname_8;
export using ::pcre2_substring_length_bynumber_8;
export using ::pcre2_substring_list_free_8;
export using ::pcre2_substring_list_get_8;
export using ::pcre2_substring_nametable_scan_8;
export using ::pcre2_substring_number_from_name_8;
