// mcpplibs.mwrap.spdlog — a C++23 module wrapper over the compat.spdlog provider.
//
// The upstream headers stay in the global module fragment: their declarations
// keep their original names, namespaces, type identities and behaviour. The
// module purview re-exports the public entities with using-declarations, so
// consumers keep writing `spdlog::logger`, `spdlog::info`, `spdlog::sinks::…`.
//
// Preprocessing macros (SPDLOG_INFO, SPDLOG_LOGGER_*, …) cannot be exported by
// a named module and are intentionally not mapped in this release. Use the
// function/class API exported here instead; a later revision can add
// mcpplibs::mwrap::spdlog::macros and <mwrap/spdlog/macros.hpp>.
module;

#include <spdlog/spdlog.h>
#include <spdlog/pattern_formatter.h>
#include <spdlog/async.h>
#include <spdlog/mdc.h>
#include <spdlog/stopwatch.h>

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/stdout_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/daily_file_sink.h>
#include <spdlog/sinks/hourly_file_sink.h>
#include <spdlog/sinks/ostream_sink.h>
#include <spdlog/sinks/null_sink.h>
#include <spdlog/sinks/callback_sink.h>
#include <spdlog/sinks/dist_sink.h>
#include <spdlog/sinks/dup_filter_sink.h>
#include <spdlog/sinks/ringbuffer_sink.h>

export module mcpplibs.mwrap.spdlog;

import std;

