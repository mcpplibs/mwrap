// The FriBidi API through the module, spelled as <fribidi.h> documents it:
// character properties (bidi types, joining types, mirrors, brackets) and
// their names, paragraph direction and embedding levels (with and without
// bracket pairs, UAX #9 N0), line reordering, log2vis with its maps,
// mirroring and Arabic joining and shaping (presentation forms and the
// lam-alef ligature), the character sets, the deprecated API and the
// versions. Only the module is imported; no FriBidi header is included.

import std;
import mcpplibs.mwrap.fribidi;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

using namespace mcpplibs::mwrap::fribidi::macros;  // FRIBIDI_TYPE_LTR, FRIBIDI_PAR_ON, FRIBIDI_IS_RTL …

namespace {

std::vector<FriBidiChar> text(std::u32string_view s) { return {s.begin(), s.end()}; }

std::u32string chars(const FriBidiChar* p, std::size_t n) {
    std::u32string out;
    for (std::size_t i = 0; i < n; ++i) out.push_back(static_cast<char32_t>(p[i]));
    return out;
}

FriBidiStrIndex length(const std::vector<FriBidiChar>& s) { return static_cast<FriBidiStrIndex>(s.size()); }

// Levels of a paragraph, as a renderer computes them: types, bracket types, levels.
struct Paragraph {
    std::vector<FriBidiChar> str;
    std::vector<FriBidiCharType> types;
    std::vector<FriBidiBracketType> brackets;
    std::vector<FriBidiLevel> levels;
    FriBidiParType base;
    FriBidiLevel max_level_plus_one;

    Paragraph(std::u32string_view s, FriBidiParType direction, bool with_brackets = true)
        : str(text(s)), types(str.size()), brackets(str.size()), levels(str.size()), base(direction) {
        fribidi_get_bidi_types(str.data(), length(str), types.data());
        fribidi_get_bracket_types(str.data(), length(str), types.data(), brackets.data());
        max_level_plus_one = fribidi_get_par_embedding_levels_ex(types.data(), with_brackets ? brackets.data() : nullptr,
                                                                 length(str), &base, levels.data());
    }
    std::vector<int> level_list() const { return {levels.begin(), levels.end()}; }
};

}  // namespace

UTest versions_library_and_unicode{"library and unicode", tag{"versions"}, [] {
    expect(ne(std::string_view(fribidi_version_info).find("1.0.16"), std::string_view::npos));
    expect(eq(std::string_view(fribidi_unicode_version), "16.0.0"));
    expect(eq(std::string_view(FRIBIDI_VERSION), "1.0.16"));
    expect(eq(std::string_view(FRIBIDI_UNICODE_VERSION), fribidi_unicode_version));
    expect(eq(FRIBIDI_MAJOR_VERSION * 10000 + FRIBIDI_MINOR_VERSION * 100 + FRIBIDI_MICRO_VERSION, 10016));
    expect(eq(FRIBIDI_UNICODE_MAJOR_VERSION, 16));
    expect(eq(FRIBIDI_INTERFACE_VERSION, 4));
}};

