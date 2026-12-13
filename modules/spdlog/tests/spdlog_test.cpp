// spdlog through the module: levels, pattern formatting and filtering, a file sink with registration lookup,
// dist_sink broadcast, the bundled-fmt default backend, stopwatch, and an async logger drained by shutdown().
// Spelled as upstream's README documents them.
import std;
import mcpplibs.mwrap.spdlog;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

// Each case gets its own sink writing into memory, with a pattern that ends in "\n" on every platform so
// comparisons do not depend on SPDLOG_EOL.
std::shared_ptr<spdlog::logger> make_memory_logger(
    std::ostringstream& out, spdlog::level::level_enum level = spdlog::level::trace) {
    auto sink = std::make_shared<spdlog::sinks::ostream_sink_mt>(out);
    auto logger = std::make_shared<spdlog::logger>("spdlog-test", sink);
    logger->set_formatter(std::make_unique<spdlog::pattern_formatter>(
        "%v", spdlog::pattern_time_type::local, "\n"));
    logger->set_level(level);
    return logger;
}

std::string to_std_string(spdlog::string_view_t view) {
    return std::string(view.data(), view.size());
}

std::string read_file(const std::filesystem::path& path) {
    std::ifstream in(path);
    return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

}  // namespace

UTest level_names{"level names and aliases", tag{"api"}, [] {
    expect(eq(to_std_string(spdlog::level::to_string_view(spdlog::level::info)), std::string{"info"}));
    expect(eq(to_std_string(spdlog::level::to_string_view(spdlog::level::off)), std::string{"off"}));
    expect(eq(spdlog::level::from_str("trace"), spdlog::level::trace));
    expect(eq(spdlog::level::from_str("warning"), spdlog::level::warn));
    expect(eq(spdlog::level::from_str("err"), spdlog::level::err));
    expect(eq(std::string_view{spdlog::level::to_short_c_str(spdlog::level::critical)}, "C"));
    expect(eq(static_cast<int>(spdlog::level::critical), 5));
    expect(eq(static_cast<int>(spdlog::level::n_levels), 7));
}};

UTest spdlog_ex{"the library's exception type", tag{"api"}, [] {
    bool threw = false;
    try {
        throw spdlog::spdlog_ex("boom");
    } catch (const spdlog::spdlog_ex&) {
        threw = true;
    }
    expect(threw);
}};

UTest formats_arguments{"a logger filters and formats its arguments", tag{"api"}, [] {
    std::ostringstream out;
    auto logger = make_memory_logger(out, spdlog::level::warn);

    logger->info("hidden {}", 1);
    logger->warn("shown {} {}", 2, "x");
    logger->flush();

    expect(!logger->should_log(spdlog::level::info));
    expect(logger->should_log(spdlog::level::warn));
    expect(eq(out.str(), std::string{"shown 2 x\n"}));
}};

UTest file_factory{"a file logger writes and registers", tag{"api"}, [] {
    // target/ is gitignored, so a crashed case cannot dirty the work tree.
    const auto dir = std::filesystem::current_path() / "target";
    std::filesystem::create_directories(dir);
    const auto path = dir / "spdlog-test.log";
    std::filesystem::remove(path);

    const std::string name = "spdlog-file";
    {
        std::shared_ptr<spdlog::logger> logger;
        try {
            logger = spdlog::basic_logger_mt(name, path.string(), true);
        } catch (const std::exception& error) {
            fail(error.what());
            return;
        }
        logger->set_formatter(std::make_unique<spdlog::pattern_formatter>(
            "%v", spdlog::pattern_time_type::local, "\n"));
        logger->info("file {}", 7);
        logger->flush();

        expect(spdlog::get(name) != nullptr);
        spdlog::drop(name);
    }

    expect(eq(read_file(path), std::string{"file 7\n"}));
    std::filesystem::remove(path);
}};

UTest dist_sink{"dist_sink broadcasts to every child", tag{"api"}, [] {
    std::ostringstream first;
    std::ostringstream second;
    auto dist = std::make_shared<spdlog::sinks::dist_sink_mt>();
    dist->add_sink(std::make_shared<spdlog::sinks::ostream_sink_mt>(first));
    dist->add_sink(std::make_shared<spdlog::sinks::ostream_sink_mt>(second));

    auto logger = std::make_shared<spdlog::logger>("spdlog-dist", dist);
    logger->set_formatter(std::make_unique<spdlog::pattern_formatter>(
        "%v", spdlog::pattern_time_type::local, "\n"));
    logger->info("broadcast");
    logger->flush();

    expect(eq(first.str(), std::string{"broadcast\n"}));
    expect(eq(second.str(), std::string{"broadcast\n"}));
}};

UTest default_backend{"the default backend is the bundled fmt", tag{"api"}, [] {
    // This project enables only `spdlog`; the std-format types are checked in tests/std-format, which enables
    // `spdlog-std-format`.
    static_assert(!std::is_same_v<spdlog::string_view_t, std::string_view>);
    expect(true);
}};

UTest stopwatch_measure{"a stopwatch measures and resets", tag{"api"}, [] {
    spdlog::stopwatch sw;
    expect(sw.elapsed().count() >= 0.0);
    sw.reset();
    expect(sw.elapsed().count() >= 0.0);
    expect(sw.elapsed_ms().count() >= 0.0);
}};

UTest async_logger{"an async logger is drained by shutdown", tag{"api"}, [] {
    spdlog::init_thread_pool(8192, 1);

    std::ostringstream out;
    {
        auto logger = spdlog::create_async<spdlog::sinks::ostream_sink_mt>("spdlog-async", out);
        logger->set_formatter(std::make_unique<spdlog::pattern_formatter>(
            "%v", spdlog::pattern_time_type::local, "\n"));
        logger->info("async {}", 1);
    }

    // shutdown() drains the queue and joins the worker, so the sink is complete.
    spdlog::shutdown();

    expect(eq(out.str(), std::string{"async 1\n"}));
}};
