// <mwrap/yyjson/macros.hpp> — the loop macros of <yyjson.h> that have to stay macros, for a unit
// that imports mcpplibs.mwrap.yyjson. Include it before the first import.
//
// kept: yyjson_arr_foreach yyjson_obj_foreach yyjson_mut_arr_foreach yyjson_mut_obj_foreach
// The four iteration helpers expand to `for (...)` loops and call upstream internal helpers
// (`unsafe_yyjson_get_first`, `unsafe_yyjson_get_next`), so they come verbatim from <yyjson.h>.
#ifndef MWRAP_YYJSON_MACROS_HPP
#define MWRAP_YYJSON_MACROS_HPP

#include <yyjson.h>

#endif
