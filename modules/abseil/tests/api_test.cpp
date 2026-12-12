// Abseil through import mcpplibs.mwrap.abseil alone: the library's strings, containers, hashing, status,
// time, numbers, random, synchronization and functional names, used as upstream documents them. No
// Abseil header is included here.

import std;
import mcpplibs.mwrap.abseil;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

UTest strings_cat_format_split_join{"cat format split join", tag{"strings"}, [] {
    expect(eq(absl::StrCat("a", 1, "-", 2.5, absl::Hex(255, absl::kZeroPad4)), "a1-2.500ff"));
    expect(eq(absl::StrFormat("%s=%05d|%.3f|%x", "n", 42, 3.14159, 255u), "n=00042|3.142|ff"));
    std::vector<std::string> parts = absl::StrSplit("a,b,,c", ',', absl::SkipEmpty());
    expect(eq(parts, (std::vector<std::string>{"a", "b", "c"})));
    std::vector<absl::string_view> pieces = absl::StrSplit("k1=v1;k2=v2", absl::ByAnyChar(";="));
    expect(fatal(eq(pieces.size(), 4u)));
    expect(eq(pieces[3], "v2"));
    expect(eq(absl::StrJoin(parts, "+"), "a+b+c"));
    expect(eq(absl::StrJoin(std::map<int, int>{{1, 2}, {3, 4}}, ",", absl::PairFormatter("=")), "1=2,3=4"));
    expect(eq(absl::StrReplaceAll("one two one", {{"one", "1"}, {"two", "2"}}), "1 2 1"));
    expect(eq(absl::Substitute("$0 + $0 = $1", 2, 4), "2 + 2 = 4"));
    expect(absl::StartsWith("prefix-body", "prefix") && absl::EndsWithIgnoreCase("body.TXT", ".txt"));
    expect(eq(absl::StripAsciiWhitespace("  x y \t"), "x y"));
    expect(eq(absl::AsciiStrToUpper("abc"), "ABC"));
    int number = 0;
    expect(absl::SimpleAtoi("-1234", &number));
    expect(eq(number, -1234));
    expect(!(absl::SimpleAtoi("12x", &number)));
    expect(eq(absl::Base64Escape("Abseil"), "QWJzZWls"));
    std::string unescaped;
    expect(absl::Base64Unescape("QWJzZWls", &unescaped));
    expect(eq(unescaped, "Abseil"));
    expect(eq(absl::CEscape("a\nb\"c"), "a\\nb\\\"c"));
}};

UTest strings_cord{"cord", tag{"strings"}, [] {
    absl::Cord cord("hello");
    cord.Append(", ");
    cord.Append(std::string(1000, 'x'));
    expect(eq(cord.size(), 1007u));
    expect(cord.StartsWith("hello, x"));
    expect(eq(std::string(cord).substr(0, 7), "hello, "));
    expect(eq(absl::Cord("abc"), absl::Cord("abc")));
}};

UTest containers_hash_maps_btree_inlined_fixed{"hash maps btree inlined fixed", tag{"containers"}, [] {
    absl::flat_hash_map<std::string, int> counts;
    for (absl::string_view word : absl::StrSplit("a b a c b a", ' ')) ++counts[word];
    expect(eq(counts.size(), 3u));
    expect(eq(counts["a"], 3));
    expect(counts.contains("c"));
    absl::flat_hash_set<int> set = {1, 2, 3};
    set.erase(2);
    expect(!(set.contains(2)));
    absl::node_hash_map<int, std::string> nodes = {{1, "one"}};
    const std::string* stable = &nodes[1];
    for (int i = 2; i < 100; ++i) nodes[i] = "n";
    expect(eq(stable, &nodes[1]));
    absl::btree_map<int, char> ordered = {{3, 'c'}, {1, 'a'}, {2, 'b'}};
    std::string walk;
    for (const auto& [key, value] : ordered) walk += value;
    expect(eq(walk, "abc"));
    absl::btree_set<std::string> names = {"b", "a"};
    expect(eq(*names.begin(), "a"));
    absl::InlinedVector<int, 4> small = {1, 2, 3};
    small.push_back(4);
    small.push_back(5);
    expect(eq(small.size(), 5u));
    absl::FixedArray<int> fixed(3, 7);
    expect(eq(std::accumulate(fixed.begin(), fixed.end(), 0), 21));
    // An adapted constant of internal linkage in the header, the same value.
    expect(eq(mcpplibs::mwrap::abseil::kFixedArrayUseDefault, static_cast<std::size_t>(-1)));
}};