UTest bidi_types_of_every_class{"of every class", tag{"bidi types"}, [] {
    const std::pair<char32_t, FriBidiCharType> table[] = {
        {U'a', FRIBIDI_TYPE_LTR},   {U'א', FRIBIDI_TYPE_RTL}, {U'ا', FRIBIDI_TYPE_AL}, {U'1', FRIBIDI_TYPE_EN},
        {U'١', FRIBIDI_TYPE_AN}, {U'+', FRIBIDI_TYPE_ES},     {U'$', FRIBIDI_TYPE_ET},      {U',', FRIBIDI_TYPE_CS},
        {U'\u0300', FRIBIDI_TYPE_NSM}, {U'\u200B', FRIBIDI_TYPE_BN}, {U'\n', FRIBIDI_TYPE_BS},     {U'\t', FRIBIDI_TYPE_SS},
        {U' ', FRIBIDI_TYPE_WS},    {U'!', FRIBIDI_TYPE_ON},       {U'\u202A', FRIBIDI_TYPE_LRE}, {U'\u202B', FRIBIDI_TYPE_RLE},
        {U'\u202D', FRIBIDI_TYPE_LRO}, {U'\u202E', FRIBIDI_TYPE_RLO}, {U'\u202C', FRIBIDI_TYPE_PDF}, {U'\u2066', FRIBIDI_TYPE_LRI},
        {U'\u2067', FRIBIDI_TYPE_RLI}, {U'\u2068', FRIBIDI_TYPE_FSI}, {U'\u2069', FRIBIDI_TYPE_PDI},
    };
    std::u32string all;
    for (auto [c, type] : table) {
        expect(eq(fribidi_get_bidi_type(c), type)) << std::format("{:x}", static_cast<std::uint32_t>(c));
        all.push_back(c);
    }
    auto str = text(all);
    std::vector<FriBidiCharType> types(str.size());
    fribidi_get_bidi_types(str.data(), length(str), types.data());
    for (std::size_t i = 0; i < str.size(); ++i) expect(eq(types[i], table[i].second));

    expect(eq(std::string_view{fribidi_get_bidi_type_name(FRIBIDI_TYPE_LTR)}, "LTR"));
    expect(eq(std::string_view{fribidi_get_bidi_type_name(FRIBIDI_TYPE_AL)}, "AL"));
    expect(eq(std::string_view{fribidi_get_bidi_type_name(FRIBIDI_TYPE_PDI)}, "PDI"));
    expect(eq(std::string_view{fribidi_get_bidi_type_name(FRIBIDI_PAR_WRTL)}, "WRTL"));
    expect(eq(std::string_view{fribidi_get_bidi_type_name(0x7fff)}, "?"));

    // The classification macros, as functions.
    expect(FRIBIDI_IS_RTL(FRIBIDI_TYPE_AL) && FRIBIDI_IS_ARABIC(FRIBIDI_TYPE_AN));
    expect(FRIBIDI_IS_STRONG(FRIBIDI_TYPE_LTR) && FRIBIDI_IS_WEAK(FRIBIDI_TYPE_EN) && FRIBIDI_IS_NEUTRAL(FRIBIDI_TYPE_WS));
    expect(FRIBIDI_IS_ISOLATE(FRIBIDI_TYPE_FSI) && FRIBIDI_IS_EXPLICIT(FRIBIDI_TYPE_RLO) && FRIBIDI_IS_OVERRIDE(FRIBIDI_TYPE_RLO));
    expect(FRIBIDI_IS_EXPLICIT_OR_BN(fribidi_get_bidi_type(0x200B)));
    expect(eq(FRIBIDI_DIR_TO_LEVEL(FRIBIDI_TYPE_RTL), 1));
    expect(eq(FRIBIDI_LEVEL_TO_DIR(3), FRIBIDI_TYPE_RTL));
    expect(eq(FRIBIDI_CHANGE_NUMBER_TO_RTL(FRIBIDI_TYPE_EN), FRIBIDI_TYPE_RTL));
    expect(eq(FRIBIDI_EXPLICIT_TO_OVERRIDE_DIR(FRIBIDI_TYPE_RLO), FRIBIDI_TYPE_RTL));
    expect(eq(FRIBIDI_WEAK_PARAGRAPH(FRIBIDI_PAR_RTL), FRIBIDI_PAR_WRTL));
}};

UTest paragraph_direction_of_the_first_strong_character{"direction of the first strong character", tag{"paragraph"}, [] {
    auto direction = [](std::u32string_view s) {
        auto str = text(s);
        std::vector<FriBidiCharType> types(str.size());
        fribidi_get_bidi_types(str.data(), length(str), types.data());
        return fribidi_get_par_direction(types.data(), length(str));
    };
    expect(eq(direction(U"123 abc א"), FRIBIDI_PAR_LTR));
    expect(eq(direction(U"123 א abc"), FRIBIDI_PAR_RTL));
    expect(eq(direction(U"ا"), FRIBIDI_PAR_RTL));
    expect(eq(direction(U"123 !"), FRIBIDI_PAR_ON));
    expect(eq(direction(U"\u2067א\u2069 a"), FRIBIDI_PAR_LTR));  // an isolate is skipped
}};

