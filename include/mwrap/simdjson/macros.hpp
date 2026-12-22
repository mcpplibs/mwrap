// <mwrap/simdjson/macros.hpp> — the single control-flow macro of <simdjson.h> that cannot be a
// C++23 function (it executes `return _err;` in the caller's scope). No upstream header is included.
#ifndef MWRAP_SIMDJSON_MACROS_HPP
#define MWRAP_SIMDJSON_MACROS_HPP

#ifndef SIMDJSON_TRY
#define SIMDJSON_TRY(EXPR) { auto _err = (EXPR); if (_err) { return _err; } }
#endif

#endif
