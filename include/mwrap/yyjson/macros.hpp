// <mwrap/yyjson/macros.hpp> — the loop macros of <yyjson.h> that cannot be C++23 functions, for a
// unit that imports mcpplibs.mwrap.yyjson. Include it before the first import.
//
// Does not include <yyjson.h>: prefer the pure-module `yyjson_*_iter_*` API when avoiding macros.
// The two `unsafe_yyjson_get_{first,next}` helpers used by the immutable loop macros are exported
// from mcpplibs::mwrap::yyjson. Uses `nullptr` so no <cstddef> include is needed either.
#ifndef MWRAP_YYJSON_MACROS_HPP
#define MWRAP_YYJSON_MACROS_HPP

#ifndef yyjson_arr_foreach
#define yyjson_arr_foreach(arr, idx, max, val) \
    for ((idx) = 0, \
        (max) = yyjson_arr_size(arr), \
        (val) = yyjson_arr_get_first(arr); \
        (idx) < (max); \
        (idx)++, \
        (val) = unsafe_yyjson_get_next(val))
#endif

#ifndef yyjson_obj_foreach
#define yyjson_obj_foreach(obj, idx, max, key, val) \
    for ((idx) = 0, \
        (max) = yyjson_obj_size(obj), \
        (key) = (obj) ? unsafe_yyjson_get_first(obj) : nullptr, \
        (val) = (key) + 1; \
        (idx) < (max); \
        (idx)++, \
        (key) = unsafe_yyjson_get_next(val), \
        (val) = (key) + 1)
#endif

#ifndef yyjson_mut_arr_foreach
#define yyjson_mut_arr_foreach(arr, idx, max, val) \
    for ((idx) = 0, \
        (max) = yyjson_mut_arr_size(arr), \
        (val) = yyjson_mut_arr_get_first(arr); \
        (idx) < (max); \
        (idx)++, \
        (val) = (val)->next)
#endif

#ifndef yyjson_mut_obj_foreach
#define yyjson_mut_obj_foreach(obj, idx, max, key, val) \
    for ((idx) = 0, \
        (max) = yyjson_mut_obj_size(obj), \
        (key) = (max) ? ((yyjson_mut_val *)(obj)->uni.ptr)->next->next : nullptr, \
        (val) = (key) ? (key)->next : nullptr; \
        (idx) < (max); \
        (idx)++, \
        (key) = (val)->next, \
        (val) = (key)->next)
#endif

#endif
