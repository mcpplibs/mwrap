// hb-common, hb-set, hb-map and hb-unicode through the module: tags,
// directions, scripts, languages, features, versions; set and map algebra and
// iteration; the Unicode Character Database functions, and Unicode functions
// replaced one at a time over the default ones.

import std;
import mcpplibs.mwrap.harfbuzz;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

using namespace mcpplibs::mwrap::harfbuzz::macros;

UTest common_tags_directions_scripts_languages{"tags directions scripts languages", tag{"common"}, [] {
    expect(eq(hb_tag_from_string("liga", -1), HB_TAG('l', 'i', 'g', 'a')));
    expect(eq(hb_tag_from_string("ab", -1), HB_TAG('a', 'b', ' ', ' ')));
    char s[4];
    hb_tag_to_string(HB_TAG('k', 'e', 'r', 'n'), s);
    expect(eq(std::string_view(s, 4), "kern"));
    expect(eq(hb_direction_from_string("rtl", -1), HB_DIRECTION_RTL));
    expect(eq(std::string_view{hb_direction_to_string(HB_DIRECTION_TTB)}, "ttb"));
    expect(eq(HB_DIRECTION_REVERSE(HB_DIRECTION_LTR), HB_DIRECTION_RTL));
    expect(eq(hb_script_from_iso15924_tag(HB_TAG('A', 'r', 'a', 'b')), HB_SCRIPT_ARABIC));
    expect(eq(hb_script_from_string("Deva", -1), HB_SCRIPT_DEVANAGARI));
    expect(eq(hb_script_to_iso15924_tag(HB_SCRIPT_LATIN), HB_TAG('L', 'a', 't', 'n')));
    expect(eq(hb_script_get_horizontal_direction(HB_SCRIPT_HEBREW), HB_DIRECTION_RTL));
    expect(eq(hb_script_get_horizontal_direction(HB_SCRIPT_LATIN), HB_DIRECTION_LTR));
    hb_language_t en = hb_language_from_string("EN_us", -1);
    expect(eq(std::string_view{hb_language_to_string(en)}, "en-us"));
    expect(eq(en, hb_language_from_string("en-US", -1)));  // interned: one pointer per language
    expect(hb_language_matches(hb_language_from_string("en", -1), en));
    expect(ne(hb_language_get_default(), HB_LANGUAGE_INVALID));
    expect(eq(hb_language_from_string("", 0), HB_LANGUAGE_INVALID));
    hb_feature_t feature;
    expect(fatal(hb_feature_from_string("aalt[3:5]=2", -1, &feature)));
    expect(eq(feature.value, 2u));
    expect(eq(feature.start, 3u));
    expect(eq(feature.end, 5u));
    expect(!(hb_feature_from_string("=", -1, &feature)));
    unsigned major = 0, minor = 0, micro = 0;
    hb_version(&major, &minor, &micro);
    expect(eq(major, 14u));
    expect(eq(minor, 3u));
    expect(eq(std::string_view{hb_version_string()}, "14.3.0"));
    expect(hb_version_atleast(14, 3, 0));
    expect(!(hb_version_atleast(14, 3, 1)));
    expect(eq(std::string_view{hb_version_string()}, std::string_view{HB_VERSION_STRING}));
    expect(eq(hb_color_get_alpha(HB_COLOR(1, 2, 3, 4)), 4));
}};

UTest set_algebra_and_iteration{"algebra and iteration", tag{"set"}, [] {
    hb_set_t* a = hb_set_create();
    hb_set_add_range(a, 10, 19);
    hb_set_add(a, 100);
    hb_set_del(a, 15);
    expect(eq(hb_set_get_population(a), 10u));
    expect(hb_set_has(a, 14));
    expect(!(hb_set_has(a, 15)));
    expect(eq(hb_set_get_min(a), 10u));
    expect(eq(hb_set_get_max(a), 100u));
    hb_codepoint_t first = HB_SET_VALUE_INVALID, last = HB_SET_VALUE_INVALID;
    std::vector<std::pair<hb_codepoint_t, hb_codepoint_t>> ranges;
    while (hb_set_next_range(a, &first, &last)) ranges.emplace_back(first, last);
    expect(eq(ranges, (std::vector<std::pair<hb_codepoint_t, hb_codepoint_t>>{{10, 14}, {16, 19}, {100, 100}})));
    hb_codepoint_t c = HB_SET_VALUE_INVALID;
    expect(fatal(hb_set_previous(a, &c)));
    expect(eq(c, 100u));
    hb_codepoint_t out[4];
    expect(eq(hb_set_next_many(a, HB_SET_VALUE_INVALID, out, 4), 4u));
    expect(eq(out[3], 13u));
    hb_set_t* b = hb_set_copy(a);
    expect(hb_set_is_equal(a, b));
    expect(eq(hb_set_hash(a), hb_set_hash(b)));
    hb_set_clear(b);
    hb_set_add_range(b, 18, 30);
    hb_set_t* u = hb_set_copy(a);
    hb_set_union(u, b);
    expect(eq(hb_set_get_population(u), 21u));  // 10–14, 16–30, 100
    hb_set_t* i = hb_set_copy(a);
    hb_set_intersect(i, b);
    expect(eq(hb_set_get_population(i), 2u));
    hb_set_t* d = hb_set_copy(a);
    hb_set_subtract(d, b);
    expect(eq(hb_set_get_population(d), 8u));
    hb_set_t* x = hb_set_copy(a);
    hb_set_symmetric_difference(x, b);
    expect(eq(hb_set_get_population(x), 19u));  // 10 + 13 - 2 * {18, 19}
    expect(hb_set_is_subset(i, a));
    hb_set_invert(i);
    expect(hb_set_is_inverted(i));
    expect(!(hb_set_has(i, 18)));
    expect(hb_set_has(i, 0x10FFFF));
    hb_set_clear(i);
    expect(hb_set_is_empty(i));
    hb_set_add_sorted_array(i, out, 4);
    expect(eq(hb_set_get_population(i), 4u));
    hb_set_del_range(i, 10, 11);
    expect(eq(hb_set_get_min(i), 12u));
    for (hb_set_t* s : {a, b, u, i, d, x}) hb_set_destroy(s);
    expect(hb_set_is_empty(hb_set_get_empty()));
}};

