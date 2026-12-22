// <mwrap/trantor/macros.hpp> --- trantor's logging macros. A named module cannot export a macro:
// include this header and `import mcpplibs.mwrap.trantor;`. The definitions are upstream's
// (trantor 1.5.29, <trantor/utils/Logger.h>, BSD-3-Clause), word for word, so that the upstream
// header included beside this one defines them again without a clash.
#ifndef MWRAP_TRANTOR_MACROS_HPP
#define MWRAP_TRANTOR_MACROS_HPP

#ifndef LOG_TRACE

#define TRANTOR_IF_(cond) for (int _r = 0; _r == 0 && (cond); _r = 1)

#ifdef NDEBUG
#define LOG_TRACE                                                          \
    TRANTOR_IF_(0)                                                         \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kTrace, __func__) \
        .stream()
#else
#define LOG_TRACE                                                          \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kTrace)    \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kTrace, __func__) \
        .stream()
#define LOG_TRACE_TO(index)                                                \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kTrace)    \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kTrace, __func__) \
        .setIndex(index)                                                   \
        .stream()

#endif

#define LOG_DEBUG                                                          \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kDebug)    \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kDebug, __func__) \
        .stream()
#define LOG_DEBUG_TO(index)                                                \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kDebug)    \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kDebug, __func__) \
        .setIndex(index)                                                   \
        .stream()
#define LOG_INFO                                                       \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kInfo) \
    trantor::Logger(__FILE__, __LINE__).stream()
#define LOG_INFO_TO(index)                                             \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kInfo) \
    trantor::Logger(__FILE__, __LINE__).setIndex(index).stream()
#define LOG_WARN \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kWarn).stream()
#define LOG_WARN_TO(index)                                      \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kWarn) \
        .setIndex(index)                                        \
        .stream()
#define LOG_ERROR \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kError).stream()
#define LOG_ERROR_TO(index)                                      \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kError) \
        .setIndex(index)                                         \
        .stream()
#define LOG_FATAL \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kFatal).stream()
#define LOG_FATAL_TO(index)                                      \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kFatal) \
        .setIndex(index)                                         \
        .stream()
#define LOG_SYSERR trantor::Logger(__FILE__, __LINE__, true).stream()
#define LOG_SYSERR_TO(index) \
    trantor::Logger(__FILE__, __LINE__, true).setIndex(index).stream()

// LOG_COMPACT_... begin block
#define LOG_COMPACT_DEBUG                                               \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kDebug) \
    trantor::Logger(trantor::Logger::kDebug).stream()
#define LOG_COMPACT_DEBUG_TO(index)                                     \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kDebug) \
    trantor::Logger(trantor::Logger::kDebug).setIndex(index).stream()
#define LOG_COMPACT_INFO                                               \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kInfo) \
    trantor::Logger().stream()
#define LOG_COMPACT_INFO_TO(index)                                     \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kInfo) \
    trantor::Logger().setIndex(index).stream()
#define LOG_COMPACT_WARN trantor::Logger(trantor::Logger::kWarn).stream()
#define LOG_COMPACT_WARN_TO(index) \
    trantor::Logger(trantor::Logger::kWarn).setIndex(index).stream()
#define LOG_COMPACT_ERROR trantor::Logger(trantor::Logger::kError).stream()
#define LOG_COMPACT_ERROR_TO(index) \
    trantor::Logger(trantor::Logger::kError).setIndex(index).stream()
#define LOG_COMPACT_FATAL trantor::Logger(trantor::Logger::kFatal).stream()
#define LOG_COMPACT_FATAL_TO(index) \
    trantor::Logger(trantor::Logger::kFatal).setIndex(index).stream()
#define LOG_COMPACT_SYSERR trantor::Logger(true).stream()
#define LOG_COMPACT_SYSERR_TO(index) \
    trantor::Logger(true).setIndex(index).stream()
// LOG_COMPACT_... end block

#define LOG_RAW trantor::RawLogger().stream()
#define LOG_RAW_TO(index) trantor::RawLogger().setIndex(index).stream()

#define LOG_TRACE_IF(cond)                                                  \
    TRANTOR_IF_((trantor::Logger::logLevel() <= trantor::Logger::kTrace) && \
                (cond))                                                     \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kTrace, __func__)  \
        .stream()
