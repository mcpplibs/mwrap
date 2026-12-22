// mcpplibs.mwrap.readerwriterqueue.macros — portable value macros of readerwriterqueue, under their
// original names in mcpplibs::mwrap::readerwriterqueue::macros (no macros.hpp needed).
module;
#include <readerwriterqueue.h>
#include <readerwritercircularbuffer.h>

namespace mwrap_readerwriterqueue_capture {
inline constexpr auto value_MOODYCAMEL_CACHE_LINE_SIZE = (MOODYCAMEL_CACHE_LINE_SIZE);
inline constexpr auto value_MOODYCAMEL_HAS_EMPLACE = (MOODYCAMEL_HAS_EMPLACE);
}  // namespace mwrap_readerwriterqueue_capture

#undef MOODYCAMEL_CACHE_LINE_SIZE
#undef MOODYCAMEL_HAS_EMPLACE

export module mcpplibs.mwrap.readerwriterqueue.macros;

export namespace mcpplibs::mwrap::readerwriterqueue::macros {
inline constexpr auto MOODYCAMEL_CACHE_LINE_SIZE = mwrap_readerwriterqueue_capture::value_MOODYCAMEL_CACHE_LINE_SIZE;
inline constexpr auto MOODYCAMEL_HAS_EMPLACE = mwrap_readerwriterqueue_capture::value_MOODYCAMEL_HAS_EMPLACE;
}  // namespace mcpplibs::mwrap::readerwriterqueue::macros
