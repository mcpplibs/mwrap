// Normalization, case folding, properties, width and grapheme breaks through the module.
#include <cstdlib>
#include <cstring>

import mcpplibs.mwrap.utf8proc;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::utf8proc::macros;

static_assert(macros::UTF8PROC_VERSION_MAJOR == 2 && macros::UTF8PROC_VERSION_MINOR == 10);
static_assert(macros::UTF8PROC_ERROR_NOMEM == -1 && macros::UTF8PROC_ERROR_INVALIDUTF8 == -3);

static bool same(utf8proc_uint8_t* text, const char* wanted) {
    const bool ok = text != nullptr && std::strcmp(reinterpret_cast<char*>(text), wanted) == 0;
    std::free(text);
    return ok;
}

UTest utf8proc_unicode_test{"the utf8proc unicode", tag{"unicode"}, [] {
    // "e" + COMBINING ACUTE ACCENT composes to U+00E9 under NFC; NFD splits it again.
    const auto* decomposed = reinterpret_cast<const utf8proc_uint8_t*>("e\xCC\x81");
    const auto* composed = reinterpret_cast<const utf8proc_uint8_t*>("\xC3\xA9");
    expect(same(utf8proc_NFC(decomposed), "\xC3\xA9"));
    expect(same(utf8proc_NFD(composed), "e\xCC\x81"));
    expect(same(utf8proc_NFKC_Casefold(reinterpret_cast<const utf8proc_uint8_t*>("STRASSE")), "strasse"));

    expect(!(utf8proc_tolower(U'A') != U'a' || utf8proc_toupper(U'é') != U'É'));
    expect(eq(utf8proc_category(U'7'), UTF8PROC_CATEGORY_ND));
    expect(!(utf8proc_charwidth(U'中') != 2 || utf8proc_charwidth(U'a') != 1));
    expect(eq(utf8proc_get_property(U'a')->category, UTF8PROC_CATEGORY_LL));

    utf8proc_int32_t state = 0;
    expect(!(utf8proc_grapheme_break_stateful(U'e', 0x0301, &state)));  // no break before a combining mark
    expect(!(!utf8proc_codepoint_valid(0x10FFFF) || utf8proc_codepoint_valid(0x110000)));

    utf8proc_int32_t codepoint = 0;
    expect(!(utf8proc_iterate(composed, -1, &codepoint) != 2 || codepoint != 0xE9));
    expect(eq(utf8proc_iterate(reinterpret_cast<const utf8proc_uint8_t*>("\xFF"), -1, &codepoint), macros::UTF8PROC_ERROR_INVALIDUTF8));
    expect(eq(std::strcmp(utf8proc_errmsg(macros::UTF8PROC_ERROR_NOMEM), "Memory for processing UTF-8 data could not be allocated."), 0));
    expect(eq(std::strncmp(utf8proc_version(), "2.10", 4), 0));
    expect(eq(utf8proc_utf8class['a'], 1));
}};
