// The raw header and the import in one translation unit (the side header
// first, the canonical order): the module's names are the very same entities
// as the header's; the macros a C++ entity cannot be work beside them — the
// extern "C" brackets and SB_PUBLIC on a declaration of one's own, and
// SB_DEPRECATED.
#include <mwrap/sheenbidi/macros.hpp>

import std;
import mcpplibs.mwrap.sheenbidi;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

// A declaration of one's own in SheenBidi's style, inside its extern "C" brackets.
SB_EXTERN_C_BEGIN
SB_PUBLIC int mwrap_sheenbidi_test_entry(int value);
SB_EXTERN_C_END
int mwrap_sheenbidi_test_entry(int value) { return value + 1; }

SB_DEPRECATED int mwrap_sheenbidi_old(int value);
int mwrap_sheenbidi_old(int value) { return value; }

UTest header_mix_same_entities{"same entities", tag{"header mix"}, [] {
    // One declaration each, whichever way it was introduced.
    static_assert(std::is_same_v<decltype(&::SBAlgorithmCreate), decltype(&SBAlgorithmCreate)>);
    static_assert(std::is_same_v<::SBLevel, std::uint8_t> && std::is_same_v<::SBUInteger, std::uintptr_t>);
    static_assert(std::is_same_v<::SBRun, ::_SBRun> && sizeof(SBRun) == sizeof(::SBRun));
    expect(eq(&::SBCodepointGetBidiType, &SBCodepointGetBidiType));
    expect(eq(::SBCodepointGetBidiType(0x05D0), SBBidiTypeR));  // the header's enumerator
    expect(eq(mwrap_sheenbidi_test_entry(41), 42));
}};

UTest header_mix_enumerators_beside_the_constants{"enumerators beside the constants", tag{"header mix"}, [] {
    namespace m = mcpplibs::mwrap::sheenbidi::macros;
    // The header's enumerators (of an unnamed enum) and the module's constants
    // have the same values; the constants have the header's typedef.
    static_assert(m::SBBidiTypeAL == SBBidiTypeAL && m::SBScriptHEBR == SBScriptHEBR);
    static_assert(std::is_same_v<decltype(m::SBBidiTypeAL), const SBBidiType>);
    for (SBCodepoint c : {U'a', U'א', U'ا', U'1', U'١'}) {
        const SBBidiType t = SBCodepointGetBidiType(c);
        expect(eq(SBBidiTypeIsStrong(t), (m::SBBidiTypeIsStrong)(t)));
        expect(eq(SBBidiTypeIsWeak(t), (m::SBBidiTypeIsWeak)(t)));
    }
}};

UTest header_mix_macros_beside_the_mappings{"macros beside the mappings", tag{"header mix"}, [] {
    namespace m = mcpplibs::mwrap::sheenbidi::macros;
    // An object-like macro expands even in a qualified name: set it aside to
    // name the constant.
    constexpr auto raw = SBLevelDefaultLTR;
#pragma push_macro("SBLevelDefaultLTR")
#undef SBLevelDefaultLTR
    static_assert(m::SBLevelDefaultLTR == raw);
#pragma pop_macro("SBLevelDefaultLTR")
    // A function-like macro is not expanded when its name is followed by `)`.
    expect(eq(SBCodepointIsValid(0x10FFFFu), (m::SBCodepointIsValid)(0x10FFFFu)));
    // The experimental text API is compiled out, in the header as in the module.
#if SB_TEXT_API_SUPPORTED
    fail("compat.sheenbidi is built without SB_CONFIG_EXPERIMENTAL_TEXT_API");
#endif
}};

UTest header_mix_deprecated_function{"deprecated function", tag{"header mix"}, [] {
    // SBScriptGetOpenTypeTag is SB_DEPRECATED upstream; the module exports it
    // as it is. Its replacement is SBScriptGetUnicodeTag.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
    expect(eq(SBScriptGetOpenTypeTag(SBScriptARAB), 0x61726162u));  // 'arab'
    expect(eq(mwrap_sheenbidi_old(7), 7));
#pragma GCC diagnostic pop
    expect(eq(SBScriptGetUnicodeTag(SBScriptARAB), 0x41726162u));  // 'Arab'
}};
