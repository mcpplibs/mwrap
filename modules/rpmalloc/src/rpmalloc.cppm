// mcpplibs.mwrap.rpmalloc — rpmalloc 2.0.1 lock-free thread-caching allocator as a C++ module.
// Every exported name is the upstream global, unchanged; constants are in .macros, re-exported here.
module;
#include <rpmalloc.h>

export module mcpplibs.mwrap.rpmalloc;

export import mcpplibs.mwrap.rpmalloc.macros;

// types
export using ::rpmalloc_config_t;
export using ::rpmalloc_global_statistics_t;
export using ::rpmalloc_interface_t;
export using ::rpmalloc_thread_statistics_t;

// functions
export using ::rpaligned_alloc;
export using ::rpaligned_calloc;
export using ::rpaligned_realloc;
export using ::rpaligned_zalloc;
export using ::rpcalloc;
export using ::rpfree;
export using ::rpmalloc;
export using ::rpmalloc_config;
export using ::rpmalloc_dump_statistics;
export using ::rpmalloc_finalize;
export using ::rpmalloc_global_statistics;
export using ::rpmalloc_initialize;
export using ::rpmalloc_initialize_config;
export using ::rpmalloc_is_thread_initialized;
export using ::rpmalloc_linker_reference;
export using ::rpmalloc_thread_collect;
export using ::rpmalloc_thread_finalize;
export using ::rpmalloc_thread_initialize;
export using ::rpmalloc_thread_statistics;
export using ::rpmalloc_usable_size;
export using ::rpmemalign;
export using ::rpposix_memalign;
export using ::rprealloc;
export using ::rpzalloc;
