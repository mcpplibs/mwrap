// The static inline functions of <yyjson.h>, each calling upstream's body.
module;
#include <yyjson.h>

module mcpplibs.mwrap.yyjson;

namespace mcpplibs::mwrap::yyjson {

yyjson_val * yyjson_arr_get(const yyjson_val * arr, size_t idx) { return ::yyjson_arr_get(arr, idx); }
yyjson_val * yyjson_arr_get_first(const yyjson_val * arr) { return ::yyjson_arr_get_first(arr); }
yyjson_val * yyjson_arr_get_last(const yyjson_val * arr) { return ::yyjson_arr_get_last(arr); }
bool yyjson_arr_iter_has_next(yyjson_arr_iter * iter) { return ::yyjson_arr_iter_has_next(iter); }
bool yyjson_arr_iter_init(const yyjson_val * arr, yyjson_arr_iter * iter) { return ::yyjson_arr_iter_init(arr, iter); }
yyjson_val * yyjson_arr_iter_next(yyjson_arr_iter * iter) { return ::yyjson_arr_iter_next(iter); }
yyjson_arr_iter yyjson_arr_iter_with(const yyjson_val * arr) { return ::yyjson_arr_iter_with(arr); }
size_t yyjson_arr_size(const yyjson_val * arr) { return ::yyjson_arr_size(arr); }
void yyjson_doc_free(yyjson_doc * doc) { ::yyjson_doc_free(doc); }
yyjson_val * yyjson_doc_get_pointer(yyjson_doc * doc, const char * ptr) { return ::yyjson_doc_get_pointer(doc, ptr); }
yyjson_val * yyjson_doc_get_pointern(yyjson_doc * doc, const char * ptr, size_t len) { return ::yyjson_doc_get_pointern(doc, ptr, len); }
size_t yyjson_doc_get_read_size(const yyjson_doc * doc) { return ::yyjson_doc_get_read_size(doc); }
yyjson_val * yyjson_doc_get_root(const yyjson_doc * doc) { return ::yyjson_doc_get_root(doc); }
size_t yyjson_doc_get_val_count(const yyjson_doc * doc) { return ::yyjson_doc_get_val_count(doc); }
yyjson_val * yyjson_doc_ptr_get(const yyjson_doc * doc, const char * ptr) { return ::yyjson_doc_ptr_get(doc, ptr); }
yyjson_val * yyjson_doc_ptr_getn(const yyjson_doc * doc, const char * ptr, size_t len) { return ::yyjson_doc_ptr_getn(doc, ptr, len); }
yyjson_val * yyjson_doc_ptr_getx(const yyjson_doc * doc, const char * ptr, size_t len, yyjson_ptr_err * err) { return ::yyjson_doc_ptr_getx(doc, ptr, len, err); }
bool yyjson_equals(const yyjson_val * lhs, const yyjson_val * rhs) { return ::yyjson_equals(lhs, rhs); }
bool yyjson_equals_str(const yyjson_val * val, const char * str) { return ::yyjson_equals_str(val, str); }
bool yyjson_equals_strn(const yyjson_val * val, const char * str, size_t len) { return ::yyjson_equals_strn(val, str, len); }
bool yyjson_get_bool(const yyjson_val * val) { return ::yyjson_get_bool(val); }
int yyjson_get_int(const yyjson_val * val) { return ::yyjson_get_int(val); }
size_t yyjson_get_len(const yyjson_val * val) { return ::yyjson_get_len(val); }
double yyjson_get_num(const yyjson_val * val) { return ::yyjson_get_num(val); }
yyjson_val * yyjson_get_pointer(yyjson_val * val, const char * ptr) { return ::yyjson_get_pointer(val, ptr); }
yyjson_val * yyjson_get_pointern(yyjson_val * val, const char * ptr, size_t len) { return ::yyjson_get_pointern(val, ptr, len); }
const char * yyjson_get_raw(const yyjson_val * val) { return ::yyjson_get_raw(val); }
double yyjson_get_real(const yyjson_val * val) { return ::yyjson_get_real(val); }
int64_t yyjson_get_sint(const yyjson_val * val) { return ::yyjson_get_sint(val); }
const char * yyjson_get_str(const yyjson_val * val) { return ::yyjson_get_str(val); }
yyjson_subtype yyjson_get_subtype(const yyjson_val * val) { return ::yyjson_get_subtype(val); }
uint8_t yyjson_get_tag(const yyjson_val * val) { return ::yyjson_get_tag(val); }
yyjson_type yyjson_get_type(const yyjson_val * val) { return ::yyjson_get_type(val); }
const char * yyjson_get_type_desc(const yyjson_val * val) { return ::yyjson_get_type_desc(val); }
uint64_t yyjson_get_uint(const yyjson_val * val) { return ::yyjson_get_uint(val); }
bool yyjson_is_arr(const yyjson_val * val) { return ::yyjson_is_arr(val); }
bool yyjson_is_bool(const yyjson_val * val) { return ::yyjson_is_bool(val); }
bool yyjson_is_ctn(const yyjson_val * val) { return ::yyjson_is_ctn(val); }
bool yyjson_is_false(const yyjson_val * val) { return ::yyjson_is_false(val); }
bool yyjson_is_int(const yyjson_val * val) { return ::yyjson_is_int(val); }
bool yyjson_is_null(const yyjson_val * val) { return ::yyjson_is_null(val); }
bool yyjson_is_num(const yyjson_val * val) { return ::yyjson_is_num(val); }
bool yyjson_is_obj(const yyjson_val * val) { return ::yyjson_is_obj(val); }
bool yyjson_is_raw(const yyjson_val * val) { return ::yyjson_is_raw(val); }
bool yyjson_is_real(const yyjson_val * val) { return ::yyjson_is_real(val); }
bool yyjson_is_sint(const yyjson_val * val) { return ::yyjson_is_sint(val); }
bool yyjson_is_str(const yyjson_val * val) { return ::yyjson_is_str(val); }
bool yyjson_is_true(const yyjson_val * val) { return ::yyjson_is_true(val); }
bool yyjson_is_uint(const yyjson_val * val) { return ::yyjson_is_uint(val); }
yyjson_mut_val * yyjson_mut_arr(yyjson_mut_doc * doc) { return ::yyjson_mut_arr(doc); }
yyjson_mut_val * yyjson_mut_arr_add_arr(yyjson_mut_doc * doc, yyjson_mut_val * arr) { return ::yyjson_mut_arr_add_arr(doc, arr); }
bool yyjson_mut_arr_add_bool(yyjson_mut_doc * doc, yyjson_mut_val * arr, bool _val) { return ::yyjson_mut_arr_add_bool(doc, arr, _val); }
bool yyjson_mut_arr_add_double(yyjson_mut_doc * doc, yyjson_mut_val * arr, double num) { return ::yyjson_mut_arr_add_double(doc, arr, num); }
bool yyjson_mut_arr_add_false(yyjson_mut_doc * doc, yyjson_mut_val * arr) { return ::yyjson_mut_arr_add_false(doc, arr); }
bool yyjson_mut_arr_add_float(yyjson_mut_doc * doc, yyjson_mut_val * arr, float num) { return ::yyjson_mut_arr_add_float(doc, arr, num); }
bool yyjson_mut_arr_add_int(yyjson_mut_doc * doc, yyjson_mut_val * arr, int64_t num) { return ::yyjson_mut_arr_add_int(doc, arr, num); }
bool yyjson_mut_arr_add_null(yyjson_mut_doc * doc, yyjson_mut_val * arr) { return ::yyjson_mut_arr_add_null(doc, arr); }
yyjson_mut_val * yyjson_mut_arr_add_obj(yyjson_mut_doc * doc, yyjson_mut_val * arr) { return ::yyjson_mut_arr_add_obj(doc, arr); }
bool yyjson_mut_arr_add_real(yyjson_mut_doc * doc, yyjson_mut_val * arr, double num) { return ::yyjson_mut_arr_add_real(doc, arr, num); }
bool yyjson_mut_arr_add_sint(yyjson_mut_doc * doc, yyjson_mut_val * arr, int64_t num) { return ::yyjson_mut_arr_add_sint(doc, arr, num); }
bool yyjson_mut_arr_add_str(yyjson_mut_doc * doc, yyjson_mut_val * arr, const char * str) { return ::yyjson_mut_arr_add_str(doc, arr, str); }
bool yyjson_mut_arr_add_strcpy(yyjson_mut_doc * doc, yyjson_mut_val * arr, const char * str) { return ::yyjson_mut_arr_add_strcpy(doc, arr, str); }
bool yyjson_mut_arr_add_strn(yyjson_mut_doc * doc, yyjson_mut_val * arr, const char * str, size_t len) { return ::yyjson_mut_arr_add_strn(doc, arr, str, len); }
bool yyjson_mut_arr_add_strncpy(yyjson_mut_doc * doc, yyjson_mut_val * arr, const char * str, size_t len) { return ::yyjson_mut_arr_add_strncpy(doc, arr, str, len); }
bool yyjson_mut_arr_add_true(yyjson_mut_doc * doc, yyjson_mut_val * arr) { return ::yyjson_mut_arr_add_true(doc, arr); }
bool yyjson_mut_arr_add_uint(yyjson_mut_doc * doc, yyjson_mut_val * arr, uint64_t num) { return ::yyjson_mut_arr_add_uint(doc, arr, num); }
bool yyjson_mut_arr_add_val(yyjson_mut_val * arr, yyjson_mut_val * val) { return ::yyjson_mut_arr_add_val(arr, val); }
bool yyjson_mut_arr_append(yyjson_mut_val * arr, yyjson_mut_val * val) { return ::yyjson_mut_arr_append(arr, val); }
bool yyjson_mut_arr_clear(yyjson_mut_val * arr) { return ::yyjson_mut_arr_clear(arr); }
yyjson_mut_val * yyjson_mut_arr_get(const yyjson_mut_val * arr, size_t idx) { return ::yyjson_mut_arr_get(arr, idx); }
yyjson_mut_val * yyjson_mut_arr_get_first(const yyjson_mut_val * arr) { return ::yyjson_mut_arr_get_first(arr); }
yyjson_mut_val * yyjson_mut_arr_get_last(const yyjson_mut_val * arr) { return ::yyjson_mut_arr_get_last(arr); }
bool yyjson_mut_arr_insert(yyjson_mut_val * arr, yyjson_mut_val * val, size_t idx) { return ::yyjson_mut_arr_insert(arr, val, idx); }
bool yyjson_mut_arr_iter_has_next(yyjson_mut_arr_iter * iter) { return ::yyjson_mut_arr_iter_has_next(iter); }
bool yyjson_mut_arr_iter_init(yyjson_mut_val * arr, yyjson_mut_arr_iter * iter) { return ::yyjson_mut_arr_iter_init(arr, iter); }
yyjson_mut_val * yyjson_mut_arr_iter_next(yyjson_mut_arr_iter * iter) { return ::yyjson_mut_arr_iter_next(iter); }
yyjson_mut_val * yyjson_mut_arr_iter_remove(yyjson_mut_arr_iter * iter) { return ::yyjson_mut_arr_iter_remove(iter); }
yyjson_mut_arr_iter yyjson_mut_arr_iter_with(yyjson_mut_val * arr) { return ::yyjson_mut_arr_iter_with(arr); }
bool yyjson_mut_arr_prepend(yyjson_mut_val * arr, yyjson_mut_val * val) { return ::yyjson_mut_arr_prepend(arr, val); }
yyjson_mut_val * yyjson_mut_arr_remove(yyjson_mut_val * arr, size_t idx) { return ::yyjson_mut_arr_remove(arr, idx); }
yyjson_mut_val * yyjson_mut_arr_remove_first(yyjson_mut_val * arr) { return ::yyjson_mut_arr_remove_first(arr); }
yyjson_mut_val * yyjson_mut_arr_remove_last(yyjson_mut_val * arr) { return ::yyjson_mut_arr_remove_last(arr); }
bool yyjson_mut_arr_remove_range(yyjson_mut_val * arr, size_t _idx, size_t _len) { return ::yyjson_mut_arr_remove_range(arr, _idx, _len); }
yyjson_mut_val * yyjson_mut_arr_replace(yyjson_mut_val * arr, size_t idx, yyjson_mut_val * val) { return ::yyjson_mut_arr_replace(arr, idx, val); }
bool yyjson_mut_arr_rotate(yyjson_mut_val * arr, size_t idx) { return ::yyjson_mut_arr_rotate(arr, idx); }
size_t yyjson_mut_arr_size(const yyjson_mut_val * arr) { return ::yyjson_mut_arr_size(arr); }
yyjson_mut_val * yyjson_mut_arr_with_bool(yyjson_mut_doc * doc, const bool * vals, size_t count) { return ::yyjson_mut_arr_with_bool(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_double(yyjson_mut_doc * doc, const double * vals, size_t count) { return ::yyjson_mut_arr_with_double(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_float(yyjson_mut_doc * doc, const float * vals, size_t count) { return ::yyjson_mut_arr_with_float(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_real(yyjson_mut_doc * doc, const double * vals, size_t count) { return ::yyjson_mut_arr_with_real(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_sint(yyjson_mut_doc * doc, const int64_t * vals, size_t count) { return ::yyjson_mut_arr_with_sint(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_sint16(yyjson_mut_doc * doc, const int16_t * vals, size_t count) { return ::yyjson_mut_arr_with_sint16(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_sint32(yyjson_mut_doc * doc, const int32_t * vals, size_t count) { return ::yyjson_mut_arr_with_sint32(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_sint64(yyjson_mut_doc * doc, const int64_t * vals, size_t count) { return ::yyjson_mut_arr_with_sint64(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_sint8(yyjson_mut_doc * doc, const int8_t * vals, size_t count) { return ::yyjson_mut_arr_with_sint8(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_str(yyjson_mut_doc * doc, const char ** vals, size_t count) { return ::yyjson_mut_arr_with_str(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_strcpy(yyjson_mut_doc * doc, const char ** vals, size_t count) { return ::yyjson_mut_arr_with_strcpy(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_strn(yyjson_mut_doc * doc, const char ** vals, const size_t * lens, size_t count) { return ::yyjson_mut_arr_with_strn(doc, vals, lens, count); }
yyjson_mut_val * yyjson_mut_arr_with_strncpy(yyjson_mut_doc * doc, const char ** vals, const size_t * lens, size_t count) { return ::yyjson_mut_arr_with_strncpy(doc, vals, lens, count); }
yyjson_mut_val * yyjson_mut_arr_with_uint(yyjson_mut_doc * doc, const uint64_t * vals, size_t count) { return ::yyjson_mut_arr_with_uint(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_uint16(yyjson_mut_doc * doc, const uint16_t * vals, size_t count) { return ::yyjson_mut_arr_with_uint16(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_uint32(yyjson_mut_doc * doc, const uint32_t * vals, size_t count) { return ::yyjson_mut_arr_with_uint32(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_uint64(yyjson_mut_doc * doc, const uint64_t * vals, size_t count) { return ::yyjson_mut_arr_with_uint64(doc, vals, count); }
yyjson_mut_val * yyjson_mut_arr_with_uint8(yyjson_mut_doc * doc, const uint8_t * vals, size_t count) { return ::yyjson_mut_arr_with_uint8(doc, vals, count); }
yyjson_mut_val * yyjson_mut_bool(yyjson_mut_doc * doc, bool _val) { return ::yyjson_mut_bool(doc, _val); }
yyjson_mut_val * yyjson_mut_doc_get_pointer(yyjson_mut_doc * doc, const char * ptr) { return ::yyjson_mut_doc_get_pointer(doc, ptr); }
yyjson_mut_val * yyjson_mut_doc_get_pointern(yyjson_mut_doc * doc, const char * ptr, size_t len) { return ::yyjson_mut_doc_get_pointern(doc, ptr, len); }
yyjson_mut_val * yyjson_mut_doc_get_root(yyjson_mut_doc * doc) { return ::yyjson_mut_doc_get_root(doc); }
bool yyjson_mut_doc_ptr_add(yyjson_mut_doc * doc, const char * ptr, yyjson_mut_val * new_val) { return ::yyjson_mut_doc_ptr_add(doc, ptr, new_val); }
bool yyjson_mut_doc_ptr_addn(yyjson_mut_doc * doc, const char * ptr, size_t len, yyjson_mut_val * new_val) { return ::yyjson_mut_doc_ptr_addn(doc, ptr, len, new_val); }
bool yyjson_mut_doc_ptr_addx(yyjson_mut_doc * doc, const char * ptr, size_t len, yyjson_mut_val * new_val, bool create_parent, yyjson_ptr_ctx * ctx, yyjson_ptr_err * err) { return ::yyjson_mut_doc_ptr_addx(doc, ptr, len, new_val, create_parent, ctx, err); }
yyjson_mut_val * yyjson_mut_doc_ptr_get(const yyjson_mut_doc * doc, const char * ptr) { return ::yyjson_mut_doc_ptr_get(doc, ptr); }
yyjson_mut_val * yyjson_mut_doc_ptr_getn(const yyjson_mut_doc * doc, const char * ptr, size_t len) { return ::yyjson_mut_doc_ptr_getn(doc, ptr, len); }
yyjson_mut_val * yyjson_mut_doc_ptr_getx(const yyjson_mut_doc * doc, const char * ptr, size_t len, yyjson_ptr_ctx * ctx, yyjson_ptr_err * err) { return ::yyjson_mut_doc_ptr_getx(doc, ptr, len, ctx, err); }
yyjson_mut_val * yyjson_mut_doc_ptr_remove(yyjson_mut_doc * doc, const char * ptr) { return ::yyjson_mut_doc_ptr_remove(doc, ptr); }
yyjson_mut_val * yyjson_mut_doc_ptr_removen(yyjson_mut_doc * doc, const char * ptr, size_t len) { return ::yyjson_mut_doc_ptr_removen(doc, ptr, len); }
yyjson_mut_val * yyjson_mut_doc_ptr_removex(yyjson_mut_doc * doc, const char * ptr, size_t len, yyjson_ptr_ctx * ctx, yyjson_ptr_err * err) { return ::yyjson_mut_doc_ptr_removex(doc, ptr, len, ctx, err); }
yyjson_mut_val * yyjson_mut_doc_ptr_replace(yyjson_mut_doc * doc, const char * ptr, yyjson_mut_val * new_val) { return ::yyjson_mut_doc_ptr_replace(doc, ptr, new_val); }
yyjson_mut_val * yyjson_mut_doc_ptr_replacen(yyjson_mut_doc * doc, const char * ptr, size_t len, yyjson_mut_val * new_val) { return ::yyjson_mut_doc_ptr_replacen(doc, ptr, len, new_val); }
yyjson_mut_val * yyjson_mut_doc_ptr_replacex(yyjson_mut_doc * doc, const char * ptr, size_t len, yyjson_mut_val * new_val, yyjson_ptr_ctx * ctx, yyjson_ptr_err * err) { return ::yyjson_mut_doc_ptr_replacex(doc, ptr, len, new_val, ctx, err); }
bool yyjson_mut_doc_ptr_set(yyjson_mut_doc * doc, const char * ptr, yyjson_mut_val * new_val) { return ::yyjson_mut_doc_ptr_set(doc, ptr, new_val); }
bool yyjson_mut_doc_ptr_setn(yyjson_mut_doc * doc, const char * ptr, size_t len, yyjson_mut_val * new_val) { return ::yyjson_mut_doc_ptr_setn(doc, ptr, len, new_val); }
bool yyjson_mut_doc_ptr_setx(yyjson_mut_doc * doc, const char * ptr, size_t len, yyjson_mut_val * new_val, bool create_parent, yyjson_ptr_ctx * ctx, yyjson_ptr_err * err) { return ::yyjson_mut_doc_ptr_setx(doc, ptr, len, new_val, create_parent, ctx, err); }
void yyjson_mut_doc_set_root(yyjson_mut_doc * doc, yyjson_mut_val * root) { ::yyjson_mut_doc_set_root(doc, root); }
yyjson_mut_val * yyjson_mut_double(yyjson_mut_doc * doc, double num) { return ::yyjson_mut_double(doc, num); }
bool yyjson_mut_equals(const yyjson_mut_val * lhs, const yyjson_mut_val * rhs) { return ::yyjson_mut_equals(lhs, rhs); }
bool yyjson_mut_equals_str(const yyjson_mut_val * val, const char * str) { return ::yyjson_mut_equals_str(val, str); }
bool yyjson_mut_equals_strn(const yyjson_mut_val * val, const char * str, size_t len) { return ::yyjson_mut_equals_strn(val, str, len); }
yyjson_mut_val * yyjson_mut_false(yyjson_mut_doc * doc) { return ::yyjson_mut_false(doc); }
yyjson_mut_val * yyjson_mut_float(yyjson_mut_doc * doc, float num) { return ::yyjson_mut_float(doc, num); }
bool yyjson_mut_get_bool(const yyjson_mut_val * val) { return ::yyjson_mut_get_bool(val); }
int yyjson_mut_get_int(const yyjson_mut_val * val) { return ::yyjson_mut_get_int(val); }
size_t yyjson_mut_get_len(const yyjson_mut_val * val) { return ::yyjson_mut_get_len(val); }
double yyjson_mut_get_num(const yyjson_mut_val * val) { return ::yyjson_mut_get_num(val); }
yyjson_mut_val * yyjson_mut_get_pointer(yyjson_mut_val * val, const char * ptr) { return ::yyjson_mut_get_pointer(val, ptr); }
yyjson_mut_val * yyjson_mut_get_pointern(yyjson_mut_val * val, const char * ptr, size_t len) { return ::yyjson_mut_get_pointern(val, ptr, len); }
const char * yyjson_mut_get_raw(const yyjson_mut_val * val) { return ::yyjson_mut_get_raw(val); }
double yyjson_mut_get_real(const yyjson_mut_val * val) { return ::yyjson_mut_get_real(val); }
int64_t yyjson_mut_get_sint(const yyjson_mut_val * val) { return ::yyjson_mut_get_sint(val); }
const char * yyjson_mut_get_str(const yyjson_mut_val * val) { return ::yyjson_mut_get_str(val); }
yyjson_subtype yyjson_mut_get_subtype(const yyjson_mut_val * val) { return ::yyjson_mut_get_subtype(val); }
uint8_t yyjson_mut_get_tag(const yyjson_mut_val * val) { return ::yyjson_mut_get_tag(val); }
yyjson_type yyjson_mut_get_type(const yyjson_mut_val * val) { return ::yyjson_mut_get_type(val); }
const char * yyjson_mut_get_type_desc(const yyjson_mut_val * val) { return ::yyjson_mut_get_type_desc(val); }
uint64_t yyjson_mut_get_uint(const yyjson_mut_val * val) { return ::yyjson_mut_get_uint(val); }
yyjson_mut_val * yyjson_mut_int(yyjson_mut_doc * doc, int64_t num) { return ::yyjson_mut_int(doc, num); }
bool yyjson_mut_is_arr(const yyjson_mut_val * val) { return ::yyjson_mut_is_arr(val); }
bool yyjson_mut_is_bool(const yyjson_mut_val * val) { return ::yyjson_mut_is_bool(val); }
bool yyjson_mut_is_ctn(const yyjson_mut_val * val) { return ::yyjson_mut_is_ctn(val); }
bool yyjson_mut_is_false(const yyjson_mut_val * val) { return ::yyjson_mut_is_false(val); }
bool yyjson_mut_is_int(const yyjson_mut_val * val) { return ::yyjson_mut_is_int(val); }
bool yyjson_mut_is_null(const yyjson_mut_val * val) { return ::yyjson_mut_is_null(val); }
bool yyjson_mut_is_num(const yyjson_mut_val * val) { return ::yyjson_mut_is_num(val); }
bool yyjson_mut_is_obj(const yyjson_mut_val * val) { return ::yyjson_mut_is_obj(val); }
bool yyjson_mut_is_raw(const yyjson_mut_val * val) { return ::yyjson_mut_is_raw(val); }
bool yyjson_mut_is_real(const yyjson_mut_val * val) { return ::yyjson_mut_is_real(val); }
bool yyjson_mut_is_sint(const yyjson_mut_val * val) { return ::yyjson_mut_is_sint(val); }
bool yyjson_mut_is_str(const yyjson_mut_val * val) { return ::yyjson_mut_is_str(val); }
bool yyjson_mut_is_true(const yyjson_mut_val * val) { return ::yyjson_mut_is_true(val); }
bool yyjson_mut_is_uint(const yyjson_mut_val * val) { return ::yyjson_mut_is_uint(val); }
yyjson_mut_val * yyjson_mut_null(yyjson_mut_doc * doc) { return ::yyjson_mut_null(doc); }
yyjson_mut_val * yyjson_mut_obj(yyjson_mut_doc * doc) { return ::yyjson_mut_obj(doc); }
bool yyjson_mut_obj_add(yyjson_mut_val * obj, yyjson_mut_val * key, yyjson_mut_val * val) { return ::yyjson_mut_obj_add(obj, key, val); }
yyjson_mut_val * yyjson_mut_obj_add_arr(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key) { return ::yyjson_mut_obj_add_arr(doc, obj, _key); }
bool yyjson_mut_obj_add_bool(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, bool _val) { return ::yyjson_mut_obj_add_bool(doc, obj, _key, _val); }
bool yyjson_mut_obj_add_double(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, double _val) { return ::yyjson_mut_obj_add_double(doc, obj, _key, _val); }
bool yyjson_mut_obj_add_false(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key) { return ::yyjson_mut_obj_add_false(doc, obj, _key); }
bool yyjson_mut_obj_add_float(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, float _val) { return ::yyjson_mut_obj_add_float(doc, obj, _key, _val); }
bool yyjson_mut_obj_add_int(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, int64_t _val) { return ::yyjson_mut_obj_add_int(doc, obj, _key, _val); }
bool yyjson_mut_obj_add_null(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key) { return ::yyjson_mut_obj_add_null(doc, obj, _key); }
yyjson_mut_val * yyjson_mut_obj_add_obj(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key) { return ::yyjson_mut_obj_add_obj(doc, obj, _key); }
bool yyjson_mut_obj_add_real(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, double _val) { return ::yyjson_mut_obj_add_real(doc, obj, _key, _val); }
bool yyjson_mut_obj_add_sint(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, int64_t _val) { return ::yyjson_mut_obj_add_sint(doc, obj, _key, _val); }
bool yyjson_mut_obj_add_str(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, const char * _val) { return ::yyjson_mut_obj_add_str(doc, obj, _key, _val); }
bool yyjson_mut_obj_add_strcpy(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, const char * _val) { return ::yyjson_mut_obj_add_strcpy(doc, obj, _key, _val); }
bool yyjson_mut_obj_add_strn(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, const char * _val, size_t _len) { return ::yyjson_mut_obj_add_strn(doc, obj, _key, _val, _len); }
bool yyjson_mut_obj_add_strncpy(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, const char * _val, size_t _len) { return ::yyjson_mut_obj_add_strncpy(doc, obj, _key, _val, _len); }
bool yyjson_mut_obj_add_true(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key) { return ::yyjson_mut_obj_add_true(doc, obj, _key); }
bool yyjson_mut_obj_add_uint(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, uint64_t _val) { return ::yyjson_mut_obj_add_uint(doc, obj, _key, _val); }
bool yyjson_mut_obj_add_val(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * _key, yyjson_mut_val * _val) { return ::yyjson_mut_obj_add_val(doc, obj, _key, _val); }
bool yyjson_mut_obj_clear(yyjson_mut_val * obj) { return ::yyjson_mut_obj_clear(obj); }
yyjson_mut_val * yyjson_mut_obj_get(const yyjson_mut_val * obj, const char * key) { return ::yyjson_mut_obj_get(obj, key); }
yyjson_mut_val * yyjson_mut_obj_getn(const yyjson_mut_val * obj, const char * _key, size_t key_len) { return ::yyjson_mut_obj_getn(obj, _key, key_len); }
bool yyjson_mut_obj_insert(yyjson_mut_val * obj, yyjson_mut_val * key, yyjson_mut_val * val, size_t idx) { return ::yyjson_mut_obj_insert(obj, key, val, idx); }
yyjson_mut_val * yyjson_mut_obj_iter_get(yyjson_mut_obj_iter * iter, const char * key) { return ::yyjson_mut_obj_iter_get(iter, key); }
yyjson_mut_val * yyjson_mut_obj_iter_get_val(yyjson_mut_val * key) { return ::yyjson_mut_obj_iter_get_val(key); }
yyjson_mut_val * yyjson_mut_obj_iter_getn(yyjson_mut_obj_iter * iter, const char * key, size_t key_len) { return ::yyjson_mut_obj_iter_getn(iter, key, key_len); }
bool yyjson_mut_obj_iter_has_next(yyjson_mut_obj_iter * iter) { return ::yyjson_mut_obj_iter_has_next(iter); }
bool yyjson_mut_obj_iter_init(yyjson_mut_val * obj, yyjson_mut_obj_iter * iter) { return ::yyjson_mut_obj_iter_init(obj, iter); }
yyjson_mut_val * yyjson_mut_obj_iter_next(yyjson_mut_obj_iter * iter) { return ::yyjson_mut_obj_iter_next(iter); }
yyjson_mut_val * yyjson_mut_obj_iter_remove(yyjson_mut_obj_iter * iter) { return ::yyjson_mut_obj_iter_remove(iter); }
yyjson_mut_obj_iter yyjson_mut_obj_iter_with(yyjson_mut_val * obj) { return ::yyjson_mut_obj_iter_with(obj); }
bool yyjson_mut_obj_put(yyjson_mut_val * obj, yyjson_mut_val * key, yyjson_mut_val * val) { return ::yyjson_mut_obj_put(obj, key, val); }
yyjson_mut_val * yyjson_mut_obj_remove(yyjson_mut_val * obj, yyjson_mut_val * key) { return ::yyjson_mut_obj_remove(obj, key); }
yyjson_mut_val * yyjson_mut_obj_remove_key(yyjson_mut_val * obj, const char * key) { return ::yyjson_mut_obj_remove_key(obj, key); }
yyjson_mut_val * yyjson_mut_obj_remove_keyn(yyjson_mut_val * obj, const char * key, size_t key_len) { return ::yyjson_mut_obj_remove_keyn(obj, key, key_len); }
yyjson_mut_val * yyjson_mut_obj_remove_str(yyjson_mut_val * obj, const char * key) { return ::yyjson_mut_obj_remove_str(obj, key); }
yyjson_mut_val * yyjson_mut_obj_remove_strn(yyjson_mut_val * obj, const char * _key, size_t _len) { return ::yyjson_mut_obj_remove_strn(obj, _key, _len); }
bool yyjson_mut_obj_rename_key(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * key, const char * new_key) { return ::yyjson_mut_obj_rename_key(doc, obj, key, new_key); }
bool yyjson_mut_obj_rename_keyn(yyjson_mut_doc * doc, yyjson_mut_val * obj, const char * key, size_t len, const char * new_key, size_t new_len) { return ::yyjson_mut_obj_rename_keyn(doc, obj, key, len, new_key, new_len); }
bool yyjson_mut_obj_replace(yyjson_mut_val * obj, yyjson_mut_val * key, yyjson_mut_val * val) { return ::yyjson_mut_obj_replace(obj, key, val); }
bool yyjson_mut_obj_rotate(yyjson_mut_val * obj, size_t idx) { return ::yyjson_mut_obj_rotate(obj, idx); }
size_t yyjson_mut_obj_size(const yyjson_mut_val * obj) { return ::yyjson_mut_obj_size(obj); }
yyjson_mut_val * yyjson_mut_obj_with_kv(yyjson_mut_doc * doc, const char ** pairs, size_t count) { return ::yyjson_mut_obj_with_kv(doc, pairs, count); }
yyjson_mut_val * yyjson_mut_obj_with_str(yyjson_mut_doc * doc, const char ** keys, const char ** vals, size_t count) { return ::yyjson_mut_obj_with_str(doc, keys, vals, count); }
bool yyjson_mut_ptr_add(yyjson_mut_val * val, const char * ptr, yyjson_mut_val * new_val, yyjson_mut_doc * doc) { return ::yyjson_mut_ptr_add(val, ptr, new_val, doc); }
bool yyjson_mut_ptr_addn(yyjson_mut_val * val, const char * ptr, size_t len, yyjson_mut_val * new_val, yyjson_mut_doc * doc) { return ::yyjson_mut_ptr_addn(val, ptr, len, new_val, doc); }
bool yyjson_mut_ptr_addx(yyjson_mut_val * val, const char * ptr, size_t len, yyjson_mut_val * new_val, yyjson_mut_doc * doc, bool create_parent, yyjson_ptr_ctx * ctx, yyjson_ptr_err * err) { return ::yyjson_mut_ptr_addx(val, ptr, len, new_val, doc, create_parent, ctx, err); }
yyjson_mut_val * yyjson_mut_ptr_get(const yyjson_mut_val * val, const char * ptr) { return ::yyjson_mut_ptr_get(val, ptr); }
yyjson_mut_val * yyjson_mut_ptr_getn(const yyjson_mut_val * val, const char * ptr, size_t len) { return ::yyjson_mut_ptr_getn(val, ptr, len); }
yyjson_mut_val * yyjson_mut_ptr_getx(const yyjson_mut_val * val, const char * ptr, size_t len, yyjson_ptr_ctx * ctx, yyjson_ptr_err * err) { return ::yyjson_mut_ptr_getx(val, ptr, len, ctx, err); }
yyjson_mut_val * yyjson_mut_ptr_remove(yyjson_mut_val * val, const char * ptr) { return ::yyjson_mut_ptr_remove(val, ptr); }
yyjson_mut_val * yyjson_mut_ptr_removen(yyjson_mut_val * val, const char * ptr, size_t len) { return ::yyjson_mut_ptr_removen(val, ptr, len); }
yyjson_mut_val * yyjson_mut_ptr_removex(yyjson_mut_val * val, const char * ptr, size_t len, yyjson_ptr_ctx * ctx, yyjson_ptr_err * err) { return ::yyjson_mut_ptr_removex(val, ptr, len, ctx, err); }
yyjson_mut_val * yyjson_mut_ptr_replace(yyjson_mut_val * val, const char * ptr, yyjson_mut_val * new_val) { return ::yyjson_mut_ptr_replace(val, ptr, new_val); }
yyjson_mut_val * yyjson_mut_ptr_replacen(yyjson_mut_val * val, const char * ptr, size_t len, yyjson_mut_val * new_val) { return ::yyjson_mut_ptr_replacen(val, ptr, len, new_val); }
yyjson_mut_val * yyjson_mut_ptr_replacex(yyjson_mut_val * val, const char * ptr, size_t len, yyjson_mut_val * new_val, yyjson_ptr_ctx * ctx, yyjson_ptr_err * err) { return ::yyjson_mut_ptr_replacex(val, ptr, len, new_val, ctx, err); }
bool yyjson_mut_ptr_set(yyjson_mut_val * val, const char * ptr, yyjson_mut_val * new_val, yyjson_mut_doc * doc) { return ::yyjson_mut_ptr_set(val, ptr, new_val, doc); }
bool yyjson_mut_ptr_setn(yyjson_mut_val * val, const char * ptr, size_t len, yyjson_mut_val * new_val, yyjson_mut_doc * doc) { return ::yyjson_mut_ptr_setn(val, ptr, len, new_val, doc); }
bool yyjson_mut_ptr_setx(yyjson_mut_val * val, const char * ptr, size_t len, yyjson_mut_val * new_val, yyjson_mut_doc * doc, bool create_parent, yyjson_ptr_ctx * ctx, yyjson_ptr_err * err) { return ::yyjson_mut_ptr_setx(val, ptr, len, new_val, doc, create_parent, ctx, err); }
yyjson_mut_val * yyjson_mut_raw(yyjson_mut_doc * doc, const char * str) { return ::yyjson_mut_raw(doc, str); }
yyjson_mut_val * yyjson_mut_rawcpy(yyjson_mut_doc * doc, const char * str) { return ::yyjson_mut_rawcpy(doc, str); }
yyjson_mut_val * yyjson_mut_rawn(yyjson_mut_doc * doc, const char * str, size_t len) { return ::yyjson_mut_rawn(doc, str, len); }
yyjson_mut_val * yyjson_mut_rawncpy(yyjson_mut_doc * doc, const char * str, size_t len) { return ::yyjson_mut_rawncpy(doc, str, len); }
const char * yyjson_mut_read_number(const char * dat, yyjson_mut_val * val, yyjson_read_flag flg, const yyjson_alc * alc, yyjson_read_err * err) { return ::yyjson_mut_read_number(dat, val, flg, alc, err); }
yyjson_mut_val * yyjson_mut_real(yyjson_mut_doc * doc, double num) { return ::yyjson_mut_real(doc, num); }
bool yyjson_mut_set_arr(yyjson_mut_val * val) { return ::yyjson_mut_set_arr(val); }
bool yyjson_mut_set_bool(yyjson_mut_val * val, bool num) { return ::yyjson_mut_set_bool(val, num); }
bool yyjson_mut_set_double(yyjson_mut_val * val, double num) { return ::yyjson_mut_set_double(val, num); }
bool yyjson_mut_set_float(yyjson_mut_val * val, float num) { return ::yyjson_mut_set_float(val, num); }
bool yyjson_mut_set_fp_to_fixed(yyjson_mut_val * val, int prec) { return ::yyjson_mut_set_fp_to_fixed(val, prec); }
bool yyjson_mut_set_fp_to_float(yyjson_mut_val * val, bool flt) { return ::yyjson_mut_set_fp_to_float(val, flt); }
bool yyjson_mut_set_int(yyjson_mut_val * val, int64_t num) { return ::yyjson_mut_set_int(val, num); }
bool yyjson_mut_set_null(yyjson_mut_val * val) { return ::yyjson_mut_set_null(val); }
bool yyjson_mut_set_obj(yyjson_mut_val * val) { return ::yyjson_mut_set_obj(val); }
bool yyjson_mut_set_raw(yyjson_mut_val * val, const char * raw, size_t len) { return ::yyjson_mut_set_raw(val, raw, len); }
bool yyjson_mut_set_real(yyjson_mut_val * val, double num) { return ::yyjson_mut_set_real(val, num); }
bool yyjson_mut_set_sint(yyjson_mut_val * val, int64_t num) { return ::yyjson_mut_set_sint(val, num); }
bool yyjson_mut_set_str(yyjson_mut_val * val, const char * str) { return ::yyjson_mut_set_str(val, str); }
bool yyjson_mut_set_str_noesc(yyjson_mut_val * val, bool noesc) { return ::yyjson_mut_set_str_noesc(val, noesc); }
bool yyjson_mut_set_strn(yyjson_mut_val * val, const char * str, size_t len) { return ::yyjson_mut_set_strn(val, str, len); }
bool yyjson_mut_set_uint(yyjson_mut_val * val, uint64_t num) { return ::yyjson_mut_set_uint(val, num); }
yyjson_mut_val * yyjson_mut_sint(yyjson_mut_doc * doc, int64_t num) { return ::yyjson_mut_sint(doc, num); }
yyjson_mut_val * yyjson_mut_str(yyjson_mut_doc * doc, const char * str) { return ::yyjson_mut_str(doc, str); }
yyjson_mut_val * yyjson_mut_strcpy(yyjson_mut_doc * doc, const char * str) { return ::yyjson_mut_strcpy(doc, str); }
yyjson_mut_val * yyjson_mut_strn(yyjson_mut_doc * doc, const char * str, size_t len) { return ::yyjson_mut_strn(doc, str, len); }
yyjson_mut_val * yyjson_mut_strncpy(yyjson_mut_doc * doc, const char * str, size_t len) { return ::yyjson_mut_strncpy(doc, str, len); }
yyjson_mut_val * yyjson_mut_true(yyjson_mut_doc * doc) { return ::yyjson_mut_true(doc); }
yyjson_mut_val * yyjson_mut_uint(yyjson_mut_doc * doc, uint64_t num) { return ::yyjson_mut_uint(doc, num); }
char * yyjson_mut_val_write(const yyjson_mut_val * val, yyjson_write_flag flg, size_t * len) { return ::yyjson_mut_val_write(val, flg, len); }
char * yyjson_mut_write(const yyjson_mut_doc * doc, yyjson_write_flag flg, size_t * len) { return ::yyjson_mut_write(doc, flg, len); }
char * yyjson_mut_write_number(const yyjson_mut_val * val, char * buf) { return ::yyjson_mut_write_number(val, buf); }
yyjson_val * yyjson_obj_get(const yyjson_val * obj, const char * key) { return ::yyjson_obj_get(obj, key); }
yyjson_val * yyjson_obj_getn(const yyjson_val * obj, const char * _key, size_t key_len) { return ::yyjson_obj_getn(obj, _key, key_len); }
yyjson_val * yyjson_obj_iter_get(yyjson_obj_iter * iter, const char * key) { return ::yyjson_obj_iter_get(iter, key); }
yyjson_val * yyjson_obj_iter_get_val(yyjson_val * key) { return ::yyjson_obj_iter_get_val(key); }
yyjson_val * yyjson_obj_iter_getn(yyjson_obj_iter * iter, const char * key, size_t key_len) { return ::yyjson_obj_iter_getn(iter, key, key_len); }
bool yyjson_obj_iter_has_next(yyjson_obj_iter * iter) { return ::yyjson_obj_iter_has_next(iter); }
bool yyjson_obj_iter_init(const yyjson_val * obj, yyjson_obj_iter * iter) { return ::yyjson_obj_iter_init(obj, iter); }
yyjson_val * yyjson_obj_iter_next(yyjson_obj_iter * iter) { return ::yyjson_obj_iter_next(iter); }
yyjson_obj_iter yyjson_obj_iter_with(const yyjson_val * obj) { return ::yyjson_obj_iter_with(obj); }
size_t yyjson_obj_size(const yyjson_val * obj) { return ::yyjson_obj_size(obj); }
bool yyjson_ptr_ctx_append(yyjson_ptr_ctx * ctx, yyjson_mut_val * key, yyjson_mut_val * val) { return ::yyjson_ptr_ctx_append(ctx, key, val); }
bool yyjson_ptr_ctx_remove(yyjson_ptr_ctx * ctx) { return ::yyjson_ptr_ctx_remove(ctx); }
bool yyjson_ptr_ctx_replace(yyjson_ptr_ctx * ctx, yyjson_mut_val * val) { return ::yyjson_ptr_ctx_replace(ctx, val); }
yyjson_val * yyjson_ptr_get(const yyjson_val * val, const char * ptr) { return ::yyjson_ptr_get(val, ptr); }
bool yyjson_ptr_get_bool(const yyjson_val * root, const char * ptr, bool * value) { return ::yyjson_ptr_get_bool(root, ptr, value); }
bool yyjson_ptr_get_num(const yyjson_val * root, const char * ptr, double * value) { return ::yyjson_ptr_get_num(root, ptr, value); }
bool yyjson_ptr_get_real(const yyjson_val * root, const char * ptr, double * value) { return ::yyjson_ptr_get_real(root, ptr, value); }
bool yyjson_ptr_get_sint(const yyjson_val * root, const char * ptr, int64_t * value) { return ::yyjson_ptr_get_sint(root, ptr, value); }
bool yyjson_ptr_get_str(const yyjson_val * root, const char * ptr, const char ** value) { return ::yyjson_ptr_get_str(root, ptr, value); }
bool yyjson_ptr_get_uint(const yyjson_val * root, const char * ptr, uint64_t * value) { return ::yyjson_ptr_get_uint(root, ptr, value); }
yyjson_val * yyjson_ptr_getn(const yyjson_val * val, const char * ptr, size_t len) { return ::yyjson_ptr_getn(val, ptr, len); }
yyjson_val * yyjson_ptr_getx(const yyjson_val * val, const char * ptr, size_t len, yyjson_ptr_err * err) { return ::yyjson_ptr_getx(val, ptr, len, err); }
yyjson_doc * yyjson_read(const char * dat, size_t len, yyjson_read_flag flg) { return ::yyjson_read(dat, len, flg); }
size_t yyjson_read_max_memory_usage(size_t len, yyjson_read_flag flg) { return ::yyjson_read_max_memory_usage(len, flg); }
bool yyjson_set_bool(yyjson_val * val, bool num) { return ::yyjson_set_bool(val, num); }
bool yyjson_set_double(yyjson_val * val, double num) { return ::yyjson_set_double(val, num); }
bool yyjson_set_float(yyjson_val * val, float num) { return ::yyjson_set_float(val, num); }
bool yyjson_set_fp_to_fixed(yyjson_val * val, int prec) { return ::yyjson_set_fp_to_fixed(val, prec); }
bool yyjson_set_fp_to_float(yyjson_val * val, bool flt) { return ::yyjson_set_fp_to_float(val, flt); }
bool yyjson_set_int(yyjson_val * val, int64_t num) { return ::yyjson_set_int(val, num); }
bool yyjson_set_null(yyjson_val * val) { return ::yyjson_set_null(val); }
bool yyjson_set_raw(yyjson_val * val, const char * raw, size_t len) { return ::yyjson_set_raw(val, raw, len); }
bool yyjson_set_real(yyjson_val * val, double num) { return ::yyjson_set_real(val, num); }
bool yyjson_set_sint(yyjson_val * val, int64_t num) { return ::yyjson_set_sint(val, num); }
bool yyjson_set_str(yyjson_val * val, const char * str) { return ::yyjson_set_str(val, str); }
bool yyjson_set_str_noesc(yyjson_val * val, bool noesc) { return ::yyjson_set_str_noesc(val, noesc); }
bool yyjson_set_strn(yyjson_val * val, const char * str, size_t len) { return ::yyjson_set_strn(val, str, len); }
bool yyjson_set_uint(yyjson_val * val, uint64_t num) { return ::yyjson_set_uint(val, num); }
char * yyjson_val_write(const yyjson_val * val, yyjson_write_flag flg, size_t * len) { return ::yyjson_val_write(val, flg, len); }
char * yyjson_write(const yyjson_doc * doc, yyjson_write_flag flg, size_t * len) { return ::yyjson_write(doc, flg, len); }
yyjson_val * unsafe_yyjson_get_first(const yyjson_val * ctn) { return ::unsafe_yyjson_get_first(ctn); }
yyjson_val * unsafe_yyjson_get_next(const yyjson_val * val) { return ::unsafe_yyjson_get_next(val); }

}  // namespace mcpplibs::mwrap::yyjson
