// mcpplibs.mwrap.uchardet — uchardet universal charset detection library (C API), as a C module.
// Every exported name is the upstream global, unchanged.
module;
#include <uchardet.h>

export module mcpplibs.mwrap.uchardet;

// types
export using ::uchardet_t;

// functions
export using ::uchardet_data_end;
export using ::uchardet_delete;
export using ::uchardet_get_charset;
export using ::uchardet_handle_data;
export using ::uchardet_new;
export using ::uchardet_reset;