UTest paragraph_embedding_levels{"embedding levels", tag{"paragraph"}, [] {
    Paragraph ltr(U"abc אבג 123", FRIBIDI_PAR_ON);
    expect(eq(ltr.base, FRIBIDI_PAR_LTR));
    // The numbers follow R (W7 does not make them L), so the space between is R
    // (N1) and they take level 2 (I1).
    expect(eq(ltr.level_list(), (std::vector<int>{0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2})));
    expect(eq(ltr.max_level_plus_one, 3));

    Paragraph rtl(U"אב abc 12", FRIBIDI_PAR_ON);
    expect(eq(rtl.base, FRIBIDI_PAR_RTL));
    // The numbers follow L (W7: EN becomes L), so the space between is L too.
    expect(eq(rtl.level_list(), (std::vector<int>{1, 1, 1, 2, 2, 2, 2, 2, 2})));
    expect(eq(rtl.max_level_plus_one, 3));

    Paragraph weak(U"123", FRIBIDI_PAR_WRTL);  // no strong character: the weak direction stays
    expect(eq(weak.base, FRIBIDI_PAR_WRTL));
    expect(eq(FRIBIDI_DIR_TO_LEVEL(weak.base), 1));
    expect(eq(weak.level_list(), (std::vector<int>{2, 2, 2})));

    Paragraph forced(U"abc", FRIBIDI_PAR_RTL);
    expect(eq(forced.level_list(), (std::vector<int>{2, 2, 2})));
    expect(FRIBIDI_LEVEL_IS_RTL(forced.levels[0]) == 0);

    Paragraph embedded(U"a\u202Bb\u202Cc", FRIBIDI_PAR_LTR);  // RLE … PDF raises b to level 1 (and L in it to 2)
    expect(eq(embedded.levels[2], 2));
}};

UTest paragraph_bracket_pairs_resolve_together{"bracket pairs resolve together", tag{"paragraph"}, [] {
    // UAX #9 N0's example "AB(CD[&ef]!)gh" in an RTL paragraph, with Hebrew for
    // the capitals: the pair [ ] around L text takes the R of what precedes it.
    constexpr std::u32string_view s = U"אב(גד[&ef]!)gh";
    Paragraph pairs(s, FRIBIDI_PAR_RTL);
    expect(eq(pairs.level_list(), (std::vector<int>{1, 1, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 2, 2})));
    Paragraph unpaired(s, FRIBIDI_PAR_RTL, false);
    expect(eq(unpaired.level_list(), (std::vector<int>{1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2})));

    const FriBidiBracketType open = fribidi_get_bracket(U'('), close = fribidi_get_bracket(U')');
    expect(FRIBIDI_IS_BRACKET_OPEN(open));
    expect(!(FRIBIDI_IS_BRACKET_OPEN(close)));
    expect(eq(FRIBIDI_BRACKET_ID(open), FRIBIDI_BRACKET_ID(close)));
    expect(ne(FRIBIDI_BRACKET_ID(open), FRIBIDI_BRACKET_ID(fribidi_get_bracket(U'['))));
    expect(eq(fribidi_get_bracket(U'a'), static_cast<FriBidiBracketType>(FRIBIDI_NO_BRACKET)));
    expect(eq(pairs.brackets[0], static_cast<FriBidiBracketType>(FRIBIDI_NO_BRACKET)));
    expect(eq(pairs.brackets[2], open));
}};

UTest reorder_line_to_visual_order{"line to visual order", tag{"reorder"}, [] {
    Paragraph p(U"abc אבג def", FRIBIDI_PAR_ON);
    std::vector<FriBidiStrIndex> map(p.str.size());
    std::iota(map.begin(), map.end(), 0);
    std::vector<FriBidiChar> visual = p.str;
    const FriBidiLevel result = fribidi_reorder_line(FRIBIDI_FLAGS_DEFAULT, p.types.data(), length(p.str), 0, p.base,
                                                     p.levels.data(), visual.data(), map.data());
    expect(eq(result, 2));
    expect(eq(map, (std::vector<FriBidiStrIndex>{0, 1, 2, 3, 6, 5, 4, 7, 8, 9, 10})));
    expect(eq(chars(visual.data(), visual.size()), U"abc גבא def"));
}};

