import std;
import mcpplibs.mwrap.re2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using re2::RE2;
using re2::StringPiece;

UTest full_and_partial_match{"FullMatch, PartialMatch, Consume and typed extraction", tag{"api"}, [] {
    std::string s;
    StringPiece sp;
    int i = 0;
    long long ll = 0;
    unsigned long long ull = 0;
    double d = 0.0;
    float f = 0.0f;
    expect(RE2::FullMatch("abc:-42:999999999999:18446744073709551615:3.25:1.5:tail",
                          R"((\w+):(-?\d+):(\d+):(\d+):([\d.]+):([\d.]+):(\w+))",
                          &s, &i, &ll, &ull, &d, &f, &sp));
    expect(eq(s, std::string{"abc"}));
    expect(eq(i, -42));
    expect(eq(ll, 999999999999LL));
    expect(eq(ull, 18446744073709551615ULL));
    expect(eq(d, 3.25));
    expect(eq(f, 1.5f));
    expect(eq(std::string_view{sp.data(), sp.size()}, std::string_view{"tail"}));

    // Hex / Octal / CRadix
    int hv = 0, ov = 0, cv = 0;
    expect(RE2::FullMatch("ff:77:0x10", R"(([0-9a-f]+):([0-7]+):(\w+))",
                          RE2::Hex(&hv), RE2::Octal(&ov), RE2::CRadix(&cv)));
    expect(eq(hv, 255));
    expect(eq(ov, 63));
    expect(eq(cv, 16));

    // Consume & FindAndConsume
    StringPiece input = "k1=10 k2=20";
    std::string k;
    int v = 0;
    expect(RE2::FindAndConsume(&input, R"((\w+)=(\d+))", &k, &v));
    expect(eq(k, std::string{"k1"}));
    expect(eq(v, 10));
    expect(RE2::FindAndConsume(&input, R"((\w+)=(\d+))", &k, &v));
    expect(eq(k, std::string{"k2"}));
    expect(eq(v, 20));
    expect(!RE2::Consume(&input, R"(\w+)"));
}};

UTest replace_extract_quote_and_errors{"Replace, GlobalReplace, Extract, QuoteMeta, LazyRE2 and invalid regex", tag{"api"}, [] {
    std::string str = "a1 b2 c3";
    expect(RE2::Replace(&str, R"(\d)", "X"));
    expect(eq(str, std::string{"aX b2 c3"}));
    expect(eq(RE2::GlobalReplace(&str, R"(\d)", "Y"), 2));
    expect(eq(str, std::string{"aX bY cY"}));

    std::string out;
    expect(RE2::Extract("user=alice", R"(user=(\w+))", R"(hi-\1)", &out));
    expect(eq(out, std::string{"hi-alice"}));
    expect(eq(RE2::QuoteMeta("a+b*c?"), std::string{R"(a\+b\*c\?)"}));

    // Invalid pattern error path
    RE2 bad("[unterminated", RE2::Quiet);
    expect(!bad.ok());
    expect(eq(bad.error_code(), RE2::ErrorMissingBracket));
    expect(ne(bad.error().size(), std::size_t{0}));

    // LazyRE2
    static re2::LazyRE2 lazy_digits = {R"((\d+))"};
    int val = 0;
    expect(RE2::PartialMatch("id=777", *lazy_digits, &val));
    expect(eq(val, 777));

    // StringPiece operators & stream
    StringPiece a = "alpha";
    StringPiece b = "beta";
    expect(a == a);
    expect(a != b);
    expect(a < b);
    expect(a <= b);
    expect(b > a);
    expect(b >= a);
    std::ostringstream oss;
    oss << a;
    expect(eq(oss.str(), std::string{"alpha"}));
}};

UTest set_filtered_and_hooks{"re2::Set, re2::FilteredRE2 and re2::hooks", tag{"api"}, [] {
    RE2::Options opts;
    opts.set_case_sensitive(false);
    RE2::Set set(opts, RE2::UNANCHORED);
    std::string err;
    expect(eq(set.Add("foo", &err), 0));
    expect(eq(set.Add("bar\\d+", &err), 1));
    expect(fatal(set.Compile()));
    std::vector<int> matched;
    expect(set.Match("zz BAR42 yy", &matched));
    expect(fatal(eq(matched.size(), std::size_t{1})));
    expect(eq(matched[0], 1));

    re2::FilteredRE2 fre2;
    int id = -1;
    expect(eq(fre2.Add("hello\\s+world", opts, &id), RE2::NoError));
    std::vector<std::string> atoms;
    fre2.Compile(&atoms);
    std::vector<int> fmatches;
    const std::string lower = "say hello   world!";
    for (std::size_t idx = 0; idx < atoms.size(); ++idx) {
        if (lower.find(atoms[idx]) != std::string::npos) {
            fmatches.push_back(static_cast<int>(idx));
        }
    }
    expect(eq(fre2.FirstMatch("say Hello   World!", fmatches), id));

    auto* prev = re2::hooks::GetDFASearchFailureHook();
    re2::hooks::SetDFASearchFailureHook(nullptr);
    expect(eq(re2::hooks::GetDFASearchFailureHook(), static_cast<re2::hooks::DFASearchFailureCallback*>(nullptr)));
    re2::hooks::SetDFASearchFailureHook(prev);
}};
