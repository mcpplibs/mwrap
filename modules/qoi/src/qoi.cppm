// mcpplibs.mwrap.qoi — Quite OK Image Format (QOI) lossless image codec as a C++ module.
// Every exported name is the upstream global, unchanged; constants are in .macros, re-exported here.
module;
#include <qoi.h>

export module mcpplibs.mwrap.qoi;

export import mcpplibs.mwrap.qoi.macros;

// types
export using ::qoi_desc;

// functions
export using ::qoi_decode;
export using ::qoi_encode;
export using ::qoi_read;
export using ::qoi_write;