struct Point {
    int x, y;
    template <typename H>
    friend H AbslHashValue(H h, const Point& p) { return H::combine(std::move(h), p.x, p.y); }
    bool operator==(const Point&) const = default;
};

UTest hash_consistent_and_combinable{"consistent and combinable", tag{"hash"}, [] {
    expect(eq(absl::HashOf(Point{1, 2}), absl::HashOf(Point{1, 2})));
    expect(eq(absl::Hash<std::string>{}("abc"), absl::Hash<absl::string_view>{}("abc")));
    absl::flat_hash_set<Point> points = {{1, 2}, {3, 4}};
    expect(points.contains(Point{3, 4}));
}};

UTest status_codes_messages_and_status_or{"codes messages and status or", tag{"status"}, [] {
    absl::Status ok = absl::OkStatus();
    expect(ok.ok());
    absl::Status missing = absl::NotFoundError("no such key");
    expect(eq(missing.code(), absl::StatusCode::kNotFound));
    expect(absl::IsNotFound(missing));
    expect(eq(missing.message(), "no such key"));
    expect(eq(missing.ToString(), "NOT_FOUND: no such key"));
    std::ostringstream out;
    out << missing;  // a namespace-scope operator, exported with the type
    expect(eq(out.str(), "NOT_FOUND: no such key"));
    auto parse = [](absl::string_view text) -> absl::StatusOr<int> {
        int value;
        if (!absl::SimpleAtoi(text, &value)) return absl::InvalidArgumentError(absl::StrCat("not a number: ", text));
        return value;
    };
    expect(eq(*parse("41") + 1, 42));
    absl::StatusOr<int> bad = parse("x");
    expect(fatal(!(bad.ok())));
    expect(eq(bad.status().code(), absl::StatusCode::kInvalidArgument));
    expect(eq(bad.value_or(-1), -1));
}};

UTest time_durations_civil_time_and_formatting{"durations civil time and formatting", tag{"time"}, [] {
    const absl::Duration d = absl::Hours(1) + absl::Minutes(30);  // the arithmetic operators
    expect(eq(absl::ToInt64Minutes(d), 90));
    expect(eq(absl::FormatDuration(d), "1h30m"));
    expect(d > absl::ZeroDuration() && d * 2 == absl::Hours(3));
    const absl::TimeZone utc = absl::UTCTimeZone();
    const absl::Time t = absl::FromCivil(absl::CivilSecond(2025, 5, 12, 8, 30, 0), utc);
    expect(eq(absl::FormatTime(absl::RFC3339_full, t, utc), "2025-05-12T08:30:00+00:00"));
    expect(eq(absl::ToUnixSeconds(t), 1747038600));
    absl::Time parsed;
    std::string error;
    expect(fatal(absl::ParseTime(absl::RFC3339_full, "2025-05-12T10:30:00+02:00", &parsed, &error))) << error;
    expect(eq(parsed, t));
    const absl::CivilDay day(2024, 2, 28);
    expect(eq(day + 1, absl::CivilDay(2024, 2, 29)));
    expect(eq(absl::GetWeekday(absl::CivilDay(2025, 5, 12)), absl::Weekday::monday));
    const absl::TimeZone plus_eight = absl::FixedTimeZone(8 * 60 * 60);
    expect(eq(absl::FormatTime("%H:%M", t, plus_eight), "16:30"));
    expect(gt(absl::Now(), t));
}};

UTest numeric_int128_and_bits{"int128 and bits", tag{"numeric"}, [] {
    const absl::uint128 big = absl::MakeUint128(1, 0);
    expect(eq(absl::Uint128High64(big * 3), 3u));
    expect(eq(absl::int128(-5) * 4, absl::int128(-20)));
    std::ostringstream out;
    out << absl::Uint128Max();
    expect(eq(out.str(), "340282366920938463463374607431768211455"));
    expect(eq(absl::popcount(0xF0u), 4));
    expect(eq(absl::countr_zero(8u), 3));
    expect(eq(absl::bit_ceil(5u), 8u));
}};