UTest log2_vis_visual_string_maps_and_mirroring{"visual string maps and mirroring", tag{"log2 vis"}, [] {
    auto logical = text(U"א(ב)");
    FriBidiParType base = FRIBIDI_PAR_ON;
    std::vector<FriBidiChar> visual(logical.size() + 1);
    std::vector<FriBidiStrIndex> ltov(logical.size() + 1), vtol(logical.size() + 1);
    std::vector<FriBidiLevel> levels(logical.size() + 1);
    const FriBidiLevel max = fribidi_log2vis(logical.data(), length(logical), &base, visual.data(), ltov.data(),
                                             vtol.data(), levels.data());
    expect(eq(max, 2));
    expect(eq(base, FRIBIDI_PAR_RTL));
    expect(eq(chars(visual.data(), logical.size()), U"(ב)א"));  // reversed, its brackets mirrored
    expect(eq(std::vector<FriBidiStrIndex>(ltov.begin(), ltov.begin() + 4), (std::vector<FriBidiStrIndex>{3, 2, 1, 0})));
    expect(eq(std::vector<FriBidiStrIndex>(vtol.begin(), vtol.begin() + 4), (std::vector<FriBidiStrIndex>{3, 2, 1, 0})));

    FriBidiChar mirrored = 0;
    expect(fribidi_get_mirror_char(U'(', &mirrored));
    expect(eq(mirrored, static_cast<FriBidiChar>(U')')));
    expect(fribidi_get_mirror_char(U'≮', &mirrored));  // NOT LESS-THAN
    expect(eq(mirrored, 0x226Fu));
    expect(!(fribidi_get_mirror_char(U'a', &mirrored)));
    expect(eq(mirrored, static_cast<FriBidiChar>(U'a')));
}};

UTest log2_vis_removing_bidi_marks{"removing bidi marks", tag{"log2 vis"}, [] {
    auto s = text(U"a\u200Eb\u202Bc\u202C");
    std::vector<FriBidiStrIndex> to(s.size()), from(s.size());
    std::iota(to.begin(), to.end(), 0);
    std::iota(from.begin(), from.end(), 0);
    std::vector<FriBidiLevel> levels(s.size(), 0);
    const FriBidiStrIndex n = fribidi_remove_bidi_marks(s.data(), length(s), to.data(), from.data(), levels.data());
    expect(eq(n, 3));
    expect(eq(chars(s.data(), static_cast<std::size_t>(n)), U"abc"));
    expect(eq(std::vector<FriBidiStrIndex>(from.begin(), from.begin() + 3), (std::vector<FriBidiStrIndex>{0, 2, 4})));
}};

UTest shaping_mirroring_of_rtl_levels{"mirroring of rtl levels", tag{"shaping"}, [] {
    auto s = text(U"(a)[b]");
    const std::vector<FriBidiLevel> levels{1, 1, 1, 0, 0, 0};
    fribidi_shape_mirroring(levels.data(), length(s), s.data());
    expect(eq(chars(s.data(), s.size()), U")a([b]"));
}};

