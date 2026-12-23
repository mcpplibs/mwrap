// Macros of libsystemd that a module cannot give: they build initializer lists (SD_BUS vtables, SD_JSON_BUILD,
// SD_VARLINK_DEFINE, and the calls ending in -bo that take them), paste string tokens (SD_ID128_MAKE and its
// kin), open a loop (the FOREACH ones) or write an assembler note (SD_ELF_NOTE_DLOPEN). Include this header
// where they are used.
// kept: SD_BUS_ARGS
// kept: SD_BUS_ERROR_MAKE_CONST
// kept: SD_BUS_ERROR_MAP
// kept: SD_BUS_MESSAGE_APPEND_ID128
// kept: SD_BUS_MESSAGE_READ_ID128
// kept: SD_BUS_METHOD
// kept: SD_BUS_METHOD_WITH_ARGS
// kept: SD_BUS_METHOD_WITH_ARGS_OFFSET
// kept: SD_BUS_METHOD_WITH_NAMES
// kept: SD_BUS_METHOD_WITH_NAMES_OFFSET
// kept: SD_BUS_METHOD_WITH_OFFSET
// kept: SD_BUS_PARAM
// kept: SD_BUS_PROPERTY
// kept: SD_BUS_RESULT
// kept: SD_BUS_SIGNAL
// kept: SD_BUS_SIGNAL_WITH_ARGS
// kept: SD_BUS_SIGNAL_WITH_NAMES
// kept: SD_BUS_VTABLE_CAPABILITY
// kept: SD_BUS_VTABLE_START
// kept: SD_BUS_WRITABLE_PROPERTY
// kept: SD_ELF_NOTE_DLOPEN
// kept: SD_ELF_NOTE_DLOPEN_ANCHORED
// kept: SD_HWDB_FOREACH_PROPERTY
// kept: SD_ID128_ARRAY
// kept: SD_ID128_CONST_STR
// kept: SD_ID128_FORMAT_VAL
// kept: SD_ID128_MAKE
// kept: SD_ID128_MAKE_STR
// kept: SD_ID128_MAKE_UUID_STR
// kept: SD_ID128_TO_STRING
// kept: SD_ID128_TO_UUID_STRING
// kept: SD_JOURNAL_FOREACH
// kept: SD_JOURNAL_FOREACH_BACKWARDS
// kept: SD_JOURNAL_FOREACH_DATA
// kept: SD_JOURNAL_FOREACH_FIELD
// kept: SD_JOURNAL_FOREACH_UNIQUE
// kept: sd_json_variant_set_fieldbo
// kept: sd_json_variant_append_arraybo
// kept: sd_json_variant_merge_objectbo
// kept: SD_JSON_BUILD_STRING
// kept: SD_JSON_BUILD_INTEGER
// kept: SD_JSON_BUILD_UNSIGNED
// kept: SD_JSON_BUILD_REAL
// kept: SD_JSON_BUILD_BOOLEAN
// kept: SD_JSON_BUILD_ARRAY
// kept: SD_JSON_BUILD_OBJECT
// kept: SD_JSON_BUILD_PAIR
// kept: SD_JSON_BUILD_PAIR_CONDITION
// kept: SD_JSON_BUILD_VARIANT
// kept: SD_JSON_BUILD_VARIANT_ARRAY
// kept: SD_JSON_BUILD_LITERAL
// kept: SD_JSON_BUILD_STRV
// kept: SD_JSON_BUILD_BASE64
// kept: SD_JSON_BUILD_BASE32HEX
// kept: SD_JSON_BUILD_HEX
// kept: SD_JSON_BUILD_OCTESCAPE
// kept: SD_JSON_BUILD_BYTE_ARRAY
// kept: SD_JSON_BUILD_ID128
// kept: SD_JSON_BUILD_UUID
// kept: SD_JSON_BUILD_CALLBACK
// kept: SD_JSON_BUILD_PAIR_STRING
// kept: SD_JSON_BUILD_PAIR_INTEGER
// kept: SD_JSON_BUILD_PAIR_UNSIGNED
// kept: SD_JSON_BUILD_PAIR_REAL
// kept: SD_JSON_BUILD_PAIR_BOOLEAN
// kept: SD_JSON_BUILD_PAIR_ARRAY
// kept: SD_JSON_BUILD_PAIR_EMPTY_ARRAY
// kept: SD_JSON_BUILD_PAIR_OBJECT
// kept: SD_JSON_BUILD_PAIR_EMPTY_OBJECT
// kept: SD_JSON_BUILD_PAIR_NULL
// kept: SD_JSON_BUILD_PAIR_VARIANT
// kept: SD_JSON_BUILD_PAIR_VARIANT_ARRAY
// kept: SD_JSON_BUILD_PAIR_LITERAL
// kept: SD_JSON_BUILD_PAIR_STRV
// kept: SD_JSON_BUILD_PAIR_BASE64
// kept: SD_JSON_BUILD_PAIR_BASE32HEX
// kept: SD_JSON_BUILD_PAIR_HEX
// kept: SD_JSON_BUILD_PAIR_OCTESCAPE
// kept: SD_JSON_BUILD_PAIR_BYTE_ARRAY
// kept: SD_JSON_BUILD_PAIR_ID128
// kept: SD_JSON_BUILD_PAIR_UUID
// kept: SD_JSON_BUILD_PAIR_CALLBACK
// kept: sd_json_buildo
// kept: sd_varlink_sendbo
// kept: sd_varlink_callbo_full
// kept: sd_varlink_callbo
// kept: sd_varlink_call_and_upgradebo
// kept: sd_varlink_collectbo
// kept: sd_varlink_invokebo
// kept: sd_varlink_observebo
// kept: sd_varlink_replybo
// kept: sd_varlink_respond_and_upgradebo
// kept: sd_varlink_errorbo
// kept: sd_varlink_notifybo
// kept: sd_varlink_server_bind_method_many
// kept: sd_varlink_server_add_interface_many
// kept: SD_VARLINK_DEFINE_FIELD
// kept: SD_VARLINK_DEFINE_FIELD_BY_TYPE
// kept: SD_VARLINK_DEFINE_INPUT
// kept: SD_VARLINK_DEFINE_INPUT_BY_TYPE
// kept: SD_VARLINK_DEFINE_OUTPUT
// kept: SD_VARLINK_DEFINE_OUTPUT_BY_TYPE
// kept: SD_VARLINK_DEFINE_ENUM_VALUE
// kept: SD_VARLINK_FIELD_COMMENT
// kept: SD_VARLINK_DEFINE_METHOD
// kept: SD_VARLINK_DEFINE_METHOD_FULL
// kept: SD_VARLINK_DEFINE_ERROR
// kept: SD_VARLINK_DEFINE_STRUCT_TYPE
// kept: SD_VARLINK_DEFINE_ENUM_TYPE
// kept: SD_VARLINK_DEFINE_INTERFACE
// kept: SD_VARLINK_SYMBOL_COMMENT
// kept: SD_VARLINK_INTERFACE_COMMENT
// kept: SD_BUS_ERROR_MAP_END
// kept: SD_BUS_VTABLE_END
#pragma once
#include <systemd/sd-bus.h>
#include <systemd/sd-daemon.h>
#include <systemd/sd-dlopen.h>
#include <systemd/sd-hwdb.h>
#include <systemd/sd-id128.h>
#include <systemd/sd-journal.h>
#include <systemd/sd-json.h>
#include <systemd/sd-varlink.h>
#include <systemd/sd-varlink-idl.h>
