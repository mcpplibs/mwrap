import std;
import mcpplibs.mwrap.oniguruma;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::oniguruma::macros;

static const OnigUChar* u8(std::string_view sv) {
    return reinterpret_cast<const OnigUChar*>(sv.data());
}

UTest version_and_named_captures{"UTF-8 regex compile, named captures, match and error path", tag{"api"}, [] {
    OnigEncoding encs[] = {ONIG_ENCODING_UTF8, ONIG_ENCODING_ASCII, ONIG_ENCODING_UTF16_LE};
    expect(fatal(eq(onig_initialize(encs, 3), ONIG_NORMAL)));
    expect(eq(std::string_view{onig_version()}, std::string_view{"6.9.10"}));
    expect(ne(std::string_view{onig_copyright()}.size(), std::size_t{0}));

    constexpr std::string_view pat = R"((?<year>\d{4})-(?<month>\d{2})-(?<day>\d{2}))";
    constexpr std::string_view text = "date: 2026-12-22 ok";
    OnigRegex reg = nullptr;
    OnigErrorInfo einfo{};
    const int cr = onig_new(&reg, u8(pat), u8(pat) + pat.size(), ONIG_OPTION_DEFAULT,
                            ONIG_ENCODING_UTF8, ONIG_SYNTAX_DEFAULT, &einfo);
    expect(fatal(eq(cr, ONIG_NORMAL)));

    OnigRegion* region = onig_region_new();
    const int r = onig_search(reg, u8(text), u8(text) + text.size(), u8(text), u8(text) + text.size(),
                              region, ONIG_OPTION_NONE);
    expect(fatal(eq(r, 6)));
    expect(eq(region->num_regs, 4));
    auto group_sv = [&](const char* name) {
        int* nums = nullptr;
        const int n = onig_name_to_group_numbers(reg, u8(name), u8(name) + std::strlen(name), &nums);
        expect(fatal(eq(n, 1)));
        const int idx = nums[0];
        return text.substr(static_cast<std::size_t>(region->beg[idx]),
                           static_cast<std::size_t>(region->end[idx] - region->beg[idx]));
    };
    expect(eq(group_sv("year"), std::string_view{"2026"}));
    expect(eq(group_sv("month"), std::string_view{"12"}));
    expect(eq(group_sv("day"), std::string_view{"22"}));

    // Invalid pattern error formatting
    constexpr std::string_view bad = "[unterminated";
    OnigRegex bad_reg = nullptr;
    const int bcr = onig_new(&bad_reg, u8(bad), u8(bad) + bad.size(), ONIG_OPTION_DEFAULT,
                             ONIG_ENCODING_UTF8, ONIG_SYNTAX_PERL, &einfo);
    expect(ONIG_IS_PATTERN_ERROR(bcr));
    OnigUChar ebuf[ONIG_MAX_ERROR_MESSAGE_LEN]{};
    const int elen = onig_error_code_to_str(ebuf, bcr, &einfo);
    expect(gt(elen, 0));

    onig_region_free(region, 1);
    onig_free(reg);
    onig_end();
}};

UTest unicode_and_regset{"Unicode property matching, ignorecase and OnigRegSet search", tag{"api"}, [] {
    OnigEncoding encs[] = {ONIG_ENCODING_UTF8};
    expect(fatal(eq(onig_initialize(encs, 1), ONIG_NORMAL)));

    // Unicode Han script property + case-insensitive ASCII
    constexpr std::string_view pat = R"(\p{Han}+)";
    constexpr std::string_view text = "hi 世界!";
    OnigRegex reg = nullptr;
    OnigErrorInfo einfo{};
    expect(fatal(eq(onig_new(&reg, u8(pat), u8(pat) + pat.size(), ONIG_OPTION_NONE,
                             ONIG_ENCODING_UTF8, ONIG_SYNTAX_DEFAULT, &einfo), ONIG_NORMAL)));
    OnigRegion* region = onig_region_new();
    expect(eq(onig_search(reg, u8(text), u8(text) + text.size(), u8(text), u8(text) + text.size(),
                          region, ONIG_OPTION_NONE), 3));
    expect(eq(text.substr(static_cast<std::size_t>(region->beg[0]),
                          static_cast<std::size_t>(region->end[0] - region->beg[0])),
              std::string_view{"世界"}));

    // RegSet search across multiple patterns
    constexpr std::string_view p1 = "alpha";
    constexpr std::string_view p2 = "beta";
    OnigRegex r1 = nullptr;
    OnigRegex r2 = nullptr;
    expect(fatal(eq(onig_new(&r1, u8(p1), u8(p1) + p1.size(), ONIG_OPTION_IGNORECASE,
                             ONIG_ENCODING_UTF8, ONIG_SYNTAX_RUBY, &einfo), ONIG_NORMAL)));
    expect(fatal(eq(onig_new(&r2, u8(p2), u8(p2) + p2.size(), ONIG_OPTION_IGNORECASE,
                             ONIG_ENCODING_UTF8, ONIG_SYNTAX_RUBY, &einfo), ONIG_NORMAL)));
    OnigRegex regs[] = {r1, r2};
    OnigRegSet* set = nullptr;
    expect(fatal(eq(onig_regset_new(&set, 2, regs), ONIG_NORMAL)));
    constexpr std::string_view hay = "zzz BETA yyy";
    int match_pos = -1;
    const int idx = onig_regset_search(set, u8(hay), u8(hay) + hay.size(), u8(hay), u8(hay) + hay.size(),
                                       ONIG_REGSET_POSITION_LEAD, ONIG_OPTION_NONE, &match_pos);
    expect(eq(idx, 1));
    expect(eq(match_pos, 4));

    onig_regset_free(set);
    onig_region_free(region, 1);
    onig_free(reg);
    onig_end();
}};
