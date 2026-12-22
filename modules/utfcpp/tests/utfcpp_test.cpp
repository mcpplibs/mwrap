import std;
import mcpplibs.mwrap.utfcpp;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest checked_conversions_and_cpp20{"checked UTF-8/16/32 conversions and C++17/20 overloads", tag{"api"}, [] {
    const std::string s = "A\xC3\xA9\xE4\xB8\xAD\xF0\x9F\x98\x80"; // A é 中 😀

    // Iterator-range conversions
    std::vector<utf8::utfchar16_t> v16;
    utf8::utf8to16(s.begin(), s.end(), std::back_inserter(v16));
    std::string back_from_16;
    utf8::utf16to8(v16.begin(), v16.end(), std::back_inserter(back_from_16));
    expect(eq(back_from_16, s));

    std::vector<utf8::utfchar32_t> v32;
    utf8::utf8to32(s.begin(), s.end(), std::back_inserter(v32));
    expect(eq(v32.size(), std::size_t{4}));
    expect(eq(v32[0], U'A'));
    expect(eq(v32[3], U'\U0001F600'));
    std::string back_from_32;
    utf8::utf32to8(v32.begin(), v32.end(), std::back_inserter(back_from_32));
    expect(eq(back_from_32, s));

    // C++17 string / string_view helpers
    std::u16string u16 = utf8::utf8to16(s);
    std::u32string u32 = utf8::utf8to32(std::string_view{s});
    expect(eq(utf8::utf16to8(u16), s));
    expect(eq(utf8::utf32to8(u32), s));

    // C++20 u8string / u8string_view helpers
    std::u8string u8 = u8"A\u00E9\u4E2D\U0001F600";
    std::u16string u16_from_u8 = utf8::utf8to16(std::u8string_view{u8});
    std::u32string u32_from_u8 = utf8::utf8to32(u8);
    expect(eq(utf8::utf16tou8(u16_from_u8), u8));
    expect(eq(utf8::utf32tou8(std::u32string_view{u32_from_u8}), u8));
}};

UTest validation_bom_and_replace{"validation, BOM detection and replace_invalid for UTF-8/16", tag{"api"}, [] {
    expect(eq(static_cast<unsigned>(utf8::bom[0]), 0xEFu));
    expect(eq(static_cast<unsigned>(utf8::bom[1]), 0xBBu));
    expect(eq(static_cast<unsigned>(utf8::bom[2]), 0xBFu));

    const std::string with_bom = "\xEF\xBB\xBFhello";
    expect(utf8::starts_with_bom(with_bom));
    expect(utf8::starts_with_bom(with_bom.begin(), with_bom.end()));
    expect(!utf8::starts_with_bom(std::string{"hello"}));

    expect(utf8::is_valid("valid utf-8"));
    expect(utf8::is_valid(std::string{"\xE4\xB8\xAD"}));
    const std::string bad = "ok\xFF!";
    expect(!utf8::is_valid(bad));
    expect(eq(utf8::find_invalid(bad), std::size_t{2}));
    expect(eq(utf8::find_invalid(bad.c_str()), bad.c_str() + 2));
    expect(eq(utf8::find_invalid(bad.begin(), bad.end()), bad.begin() + 2));

    std::string fixed;
    utf8::replace_invalid(bad.begin(), bad.end(), std::back_inserter(fixed), '?');
    expect(eq(fixed, std::string{"ok?!"}));

    std::u16string good16 = u"A\U0001F600";
    expect(utf8::is_valid16(good16.begin(), good16.end()));
    std::u16string bad16{u'A', char16_t{0xD800}, u'B'};
    expect(!utf8::is_valid16(bad16.begin(), bad16.end()));
    expect(eq(utf8::find_invalid16(bad16.begin(), bad16.end()), bad16.begin() + 1));
    std::u16string fixed16;
    utf8::replace_invalid16(bad16.begin(), bad16.end(), std::back_inserter(fixed16), u'?');
    expect(eq(fixed16, std::u16string{u"A?B"}));
}};

UTest iterators_navigation_and_append{"checked append, next, prior, peek_next, advance, distance and iterators", tag{"api"}, [] {
    std::string s;
    utf8::append(U'A', std::back_inserter(s));
    utf8::append(U'\u4E2D', std::back_inserter(s));
    utf8::append(U'\U0001F600', std::back_inserter(s));

    expect(eq(static_cast<std::ptrdiff_t>(utf8::distance(s.begin(), s.end())), std::ptrdiff_t{3}));
    auto it = s.begin();
    expect(eq(utf8::peek_next(it, s.end()), U'A'));
    expect(eq(utf8::next(it, s.end()), U'A'));
    expect(eq(utf8::next(it, s.end()), U'\u4E2D'));
    expect(eq(utf8::prior(it, s.begin()), U'\u4E2D'));
    utf8::advance(it, 1, s.end());
    expect(eq(utf8::peek_next(it, s.end()), U'\U0001F600'));

    std::vector<utf8::utfchar32_t> via_iter;
    for (utf8::iterator<std::string::const_iterator> ui(s.begin(), s.begin(), s.end()),
         end(s.end(), s.begin(), s.end()); ui != end; ++ui) {
        via_iter.push_back(*ui);
    }
    expect(eq(via_iter.size(), std::size_t{3}));
    expect(eq(via_iter[2], U'\U0001F600'));

    std::u16string s16;
    utf8::append16(U'X', std::back_inserter(s16));
    utf8::append16(U'\U0001F600', std::back_inserter(s16));
    expect(eq(static_cast<std::ptrdiff_t>(utf8::distance16(s16.begin(), s16.end())), std::ptrdiff_t{2}));
    auto it16 = s16.begin();
    expect(eq(utf8::peek_next16(it16, s16.end()), U'X'));
    expect(eq(utf8::next16(it16, s16.end()), U'X'));
    utf8::advance16(it16, 1, s16.end());
    expect(it16 == s16.end());
    expect(eq(utf8::prior16(it16, s16.begin()), U'\U0001F600'));

    std::vector<utf8::utfchar32_t> via_iter16;
    for (utf8::iterator16<std::u16string::const_iterator> ui(s16.begin(), s16.begin(), s16.end()),
         end(s16.end(), s16.begin(), s16.end()); ui != end; ++ui) {
        via_iter16.push_back(*ui);
    }
    expect(eq(via_iter16.size(), std::size_t{2}));
    expect(eq(via_iter16[1], U'\U0001F600'));
}};