#define LOG_DEBUG_IF(cond)                                                  \
    TRANTOR_IF_((trantor::Logger::logLevel() <= trantor::Logger::kDebug) && \
                (cond))                                                     \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kDebug, __func__)  \
        .stream()
#define LOG_INFO_IF(cond)                                                  \
    TRANTOR_IF_((trantor::Logger::logLevel() <= trantor::Logger::kInfo) && \
                (cond))                                                    \
    trantor::Logger(__FILE__, __LINE__).stream()
#define LOG_WARN_IF(cond) \
    TRANTOR_IF_(cond)     \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kWarn).stream()
#define LOG_ERROR_IF(cond) \
    TRANTOR_IF_(cond)      \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kError).stream()
#define LOG_FATAL_IF(cond) \
    TRANTOR_IF_(cond)      \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kFatal).stream()

#ifdef NDEBUG
#define DLOG_TRACE                                                         \
    TRANTOR_IF_(0)                                                         \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kTrace, __func__) \
        .stream()
#define DLOG_DEBUG                                                         \
    TRANTOR_IF_(0)                                                         \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kDebug, __func__) \
        .stream()
#define DLOG_INFO  \
    TRANTOR_IF_(0) \
    trantor::Logger(__FILE__, __LINE__).stream()
#define DLOG_WARN  \
    TRANTOR_IF_(0) \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kWarn).stream()
#define DLOG_ERROR \
    TRANTOR_IF_(0) \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kError).stream()
#define DLOG_FATAL \
    TRANTOR_IF_(0) \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kFatal).stream()

#define DLOG_TRACE_IF(cond)                                                \
    TRANTOR_IF_(0)                                                         \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kTrace, __func__) \
        .stream()
#define DLOG_DEBUG_IF(cond)                                                \
    TRANTOR_IF_(0)                                                         \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kDebug, __func__) \
        .stream()
#define DLOG_INFO_IF(cond) \
    TRANTOR_IF_(0)         \
    trantor::Logger(__FILE__, __LINE__).stream()
#define DLOG_WARN_IF(cond) \
    TRANTOR_IF_(0)         \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kWarn).stream()
#define DLOG_ERROR_IF(cond) \
    TRANTOR_IF_(0)          \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kError).stream()
#define DLOG_FATAL_IF(cond) \
    TRANTOR_IF_(0)          \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kFatal).stream()
#else
#define DLOG_TRACE                                                         \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kTrace)    \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kTrace, __func__) \
        .stream()
#define DLOG_DEBUG                                                         \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kDebug)    \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kDebug, __func__) \
        .stream()
#define DLOG_INFO                                                      \
    TRANTOR_IF_(trantor::Logger::logLevel() <= trantor::Logger::kInfo) \
    trantor::Logger(__FILE__, __LINE__).stream()
#define DLOG_WARN \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kWarn).stream()
#define DLOG_ERROR \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kError).stream()
#define DLOG_FATAL \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kFatal).stream()

#define DLOG_TRACE_IF(cond)                                                 \
    TRANTOR_IF_((trantor::Logger::logLevel() <= trantor::Logger::kTrace) && \
                (cond))                                                     \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kTrace, __func__)  \
        .stream()
#define DLOG_DEBUG_IF(cond)                                                 \
    TRANTOR_IF_((trantor::Logger::logLevel() <= trantor::Logger::kDebug) && \
                (cond))                                                     \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kDebug, __func__)  \
        .stream()
#define DLOG_INFO_IF(cond)                                                 \
    TRANTOR_IF_((trantor::Logger::logLevel() <= trantor::Logger::kInfo) && \
                (cond))                                                    \
    trantor::Logger(__FILE__, __LINE__).stream()
#define DLOG_WARN_IF(cond) \
    TRANTOR_IF_(cond)      \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kWarn).stream()
#define DLOG_ERROR_IF(cond) \
    TRANTOR_IF_(cond)       \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kError).stream()
#define DLOG_FATAL_IF(cond) \
    TRANTOR_IF_(cond)       \
    trantor::Logger(__FILE__, __LINE__, trantor::Logger::kFatal).stream()
#endif

#endif  // LOG_TRACE

#endif  // MWRAP_TRANTOR_MACROS_HPP