UTest shaping_arabic_joining_types{"arabic joining types", tag{"shaping"}, [] {
    const std::pair<char32_t, FriBidiJoiningType> table[] = {
        {U'ب', FRIBIDI_JOINING_TYPE_D}, {U'ا', FRIBIDI_JOINING_TYPE_R}, {U'a', FRIBIDI_JOINING_TYPE_U},
        {U'\u064E', FRIBIDI_JOINING_TYPE_T}, {U'ـ', FRIBIDI_JOINING_TYPE_C}, {U'\u200D', FRIBIDI_JOINING_TYPE_C},
        {U'\u0001', FRIBIDI_JOINING_TYPE_G},  // BN, not a format character (those are T)
        {U'\u202B', FRIBIDI_JOINING_TYPE_T},
    };
    std::u32string all;
    for (auto [c, type] : table) {
        expect(eq(fribidi_get_joining_type(c), type));
        all.push_back(c);
    }
    auto s = text(all);
    std::vector<FriBidiJoiningType> types(s.size());
    fribidi_get_joining_types(s.data(), length(s), types.data());
    for (std::size_t i = 0; i < s.size(); ++i) expect(eq(types[i], table[i].second));
    expect(eq(std::string_view{fribidi_get_joining_type_name(FRIBIDI_JOINING_TYPE_D)}, "D"));
    expect(eq(std::string_view{fribidi_get_joining_type_name(FRIBIDI_JOINING_TYPE_T)}, "T"));
    expect(FRIBIDI_IS_JOINING_TYPE_D(FRIBIDI_JOINING_TYPE_D) && FRIBIDI_IS_JOINING_TYPE_R(FRIBIDI_JOINING_TYPE_R));
    expect(FRIBIDI_JOINS_RIGHT(FRIBIDI_JOINING_TYPE_R) && !FRIBIDI_JOINS_LEFT(FRIBIDI_JOINING_TYPE_R));
    expect(FRIBIDI_IS_JOIN_SKIPPED(FRIBIDI_JOINING_TYPE_T) && FRIBIDI_ARAB_SHAPES(FRIBIDI_JOINING_TYPE_D));
    expect(eq(FRIBIDI_JOINING_TYPE_D_VAL, FRIBIDI_JOINING_TYPE_D));
}};

namespace {
// fribidi's Arabic pipeline: types, levels, joining types, joining, shaping.
std::u32string shaped(std::u32string_view s, FriBidiFlags flags, bool through_fribidi_shape = false) {
    Paragraph p(s, FRIBIDI_PAR_ON);
    std::vector<FriBidiArabicProp> props(p.str.size());
    fribidi_get_joining_types(p.str.data(), length(p.str), props.data());
    fribidi_join_arabic(p.types.data(), length(p.str), p.levels.data(), props.data());
    if (through_fribidi_shape)
        fribidi_shape(flags, p.levels.data(), length(p.str), props.data(), p.str.data());
    else
        fribidi_shape_arabic(flags, p.levels.data(), length(p.str), props.data(), p.str.data());
    return chars(p.str.data(), p.str.size());
}
}  // namespace

UTest shaping_arabic_presentation_forms{"arabic presentation forms", tag{"shaping"}, [] {
    // BEH BEH: initial then final; BEH ALEF BEH: initial, final (ALEF is
    // right-joining, so the last BEH stands alone).
    expect(eq(shaped(U"بب", FRIBIDI_FLAG_SHAPE_ARAB_PRES), U"\uFE91\uFE90"));
    expect(eq(shaped(U"باب", FRIBIDI_FLAG_SHAPE_ARAB_PRES), U"\uFE91\uFE8E\uFE8F"));
    expect(eq(shaped(U"ببب", FRIBIDI_FLAG_SHAPE_ARAB_PRES), U"\uFE91\uFE92\uFE90"));
    // LAM ALEF: the ligature in ALEF's slot, LAM's left for removal (FRIBIDI_CHAR_FILL).
    expect(eq(shaped(U"لا", FRIBIDI_FLAGS_ARABIC), (std::u32string{static_cast<char32_t>(FRIBIDI_CHAR_FILL), U'\uFEFB'})));
    expect(eq(shaped(U"لا", FRIBIDI_FLAG_SHAPE_ARAB_PRES), U"\uFEDF\uFE8E"));
    // fribidi_shape: mirroring and Arabic shaping together.
    expect(eq(shaped(U"(بب)", FRIBIDI_FLAGS_DEFAULT | FRIBIDI_FLAGS_ARABIC, true), U")\uFE91\uFE90("));
}};