UTest crc_crc32c_check_value{"crc32c check value", tag{"crc"}, [] {
    // The CRC-32C check value of "123456789" (RFC 3720, appendix B.4).
    expect(eq(static_cast<std::uint32_t>(absl::ComputeCrc32c("123456789")), 0xE3069283u));
    const absl::crc32c_t left = absl::ComputeCrc32c("1234"), right = absl::ComputeCrc32c("56789");
    expect(eq(absl::ConcatCrc32c(left, right, 5), absl::ComputeCrc32c("123456789")));
}};

UTest functional_cleanup_function_ref_any_invocable_bind_front_overload{"cleanup function ref any invocable bind front overload", tag{"functional"}, [] {
    int cleaned = 0;
    {
        absl::Cleanup bump = [&] { ++cleaned; };
    }
    expect(eq(cleaned, 1));
    auto apply = [](absl::FunctionRef<int(int)> f) { return f(20); };
    expect(eq(apply([](int x) { return x + 1; }), 21));
    absl::AnyInvocable<std::unique_ptr<int>()> make = [p = std::make_unique<int>(7)]() mutable { return std::move(p); };
    expect(eq(*make(), 7));
    auto add = absl::bind_front([](int a, int b) { return a + b; }, 40);
    expect(eq(add(2), 42));
    auto kind = absl::Overload([](int) { return 'i'; }, [](absl::string_view) { return 's'; });
    expect(eq(kind(1), 'i'));
    expect(eq(kind(absl::string_view("x")), 's'));
    std::vector<int> values = {3, 1, 2};
    absl::c_sort(values);
    expect(absl::c_is_sorted(values) && absl::c_linear_search(values, 2));
    absl::Span<const int> span(values);
    expect(eq(span.subspan(1).front(), 2));
}};

UTest random_distributions_stay_in_bounds{"distributions stay in bounds", tag{"random"}, [] {
    absl::BitGen gen;
    for (int i = 0; i < 1000; ++i) {
        const int u = absl::Uniform(absl::IntervalClosedClosed, gen, 1, 6);
        expect(fatal(u >= 1 && u <= 6));
        const double r = absl::Uniform(gen, 0.0, 1.0);
        expect(fatal(r >= 0.0 && r < 1.0));
    }
    absl::InsecureBitGen fast;
    expect(le(absl::Bernoulli(fast, 0.0), false));
    std::vector<int> deck = {1, 2, 3, 4, 5};
    std::shuffle(deck.begin(), deck.end(), gen);
    expect(eq(std::accumulate(deck.begin(), deck.end(), 0), 15));
}};

UTest synchronization_mutex_notification_blocking_counter{"mutex notification blocking counter", tag{"synchronization"}, [] {
    absl::Mutex mu;
    int total = 0;
    {
        absl::MutexLock lock(&mu);
        total = 1;
    }
    absl::Notification done;
    expect(!(done.HasBeenNotified()));
    done.Notify();
    expect(done.WaitForNotificationWithTimeout(absl::Seconds(1)));
#ifndef __EMSCRIPTEN__  // the Web row is built without threads
    absl::BlockingCounter counter(4);
    std::vector<std::thread> workers;
    for (int i = 0; i < 4; ++i)
        workers.emplace_back([&] {
            for (int j = 0; j < 1000; ++j) {
                absl::MutexLock lock(&mu);
                ++total;
            }
            counter.DecrementCount();
        });
    counter.Wait();
    for (auto& worker : workers) worker.join();
    expect(eq(total, 4001));
#endif
}};

UTest base_log_severity_and_casts{"log severity and casts", tag{"base"}, [] {
    expect(eq(absl::LogSeverityName(absl::LogSeverity::kWarning), std::string_view("WARNING")));
    expect(eq(absl::NormalizeLogSeverity(absl::LogSeverity::kFatal), absl::LogSeverity::kFatal));
    expect(eq(absl::bit_cast<std::uint32_t>(1.0f), 0x3F800000u));
    expect(eq(absl::implicit_cast<long>(3), 3L));
    static absl::once_flag once;
    int calls = 0;
    for (int i = 0; i < 3; ++i) absl::call_once(once, [&] { ++calls; });
    expect(eq(calls, 1));
}};

}  // namespace
