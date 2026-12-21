// <mwrap/llhttp/macros.hpp> — the macros of <llhttp.h> that have to stay macros, for a unit that imports
// mcpplibs.mwrap.llhttp. Include it before the first import.
//
// kept: HTTP_ERRNO_MAP HTTP_METHOD_MAP RTSP_METHOD_MAP HTTP_ALL_METHOD_MAP HTTP_STATUS_MAP
// The five tables are X-macros: each expands its argument once a row (`XX(0, DELETE, DELETE)`), so they stay
// macros. They are upstream's, from <llhttp.h> itself (the declarations it brings name the module's entities).
#ifndef MWRAP_LLHTTP_MACROS_HPP
#define MWRAP_LLHTTP_MACROS_HPP

#include <llhttp.h>

#endif