UTest char_sets_parse_name_and_convert{"parse name and convert", tag{"char sets"}, [] {
    expect(eq(fribidi_parse_charset("UTF-8"), FRIBIDI_CHAR_SET_UTF8));
    expect(eq(fribidi_parse_charset("utf-8"), FRIBIDI_CHAR_SET_UTF8));
    expect(eq(fribidi_parse_charset("CapRTL"), FRIBIDI_CHAR_SET_CAP_RTL));
    expect(eq(fribidi_parse_charset("ISO8859-6"), FRIBIDI_CHAR_SET_ISO8859_6));
    expect(eq(fribidi_parse_charset("ISO8859-8"), FRIBIDI_CHAR_SET_ISO8859_8));
    expect(eq(fribidi_parse_charset("CP1255"), FRIBIDI_CHAR_SET_CP1255));
    expect(eq(fribidi_parse_charset("CP1256"), FRIBIDI_CHAR_SET_CP1256));
    expect(eq(fribidi_parse_charset("EBCDIC"), _FRIBIDI_CHAR_SET_NOT_FOUND));
    expect(eq(FRIBIDI_CHAR_SET_NOT_FOUND, _FRIBIDI_CHAR_SET_NOT_FOUND));
    expect(eq(FRIBIDI_CHAR_SETS_NUM, 6));
    expect(eq(_FRIBIDI_CHAR_SETS_NUM_PLUS_ONE, 7));
    expect(eq(std::string_view{fribidi_char_set_name(FRIBIDI_CHAR_SET_UTF8)}, "UTF-8"));
    expect(eq(std::string_view{fribidi_char_set_title(FRIBIDI_CHAR_SET_CP1255)}, "CP1255 (MS Hebrew/Yiddish)"));
    expect(ne(fribidi_char_set_desc(FRIBIDI_CHAR_SET_CAP_RTL), nullptr));
    expect(eq(fribidi_char_set_desc(FRIBIDI_CHAR_SET_UTF8), nullptr));

    auto round_trip = [](FriBidiCharSet set, std::string_view bytes, std::u32string_view expected) {
        std::vector<FriBidiChar> us(bytes.size() + 1);
        const FriBidiStrIndex n = fribidi_charset_to_unicode(set, bytes.data(), static_cast<FriBidiStrIndex>(bytes.size()), us.data());
        if (set == FRIBIDI_CHAR_SET_CAP_RTL) {  // a character of the bidi type the letter stands for
            for (std::size_t i = 0; i < expected.size(); ++i)
                expect(eq(fribidi_get_bidi_type(us[i]), fribidi_get_bidi_type(expected[i]))) << i;
        } else {
            expect(eq(chars(us.data(), static_cast<std::size_t>(n)), expected)) << fribidi_char_set_name(set);
        }
        std::string back(bytes.size() * 4 + 1, '\0');
        const FriBidiStrIndex m = fribidi_unicode_to_charset(set, us.data(), n, back.data());
        expect(eq(std::string_view(back.data(), static_cast<std::size_t>(m)), bytes)) << fribidi_char_set_name(set);
    };
    round_trip(FRIBIDI_CHAR_SET_UTF8, "a\xD7\x90\xF0\x9F\x98\x80", U"aא\U0001F600");
    round_trip(FRIBIDI_CHAR_SET_ISO8859_8, "a\xE0", U"aא");
    round_trip(FRIBIDI_CHAR_SET_CP1255, "a\xE0", U"aא");
    round_trip(FRIBIDI_CHAR_SET_ISO8859_6, "a\xC7", U"aا");
    round_trip(FRIBIDI_CHAR_SET_CP1256, "a\xC7", U"aا");
    round_trip(FRIBIDI_CHAR_SET_CAP_RTL, "aBH1", U"aاב1");  // CapRTL: B is AL, H is R
}};