UTest map_set_get_iterate{"set get iterate", tag{"map"}, [] {
    hb_map_t* m = hb_map_create();
    hb_map_set(m, 1, 10);
    hb_map_set(m, 2, 20);
    hb_map_set(m, 3, 30);
    hb_map_del(m, 2);
    expect(eq(hb_map_get_population(m), 2u));
    expect(eq(hb_map_get(m, 3), 30u));
    expect(eq(hb_map_get(m, 2), HB_MAP_VALUE_INVALID));
    expect(hb_map_has(m, 1));
    std::map<hb_codepoint_t, hb_codepoint_t> seen;
    int idx = -1;
    hb_codepoint_t key = 0, value = 0;
    while (hb_map_next(m, &idx, &key, &value)) seen[key] = value;
    expect(eq(seen, (std::map<hb_codepoint_t, hb_codepoint_t>{{1, 10}, {3, 30}})));
    hb_set_t* keys = hb_set_create();
    hb_set_t* values = hb_set_create();
    hb_map_keys(m, keys);
    hb_map_values(m, values);
    expect(hb_set_has(keys, 3) && hb_set_has(values, 30));
    hb_map_t* copy = hb_map_copy(m);
    expect(hb_map_is_equal(m, copy));
    expect(eq(hb_map_hash(m), hb_map_hash(copy)));
    hb_map_t* other = hb_map_create();
    hb_map_set(other, 4, 40);
    hb_map_update(copy, other);
    expect(eq(hb_map_get_population(copy), 3u));
    hb_map_clear(copy);
    expect(hb_map_is_empty(copy));
    expect(hb_map_allocation_successful(m));
    hb_set_destroy(values);
    hb_set_destroy(keys);
    hb_map_destroy(other);
    hb_map_destroy(copy);
    hb_map_destroy(m);
}};

UTest unicode_default_functions{"default functions", tag{"unicode"}, [] {
    hb_unicode_funcs_t* u = hb_unicode_funcs_get_default();
    expect(hb_unicode_funcs_is_immutable(u));
    expect(eq(hb_unicode_general_category(u, 'a'), HB_UNICODE_GENERAL_CATEGORY_LOWERCASE_LETTER));
    expect(eq(hb_unicode_general_category(u, 0x0301), HB_UNICODE_GENERAL_CATEGORY_NON_SPACING_MARK));
    expect(eq(hb_unicode_combining_class(u, 0x0301), HB_UNICODE_COMBINING_CLASS_ABOVE));
    expect(eq(hb_unicode_mirroring(u, '('), static_cast<hb_codepoint_t>(')')));
    expect(eq(hb_unicode_script(u, 0x0915), HB_SCRIPT_DEVANAGARI));
    expect(eq(hb_unicode_script(u, 0x0627), HB_SCRIPT_ARABIC));
    expect(eq(hb_unicode_script(u, ' '), HB_SCRIPT_COMMON));
    hb_codepoint_t ab = 0;
    expect(fatal(hb_unicode_compose(u, 'e', 0x0301, &ab)));
    expect(eq(ab, 0xE9u));
    hb_codepoint_t a = 0, b = 0;
    expect(fatal(hb_unicode_decompose(u, 0xE9, &a, &b)));
    expect(eq(a, static_cast<hb_codepoint_t>('e')));
    expect(eq(b, 0x0301u));
    expect(ge(HB_UNICODE_MAX, 0x10FFFFu));
}};

UTest unicode_custom_functions_over_the_default{"custom functions over the default", tag{"unicode"}, [] {
    hb_unicode_funcs_t* u = hb_unicode_funcs_create(hb_unicode_funcs_get_default());
    expect(eq(hb_unicode_funcs_get_parent(u), hb_unicode_funcs_get_default()));
    hb_unicode_funcs_set_script_func(
        u, [](hb_unicode_funcs_t*, hb_codepoint_t cp, void*) { return cp == 'x' ? HB_SCRIPT_GREEK : HB_SCRIPT_LATIN; }, nullptr,
        nullptr);
    hb_unicode_funcs_make_immutable(u);
    expect(eq(hb_unicode_script(u, 'x'), HB_SCRIPT_GREEK));
    expect(eq(hb_unicode_general_category(u, 'x'), HB_UNICODE_GENERAL_CATEGORY_LOWERCASE_LETTER));  // the parent's
    hb_buffer_t* buffer = hb_buffer_create();
    hb_buffer_set_unicode_funcs(buffer, u);
    hb_buffer_add_utf8(buffer, "x", -1, 0, -1);
    hb_buffer_guess_segment_properties(buffer);
    expect(eq(hb_buffer_get_script(buffer), HB_SCRIPT_GREEK));
    hb_buffer_destroy(buffer);
    hb_unicode_funcs_destroy(u);
    expect(ne(hb_unicode_funcs_get_empty(), nullptr));
}};
