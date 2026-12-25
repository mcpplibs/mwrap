// mcpplibs.mwrap.msgpack_c — MessagePack for C (binary serialization), as a C++23 module.
// Every externally linked name is the upstream global, unchanged; the headers' static inline
// functions (internal linkage in C++) are adapted under their original names in
// mcpplibs::mwrap::msgpack_c; the macros are in the .macros module, re-exported here.
module;
#include <msgpack.h>
#include <msgpack/fbuffer.h>

export module mcpplibs.mwrap.msgpack_c;

export import mcpplibs.mwrap.msgpack_c.macros;

// types
export using ::msgpack_iovec;
export using ::msgpack_object;
export using ::msgpack_object_array;
export using ::msgpack_object_bin;
export using ::msgpack_object_ext;
export using ::msgpack_object_kv;
export using ::msgpack_object_map;
export using ::msgpack_object_str;
export using ::msgpack_object_type;
export using ::msgpack_object_union;
export using ::msgpack_packer;
export using ::msgpack_packer_write;
export using ::msgpack_sbuffer;
export using ::msgpack_timestamp;
export using ::msgpack_unpack_return;
export using ::msgpack_unpacked;
export using ::msgpack_unpacker;
export using ::msgpack_vrefbuffer;
export using ::msgpack_vrefbuffer_chunk;
export using ::msgpack_vrefbuffer_inner_buffer;
export using ::msgpack_zone;
export using ::msgpack_zone_chunk;
export using ::msgpack_zone_chunk_list;
export using ::msgpack_zone_finalizer;
export using ::msgpack_zone_finalizer_array;

// enumerators
export using ::MSGPACK_OBJECT_ARRAY;
export using ::MSGPACK_OBJECT_BIN;
export using ::MSGPACK_OBJECT_BOOLEAN;
export using ::MSGPACK_OBJECT_EXT;
export using ::MSGPACK_OBJECT_FLOAT;
export using ::MSGPACK_OBJECT_FLOAT32;
export using ::MSGPACK_OBJECT_FLOAT64;
export using ::MSGPACK_OBJECT_MAP;
export using ::MSGPACK_OBJECT_NEGATIVE_INTEGER;
export using ::MSGPACK_OBJECT_NIL;
export using ::MSGPACK_OBJECT_POSITIVE_INTEGER;
export using ::MSGPACK_OBJECT_STR;
export using ::MSGPACK_UNPACK_CONTINUE;
export using ::MSGPACK_UNPACK_EXTRA_BYTES;
export using ::MSGPACK_UNPACK_NOMEM_ERROR;
export using ::MSGPACK_UNPACK_PARSE_ERROR;
export using ::MSGPACK_UNPACK_SUCCESS;

// functions (external linkage)
export using ::msgpack_object_equal;
export using ::msgpack_object_init_array;
export using ::msgpack_object_init_bin;
export using ::msgpack_object_init_boolean;
export using ::msgpack_object_init_ext;
export using ::msgpack_object_init_float32;
export using ::msgpack_object_init_float64;
export using ::msgpack_object_init_map;
export using ::msgpack_object_init_nil;
export using ::msgpack_object_init_signed_integer;
export using ::msgpack_object_init_str;
export using ::msgpack_object_init_unsigned_integer;
export using ::msgpack_object_print;
export using ::msgpack_object_print_buffer;
export using ::msgpack_pack_object;
export using ::msgpack_unpack;
export using ::msgpack_unpack_next;
export using ::msgpack_unpacker_data;
export using ::msgpack_unpacker_destroy;
export using ::msgpack_unpacker_execute;
export using ::msgpack_unpacker_expand_buffer;
export using ::msgpack_unpacker_flush_zone;
export using ::msgpack_unpacker_free;
export using ::msgpack_unpacker_init;
export using ::msgpack_unpacker_new;
export using ::msgpack_unpacker_next;
export using ::msgpack_unpacker_next_with_size;
export using ::msgpack_unpacker_release_zone;
export using ::msgpack_unpacker_reset;
export using ::msgpack_unpacker_reset_zone;
export using ::msgpack_version;
export using ::msgpack_version_major;
export using ::msgpack_version_minor;
export using ::msgpack_version_revision;
export using ::msgpack_vrefbuffer_append_copy;
export using ::msgpack_vrefbuffer_append_ref;
export using ::msgpack_vrefbuffer_clear;
export using ::msgpack_vrefbuffer_destroy;
export using ::msgpack_vrefbuffer_init;
export using ::msgpack_vrefbuffer_migrate;
export using ::msgpack_zone_clear;
export using ::msgpack_zone_destroy;
export using ::msgpack_zone_free;
export using ::msgpack_zone_init;
export using ::msgpack_zone_is_empty;
export using ::msgpack_zone_malloc_expand;
export using ::msgpack_zone_new;
export using ::msgpack_zone_push_finalizer_expand;

