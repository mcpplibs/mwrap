// mcpplibs.mwrap.readerwriterqueue — lock-free single-producer single-consumer queue as a C++ module.
// Every exported name is the upstream global, unchanged; cache-line/feature macros are in .macros.
module;
#include <readerwriterqueue.h>
#include <readerwritercircularbuffer.h>

export module mcpplibs.mwrap.readerwriterqueue;

export import mcpplibs.mwrap.readerwriterqueue.macros;

export namespace moodycamel {
// types
using ::moodycamel::BlockingReaderWriterCircularBuffer;
using ::moodycamel::BlockingReaderWriterQueue;
using ::moodycamel::ReaderWriterQueue;
using ::moodycamel::memory_order;
using ::moodycamel::weak_atomic;
// enumerators
using ::moodycamel::memory_order_acq_rel;
using ::moodycamel::memory_order_acquire;
using ::moodycamel::memory_order_relaxed;
using ::moodycamel::memory_order_release;
using ::moodycamel::memory_order_seq_cst;
using ::moodycamel::memory_order_sync;
// functions
using ::moodycamel::compiler_fence;
using ::moodycamel::fence;
}
