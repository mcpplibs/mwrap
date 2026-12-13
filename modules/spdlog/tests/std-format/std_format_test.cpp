// The `spdlog-std-format` feature: the module's public types switch to the std::format ones, and formatting still
// works at run time.
import std;
import mcpplibs.mwrap.spdlog;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest std_format_types{"the public types are the std::format ones", tag{"api"}, [] {
    static_assert(std::is_same_v<spdlog::string_view_t, std::string_view>);
    static_assert(std::is_same_v<spdlog::memory_buf_t, std::string>);
    // spdlog aliases format_string_t to std::format_string only when the standard library advertises
    // __cpp_lib_format >= 202207L; otherwise it falls back to std::string_view (libc++ currently takes this branch).
    static_assert(std::is_same_v<spdlog::format_string_t<int>, std::format_string<int>> ||
                  std::is_same_v<spdlog::format_string_t<int>, std::string_view>);
    expect(true);
}};

UTest std_format_runtime{"a logger formats through std::format", tag{"api"}, [] {
    std::ostringstream out;
    auto sink = std::make_shared<spdlog::sinks::ostream_sink_mt>(out);
    auto logger = std::make_shared<spdlog::logger>("spdlog-std-format-test", sink);
    logger->set_formatter(std::make_unique<spdlog::pattern_formatter>(
        "%v", spdlog::pattern_time_type::local, "\n"));
    logger->info("std {} {}", 1, "format");
    logger->flush();

    expect(eq(out.str(), std::string{"std 1 format\n"}));
}};