UTest checked_exceptions{"all four exception types derive from utf8::exception", tag{"api"}, [] {
    bool saw_cp = false;
    try {
        std::string out;
        utf8::append(utf8::utfchar32_t{0x110000u}, std::back_inserter(out));
    } catch (const utf8::invalid_code_point& e) {
        saw_cp = (e.code_point() == utf8::utfchar32_t{0x110000u});
    }
    expect(saw_cp);

    bool saw_u8 = false;
    try {
        const std::string bad = "\xFF";
        auto it = bad.begin();
        (void)utf8::next(it, bad.end());
    } catch (const utf8::invalid_utf8& e) {
        saw_u8 = (static_cast<unsigned>(e.utf8_octet()) == 0xFFu);
    }
    expect(saw_u8);

    bool saw_u16 = false;
    try {
        const std::u16string bad16{char16_t{0xDC00}};
        auto it = bad16.begin();
        (void)utf8::next16(it, bad16.end());
    } catch (const utf8::invalid_utf16& e) {
        saw_u16 = (static_cast<unsigned>(e.utf16_word()) == 0xDC00u);
    }
    expect(saw_u16);

    bool saw_room = false;
    try {
        const std::string truncated = "\xE4\xB8";
        auto it = truncated.begin();
        (void)utf8::next(it, truncated.end());
    } catch (const utf8::not_enough_room&) {
        saw_room = true;
    }
    expect(saw_room);
}};

UTest unchecked_api{"utf8::unchecked conversions, navigation and iterators", tag{"api"}, [] {
    std::string s;
    utf8::unchecked::append(U'H', std::back_inserter(s));
    utf8::unchecked::append(U'\U0001F600', std::back_inserter(s));
    expect(eq(static_cast<std::ptrdiff_t>(utf8::unchecked::distance(s.begin(), s.end())), std::ptrdiff_t{2}));

    std::u16string u16;
    utf8::unchecked::utf8to16(s.begin(), s.end(), std::back_inserter(u16));
    std::u32string u32;
    utf8::unchecked::utf8to32(s.begin(), s.end(), std::back_inserter(u32));
    std::string b16, b32;
    utf8::unchecked::utf16to8(u16.begin(), u16.end(), std::back_inserter(b16));
    utf8::unchecked::utf32to8(u32.begin(), u32.end(), std::back_inserter(b32));
    expect(eq(b16, s));
    expect(eq(b32, s));

    auto it = s.begin();
    expect(eq(utf8::unchecked::peek_next(it), U'H'));
    expect(eq(utf8::unchecked::next(it), U'H'));
    expect(eq(utf8::unchecked::prior(it), U'H'));
    utf8::unchecked::advance(it, 1);
    expect(eq(utf8::unchecked::peek_next(it), U'\U0001F600'));

    utf8::unchecked::iterator<std::string::const_iterator> ui(s.begin());
    expect(eq(*ui, U'H'));
    ++ui;
    expect(eq(*ui, U'\U0001F600'));

    std::u16string s16;
    utf8::unchecked::append16(U'Z', std::back_inserter(s16));
    utf8::unchecked::append16(U'\U0001F600', std::back_inserter(s16));
    expect(eq(static_cast<std::ptrdiff_t>(utf8::unchecked::distance16(s16.begin(), s16.end())), std::ptrdiff_t{2}));
    auto it16 = s16.begin();
    expect(eq(utf8::unchecked::peek_next16(it16), U'Z'));
    expect(eq(utf8::unchecked::next16(it16), U'Z'));
    utf8::unchecked::advance16(it16, 1);
    expect(eq(utf8::unchecked::prior16(it16), U'\U0001F600'));
    utf8::unchecked::iterator16<std::u16string::const_iterator> ui16(s16.begin());
    expect(eq(*ui16, U'Z'));

    std::string bad = "a\xFFz";
    std::string rep;
    utf8::unchecked::replace_invalid(bad.begin(), bad.end(), std::back_inserter(rep), '?');
    expect(eq(rep, std::string{"a?z"}));
    std::u16string bad16{u'a', char16_t{0xD800}, u'z'};
    std::u16string rep16;
    utf8::unchecked::replace_invalid16(bad16.begin(), bad16.end(), std::back_inserter(rep16), u'?');
    expect(eq(rep16, std::u16string{u"a?z"}));
}};