UTest deprecated_still_provided{"still provided", tag{"deprecated"}, [] {
    expect(fribidi_mirroring_status());
    expect(!(fribidi_set_mirroring(false)));
    expect(!(fribidi_mirroring_status()));
    expect(fribidi_set_mirroring(true));
    expect(fribidi_reorder_nsm_status());  // FRIBIDI_FLAGS_DEFAULT has it
    expect(!(fribidi_set_reorder_nsm(false)));
    expect(!(fribidi_reorder_nsm_status()));
    expect(fribidi_set_reorder_nsm(true));
    expect(eq(fribidi_get_type(U'א'), FRIBIDI_TYPE_RTL));
    expect(eq(fribidi_get_type_internal(U'1'), FRIBIDI_TYPE_EN));
    expect(eq(UNI_LRM, FRIBIDI_CHAR_LRM));
    expect(eq(FRIBIDI_TYPE_R, FRIBIDI_PAR_RTL));

    Paragraph p(U"abc אב", FRIBIDI_PAR_ON, false);
    FriBidiParType base = FRIBIDI_PAR_ON;
    std::vector<FriBidiLevel> levels(p.str.size());
    expect(eq(fribidi_get_par_embedding_levels(p.types.data(), length(p.str), &base, levels.data()), 2));
    expect(eq(levels, p.levels));
    base = FRIBIDI_PAR_ON;
    expect(eq(fribidi_log2vis_get_embedding_levels(p.types.data(), length(p.str), &base, levels.data()), 2));
    expect(eq(levels, p.levels));
}};

UTest debug_adapted_in_the_wrapper_namespace{"adapted in the wrapper namespace", tag{"debug"}, [] {
    // fribidi-common.h declares these two in C++ linkage (outside its extern
    // "C" block): the header's declarations cannot link. The adaptations call
    // the library's C functions.
    namespace fb = mcpplibs::mwrap::fribidi;
    expect(!(fb::fribidi_debug_status()));
    expect(!(fb::fribidi_set_debug(true)));  // the library is built without DEBUG
    static_assert(std::is_same_v<decltype(&fb::fribidi_set_debug), int (*)(int)>);
}};

UTest macros_constants_and_bits{"constants and bits", tag{"macros"}, [] {
    static_assert(FRIBIDI_TYPE_LTR == (FRIBIDI_MASK_STRONG | FRIBIDI_MASK_LETTER));
    static_assert(FRIBIDI_PAR_RTL == FRIBIDI_TYPE_RTL_VAL && FRIBIDI_TYPE_WR == FRIBIDI_PAR_WRTL);
    static_assert(FRIBIDI_FLAGS_DEFAULT == (FRIBIDI_FLAG_SHAPE_MIRRORING | FRIBIDI_FLAG_REORDER_NSM | FRIBIDI_FLAG_REMOVE_SPECIALS));
    static_assert(FRIBIDI_UNICODE_CHARS == 0x110000 && FRIBIDI_BIDI_MAX_EXPLICIT_LEVEL == 125);
    static_assert(FRIBIDI_CHAR_FILL == FRIBIDI_CHAR_ZWNBSP && FRIBIDI_CHAR_RLI == 0x2067);
    FriBidiFlags flags = 0;
    expect(eq(&FRIBIDI_SET_BITS(flags, FRIBIDI_FLAG_REORDER_NSM), &flags));
    expect(eq(flags, static_cast<FriBidiFlags>(FRIBIDI_FLAG_REORDER_NSM)));
    expect(eq(FRIBIDI_ADJUST_AND_TEST_BITS(flags, FRIBIDI_FLAG_SHAPE_MIRRORING, true), 1));
    expect(eq(FRIBIDI_TEST_BITS(flags, FRIBIDI_FLAG_SHAPE_MIRRORING), 1));
    FRIBIDI_UNSET_BITS(flags, FRIBIDI_FLAG_REORDER_NSM);
    expect(eq(flags, static_cast<FriBidiFlags>(FRIBIDI_FLAG_SHAPE_MIRRORING)));
    expect(eq(FRIBIDI_INCLUDE_BITS(flags, 4) & 4, 4u));
    expect(eq(FRIBIDI_EXCLUDE_BITS(flags, FRIBIDI_FLAG_SHAPE_MIRRORING), 0u));
}};