// The upstream names are re-exported in their original namespace. Every
// wrapper-owned addition would live in mcpplibs::mwrap::spdlog instead; this
// release has none.
export namespace spdlog {

// --- common.h -------------------------------------------------------------

using ::spdlog::filename_t;
using ::spdlog::log_clock;
using ::spdlog::sink_ptr;
using ::spdlog::sinks_init_list;
using ::spdlog::err_handler;
using ::spdlog::string_view_t;
using ::spdlog::memory_buf_t;
using ::spdlog::format_string_t;
#ifndef SPDLOG_USE_STD_FORMAT
using ::spdlog::fmt_runtime_string;  // the fmt path only; std::format has no runtime-format wrapper here
#endif
using ::spdlog::level_t;

using ::spdlog::is_convertible_to_any_format_string;
using ::spdlog::is_convertible_to_basic_format_string;

using ::spdlog::color_mode;
using ::spdlog::pattern_time_type;

using ::spdlog::spdlog_ex;
using ::spdlog::throw_spdlog_ex;
using ::spdlog::source_loc;
using ::spdlog::file_event_handlers;

namespace level {
using ::spdlog::level::level_enum;
using ::spdlog::level::trace;
using ::spdlog::level::debug;
using ::spdlog::level::info;
using ::spdlog::level::warn;
using ::spdlog::level::err;
using ::spdlog::level::critical;
using ::spdlog::level::off;
using ::spdlog::level::n_levels;
using ::spdlog::level::to_string_view;
using ::spdlog::level::to_short_c_str;
using ::spdlog::level::from_str;
}  // namespace level

// --- formatter.h / pattern_formatter.h ------------------------------------

using ::spdlog::formatter;
using ::spdlog::custom_flag_formatter;
using ::spdlog::pattern_formatter;

// --- logger.h -------------------------------------------------------------

using ::spdlog::logger;

// --- spdlog.h -------------------------------------------------------------

using ::spdlog::default_factory;
using ::spdlog::synchronous_factory;
using ::spdlog::create;
using ::spdlog::initialize_logger;
using ::spdlog::get;
using ::spdlog::set_formatter;
using ::spdlog::set_pattern;
using ::spdlog::enable_backtrace;
using ::spdlog::disable_backtrace;
using ::spdlog::dump_backtrace;
using ::spdlog::get_level;
using ::spdlog::set_level;
using ::spdlog::should_log;
using ::spdlog::flush_on;
using ::spdlog::flush_every;
using ::spdlog::set_error_handler;
using ::spdlog::register_logger;
using ::spdlog::register_or_replace;
using ::spdlog::apply_all;
using ::spdlog::drop;
using ::spdlog::drop_all;
using ::spdlog::shutdown;
using ::spdlog::swap;
using ::spdlog::set_automatic_registration;
using ::spdlog::default_logger;
using ::spdlog::default_logger_raw;
using ::spdlog::set_default_logger;
using ::spdlog::thread_pool;
using ::spdlog::apply_logger_env_levels;

using ::spdlog::log;
using ::spdlog::trace;
using ::spdlog::debug;
using ::spdlog::info;
using ::spdlog::warn;
using ::spdlog::error;
using ::spdlog::critical;

// --- sinks/stdout_color_sinks.h / sinks/stdout_sinks.h --------------------

using ::spdlog::stdout_color_mt;
using ::spdlog::stdout_color_st;
using ::spdlog::stderr_color_mt;
using ::spdlog::stderr_color_st;
using ::spdlog::stdout_logger_mt;
using ::spdlog::stdout_logger_st;
using ::spdlog::stderr_logger_mt;
using ::spdlog::stderr_logger_st;

// --- sinks/basic_file_sink.h ----------------------------------------------

using ::spdlog::basic_logger_mt;
using ::spdlog::basic_logger_st;

// --- sinks/rotating_file_sink.h -------------------------------------------

using ::spdlog::rotating_logger_mt;
using ::spdlog::rotating_logger_st;

// --- sinks/daily_file_sink.h / sinks/hourly_file_sink.h -------------------

using ::spdlog::daily_logger_mt;
using ::spdlog::daily_logger_st;
using ::spdlog::daily_logger_format_mt;
using ::spdlog::daily_logger_format_st;
using ::spdlog::hourly_logger_mt;
using ::spdlog::hourly_logger_st;

// --- sinks/null_sink.h / sinks/callback_sink.h ----------------------------

using ::spdlog::null_logger_mt;
using ::spdlog::null_logger_st;
using ::spdlog::custom_log_callback;
using ::spdlog::callback_logger_mt;
using ::spdlog::callback_logger_st;

// --- async.h --------------------------------------------------------------

using ::spdlog::async_overflow_policy;
using ::spdlog::async_factory;
using ::spdlog::async_factory_nonblock;
using ::spdlog::async_logger;
using ::spdlog::create_async;
using ::spdlog::create_async_nb;
using ::spdlog::init_thread_pool;

// --- mdc.h / stopwatch.h --------------------------------------------------

using ::spdlog::mdc;
using ::spdlog::stopwatch;

// --- sinks/* --------------------------------------------------------------

namespace sinks {

using ::spdlog::sinks::sink;
using ::spdlog::sinks::base_sink;

using ::spdlog::sinks::stdout_sink;
using ::spdlog::sinks::stdout_sink_base;
using ::spdlog::sinks::stdout_sink_mt;
using ::spdlog::sinks::stdout_sink_st;
using ::spdlog::sinks::stderr_sink;
using ::spdlog::sinks::stderr_sink_mt;
using ::spdlog::sinks::stderr_sink_st;
using ::spdlog::sinks::stdout_color_sink_mt;
using ::spdlog::sinks::stdout_color_sink_st;
using ::spdlog::sinks::stderr_color_sink_mt;
using ::spdlog::sinks::stderr_color_sink_st;

// The colour sink templates the *_color_sink_mt/st aliases name: ansicolor on POSIX, wincolor on Windows. The
// Windows-only wincolor names are left to the platform header; the module exports the cross-platform aliases above.
#ifndef _WIN32
using ::spdlog::sinks::ansicolor_sink;
using ::spdlog::sinks::ansicolor_stdout_sink;
using ::spdlog::sinks::ansicolor_stderr_sink;
using ::spdlog::sinks::ansicolor_stdout_sink_mt;
using ::spdlog::sinks::ansicolor_stdout_sink_st;
using ::spdlog::sinks::ansicolor_stderr_sink_mt;
using ::spdlog::sinks::ansicolor_stderr_sink_st;
#endif

using ::spdlog::sinks::basic_file_sink;
using ::spdlog::sinks::basic_file_sink_mt;
using ::spdlog::sinks::basic_file_sink_st;
using ::spdlog::sinks::rotating_file_sink;
using ::spdlog::sinks::rotating_file_sink_mt;
using ::spdlog::sinks::rotating_file_sink_st;
using ::spdlog::sinks::daily_file_sink;
using ::spdlog::sinks::daily_file_sink_mt;
using ::spdlog::sinks::daily_file_sink_st;
using ::spdlog::sinks::daily_file_format_sink_mt;
using ::spdlog::sinks::daily_file_format_sink_st;
using ::spdlog::sinks::daily_filename_calculator;
using ::spdlog::sinks::daily_filename_format_calculator;
using ::spdlog::sinks::hourly_file_sink;
using ::spdlog::sinks::hourly_file_sink_mt;
using ::spdlog::sinks::hourly_file_sink_st;
using ::spdlog::sinks::hourly_filename_calculator;

using ::spdlog::sinks::ostream_sink;
using ::spdlog::sinks::ostream_sink_mt;
using ::spdlog::sinks::ostream_sink_st;
using ::spdlog::sinks::null_sink;
using ::spdlog::sinks::null_sink_mt;
using ::spdlog::sinks::null_sink_st;
using ::spdlog::sinks::callback_sink;
using ::spdlog::sinks::callback_sink_mt;
using ::spdlog::sinks::callback_sink_st;
using ::spdlog::sinks::dist_sink;
using ::spdlog::sinks::dist_sink_mt;
using ::spdlog::sinks::dist_sink_st;
using ::spdlog::sinks::dup_filter_sink;
using ::spdlog::sinks::dup_filter_sink_mt;
using ::spdlog::sinks::dup_filter_sink_st;
using ::spdlog::sinks::ringbuffer_sink;
using ::spdlog::sinks::ringbuffer_sink_mt;
using ::spdlog::sinks::ringbuffer_sink_st;

}  // namespace sinks

}  // namespace spdlog