// The static inline functions of the headers (76): internal linkage in C++, so a module cannot
// re-export them with `export using`. Each lives here under its original name and calls upstream.
export namespace mcpplibs::mwrap::msgpack_c {
int msgpack_fbuffer_write(void* data, const char* buf, size_t len) { return ::msgpack_fbuffer_write(data, buf, len); }
bool msgpack_object_to_timestamp(const msgpack_object* obj, msgpack_timestamp* ts) { return ::msgpack_object_to_timestamp(obj, ts); }
int msgpack_pack_array(msgpack_packer* pk, size_t n) { return ::msgpack_pack_array(pk, n); }
int msgpack_pack_bin(msgpack_packer* pk, size_t l) { return ::msgpack_pack_bin(pk, l); }
int msgpack_pack_bin_body(msgpack_packer* pk, const void* b, size_t l) { return ::msgpack_pack_bin_body(pk, b, l); }
int msgpack_pack_bin_with_body(msgpack_packer* pk, const void* b, size_t l) { return ::msgpack_pack_bin_with_body(pk, b, l); }
int msgpack_pack_char(msgpack_packer* pk, char d) { return ::msgpack_pack_char(pk, d); }
int msgpack_pack_double(msgpack_packer* pk, double d) { return ::msgpack_pack_double(pk, d); }
int msgpack_pack_ext(msgpack_packer* pk, size_t l, int8_t type) { return ::msgpack_pack_ext(pk, l, type); }
int msgpack_pack_ext_body(msgpack_packer* pk, const void* b, size_t l) { return ::msgpack_pack_ext_body(pk, b, l); }
int msgpack_pack_ext_with_body(msgpack_packer* pk, const void* b, size_t l, int8_t type) { return ::msgpack_pack_ext_with_body(pk, b, l, type); }
int msgpack_pack_false(msgpack_packer* pk) { return ::msgpack_pack_false(pk); }
int msgpack_pack_fix_int16(msgpack_packer* pk, int16_t d) { return ::msgpack_pack_fix_int16(pk, d); }
int msgpack_pack_fix_int32(msgpack_packer* pk, int32_t d) { return ::msgpack_pack_fix_int32(pk, d); }
int msgpack_pack_fix_int64(msgpack_packer* pk, int64_t d) { return ::msgpack_pack_fix_int64(pk, d); }
int msgpack_pack_fix_int8(msgpack_packer* pk, int8_t d) { return ::msgpack_pack_fix_int8(pk, d); }
int msgpack_pack_fix_uint16(msgpack_packer* pk, uint16_t d) { return ::msgpack_pack_fix_uint16(pk, d); }
int msgpack_pack_fix_uint32(msgpack_packer* pk, uint32_t d) { return ::msgpack_pack_fix_uint32(pk, d); }
int msgpack_pack_fix_uint64(msgpack_packer* pk, uint64_t d) { return ::msgpack_pack_fix_uint64(pk, d); }
int msgpack_pack_fix_uint8(msgpack_packer* pk, uint8_t d) { return ::msgpack_pack_fix_uint8(pk, d); }
int msgpack_pack_float(msgpack_packer* pk, float d) { return ::msgpack_pack_float(pk, d); }
int msgpack_pack_int(msgpack_packer* pk, int d) { return ::msgpack_pack_int(pk, d); }
int msgpack_pack_int16(msgpack_packer* pk, int16_t d) { return ::msgpack_pack_int16(pk, d); }
int msgpack_pack_int32(msgpack_packer* pk, int32_t d) { return ::msgpack_pack_int32(pk, d); }
int msgpack_pack_int64(msgpack_packer* pk, int64_t d) { return ::msgpack_pack_int64(pk, d); }
int msgpack_pack_int8(msgpack_packer* pk, int8_t d) { return ::msgpack_pack_int8(pk, d); }
int msgpack_pack_long(msgpack_packer* pk, long d) { return ::msgpack_pack_long(pk, d); }
int msgpack_pack_long_long(msgpack_packer* pk, long long d) { return ::msgpack_pack_long_long(pk, d); }
int msgpack_pack_map(msgpack_packer* pk, size_t n) { return ::msgpack_pack_map(pk, n); }
int msgpack_pack_nil(msgpack_packer* pk) { return ::msgpack_pack_nil(pk); }
int msgpack_pack_short(msgpack_packer* pk, short d) { return ::msgpack_pack_short(pk, d); }
int msgpack_pack_signed_char(msgpack_packer* pk, signed char d) { return ::msgpack_pack_signed_char(pk, d); }
int msgpack_pack_str(msgpack_packer* pk, size_t l) { return ::msgpack_pack_str(pk, l); }
int msgpack_pack_str_body(msgpack_packer* pk, const void* b, size_t l) { return ::msgpack_pack_str_body(pk, b, l); }
int msgpack_pack_str_with_body(msgpack_packer* pk, const void* b, size_t l) { return ::msgpack_pack_str_with_body(pk, b, l); }
int msgpack_pack_timestamp(msgpack_packer* pk, const msgpack_timestamp* d) { return ::msgpack_pack_timestamp(pk, d); }
int msgpack_pack_true(msgpack_packer* pk) { return ::msgpack_pack_true(pk); }
int msgpack_pack_uint16(msgpack_packer* pk, uint16_t d) { return ::msgpack_pack_uint16(pk, d); }
int msgpack_pack_uint32(msgpack_packer* pk, uint32_t d) { return ::msgpack_pack_uint32(pk, d); }
int msgpack_pack_uint64(msgpack_packer* pk, uint64_t d) { return ::msgpack_pack_uint64(pk, d); }
int msgpack_pack_uint8(msgpack_packer* pk, uint8_t d) { return ::msgpack_pack_uint8(pk, d); }
int msgpack_pack_unsigned_char(msgpack_packer* pk, unsigned char d) { return ::msgpack_pack_unsigned_char(pk, d); }
int msgpack_pack_unsigned_int(msgpack_packer* pk, unsigned int d) { return ::msgpack_pack_unsigned_int(pk, d); }
int msgpack_pack_unsigned_long(msgpack_packer* pk, unsigned long d) { return ::msgpack_pack_unsigned_long(pk, d); }
int msgpack_pack_unsigned_long_long(msgpack_packer* pk, unsigned long long d) { return ::msgpack_pack_unsigned_long_long(pk, d); }
int msgpack_pack_unsigned_short(msgpack_packer* pk, unsigned short d) { return ::msgpack_pack_unsigned_short(pk, d); }
int msgpack_pack_v4raw(msgpack_packer* pk, size_t l) { return ::msgpack_pack_v4raw(pk, l); }
int msgpack_pack_v4raw_body(msgpack_packer* pk, const void* b, size_t l) { return ::msgpack_pack_v4raw_body(pk, b, l); }
void msgpack_packer_free(msgpack_packer* pk) { ::msgpack_packer_free(pk); }
void msgpack_packer_init(msgpack_packer* pk, void* data, msgpack_packer_write callback) { ::msgpack_packer_init(pk, data, callback); }
msgpack_packer* msgpack_packer_new(void* data, msgpack_packer_write callback) { return ::msgpack_packer_new(data, callback); }
void msgpack_sbuffer_clear(msgpack_sbuffer* sbuf) { ::msgpack_sbuffer_clear(sbuf); }
void msgpack_sbuffer_destroy(msgpack_sbuffer* sbuf) { ::msgpack_sbuffer_destroy(sbuf); }
void msgpack_sbuffer_free(msgpack_sbuffer* sbuf) { ::msgpack_sbuffer_free(sbuf); }
void msgpack_sbuffer_init(msgpack_sbuffer* sbuf) { ::msgpack_sbuffer_init(sbuf); }
msgpack_sbuffer* msgpack_sbuffer_new() { return ::msgpack_sbuffer_new(); }
char* msgpack_sbuffer_release(msgpack_sbuffer* sbuf) { return ::msgpack_sbuffer_release(sbuf); }
int msgpack_sbuffer_write(void* data, const char* buf, size_t len) { return ::msgpack_sbuffer_write(data, buf, len); }
void msgpack_unpacked_destroy(msgpack_unpacked* result) { ::msgpack_unpacked_destroy(result); }
void msgpack_unpacked_init(msgpack_unpacked* result) { ::msgpack_unpacked_init(result); }
msgpack_zone* msgpack_unpacked_release_zone(msgpack_unpacked* result) { return ::msgpack_unpacked_release_zone(result); }
char* msgpack_unpacker_buffer(msgpack_unpacker* mpac) { return ::msgpack_unpacker_buffer(mpac); }
size_t msgpack_unpacker_buffer_capacity(const msgpack_unpacker* mpac) { return ::msgpack_unpacker_buffer_capacity(mpac); }
void msgpack_unpacker_buffer_consumed(msgpack_unpacker* mpac, size_t size) { ::msgpack_unpacker_buffer_consumed(mpac, size); }
size_t msgpack_unpacker_message_size(const msgpack_unpacker* mpac) { return ::msgpack_unpacker_message_size(mpac); }
size_t msgpack_unpacker_parsed_size(const msgpack_unpacker* mpac) { return ::msgpack_unpacker_parsed_size(mpac); }
bool msgpack_unpacker_reserve_buffer(msgpack_unpacker* mpac, size_t size) { return ::msgpack_unpacker_reserve_buffer(mpac, size); }
void msgpack_vrefbuffer_free(msgpack_vrefbuffer* vbuf) { ::msgpack_vrefbuffer_free(vbuf); }
msgpack_vrefbuffer* msgpack_vrefbuffer_new(size_t ref_size, size_t chunk_size) { return ::msgpack_vrefbuffer_new(ref_size, chunk_size); }
const msgpack_iovec* msgpack_vrefbuffer_vec(const msgpack_vrefbuffer* vref) { return ::msgpack_vrefbuffer_vec(vref); }
size_t msgpack_vrefbuffer_veclen(const msgpack_vrefbuffer* vref) { return ::msgpack_vrefbuffer_veclen(vref); }
int msgpack_vrefbuffer_write(void* data, const char* buf, size_t len) { return ::msgpack_vrefbuffer_write(data, buf, len); }
void* msgpack_zone_malloc(msgpack_zone* zone, size_t size) { return ::msgpack_zone_malloc(zone, size); }
void* msgpack_zone_malloc_no_align(msgpack_zone* zone, size_t size) { return ::msgpack_zone_malloc_no_align(zone, size); }
bool msgpack_zone_push_finalizer(msgpack_zone* zone, void (*func)(void*), void* data) { return ::msgpack_zone_push_finalizer(zone, func, data); }
void msgpack_zone_swap(msgpack_zone* a, msgpack_zone* b) { ::msgpack_zone_swap(a, b); }
}  // namespace mcpplibs::mwrap::msgpack_c
