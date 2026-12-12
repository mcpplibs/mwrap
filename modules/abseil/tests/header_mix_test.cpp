// The macros, which a module cannot export, with the module: <mwrap/abseil/macros.hpp> (every public header)
// is included first, then the module imported — the order GCC requires (its includes before its imports).
// Flags declared with ABSL_FLAG, read and set; LOG to a sink; CHECK; the attribute and branch macros; and the
// entities seen through the header and through the module are the same.
#include <mwrap/abseil/macros.hpp>

import std;
import mcpplibs.mwrap.abseil;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

ABSL_FLAG(int, rounds, 3, "how many rounds");
ABSL_FLAG(std::string, greeting, "hello", "what to say");

namespace {

struct Capture final : absl::LogSink {
    std::vector<std::string> lines;
    void Send(const absl::LogEntry& entry) override { lines.emplace_back(entry.text_message()); }
};

UTest header_mix_flags_declared_read_set_and_found{"flags declared read set and found", tag{"header mix"}, [] {
    expect(eq(absl::GetFlag(FLAGS_rounds), 3));
    absl::SetFlag(&FLAGS_rounds, 5);
    expect(eq(absl::GetFlag(FLAGS_rounds), 5));
    absl::CommandLineFlag* flag = absl::FindCommandLineFlag("greeting");
    expect(fatal(ne(flag, nullptr)));
    expect(eq(flag->CurrentValue(), "hello"));
    std::string error;
    expect(flag->ParseFrom("hi", &error)) << error;
    expect(eq(absl::GetFlag(FLAGS_greeting), "hi"));
    expect(!(absl::FindCommandLineFlag("rounds")->ParseFrom("not a number", &error)));
}};

UTest header_mix_log_to_a_sink_and_check{"log to a sink and check", tag{"header mix"}, [] {
    Capture sink;
    absl::AddLogSink(&sink);
    LOG(INFO) << "value " << 42;
    LOG_IF(WARNING, false) << "not logged";
    ABSL_LOG(ERROR) << absl::StrCat("status: ", absl::NotFoundError("x").ToString());
    absl::RemoveLogSink(&sink);
    expect(fatal(eq(sink.lines.size(), 2u)));
    expect(eq(sink.lines[0], "value 42"));
    expect(eq(sink.lines[1], "status: NOT_FOUND: x"));
    CHECK_EQ(2 + 2, 4) << "arithmetic";
    ABSL_CHECK(!sink.lines.empty());
    int value = 7;
    expect(eq(*ABSL_DIE_IF_NULL(&value), 7));
}};

ABSL_ATTRIBUTE_UNUSED ABSL_CONST_INIT int g_counter = 0;

UTest header_mix_branch_and_attribute_macros_and_one_set_of_entities{"branch and attribute macros and one set of entities", tag{"header mix"}, [] {
    int taken = 0;
    if (ABSL_PREDICT_TRUE(g_counter == 0)) ++taken;
    if (ABSL_PREDICT_FALSE(g_counter != 0)) ++taken;
    expect(eq(taken, 1));
    static_assert(ABSL_LTS_RELEASE_VERSION == 20250512);
    // Made through the header's spelling, used through the module's, and the other way.
    const ::absl::lts_20250512::Status made = ::absl::lts_20250512::InvalidArgumentError("e");
    const absl::Status& seen = made;
    expect(absl::IsInvalidArgument(seen));
    static_assert(std::is_same_v<absl::flat_hash_map<int, int>, ::absl::lts_20250512::flat_hash_map<int, int>>);
}};

}  // namespace
