// The SheenBidi API through the module, spelled as <SheenBidi/SheenBidi.h>
// documents it: code point properties (bidi types, general categories,
// mirrors, scripts and their tags), UTF-8 / UTF-16 decoding and code point
// sequences, paragraph boundaries and base levels, embedding levels (with the
// UAX #9 N0 bracket pair example and explicit isolates), lines and their runs
// in visual order, the mirror locator, the script locator, retain/release, a
// custom allocator, and the version. Only the module is imported; no
// SheenBidi header is included.

import std;
import mcpplibs.mwrap.sheenbidi;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

using namespace mcpplibs::mwrap::sheenbidi::macros;  // SBBidiTypeL, SBLevelDefaultLTR, SBBidiTypeIsStrong …

namespace {

SBCodepointSequence utf32(const std::u32string& s) {
    return {SBStringEncodingUTF32, s.data(), s.size()};
}

// One paragraph and its first line, released together.
struct Laid {
    SBAlgorithmRef algorithm;
    SBParagraphRef paragraph;
    SBLineRef line;

    Laid(const SBCodepointSequence& seq, SBLevel base)
        : algorithm(SBAlgorithmCreate(&seq)),
          paragraph(SBAlgorithmCreateParagraph(algorithm, 0, seq.stringLength, base)),
          line(SBParagraphCreateLine(paragraph, 0, SBParagraphGetLength(paragraph))) {}
    ~Laid() {
        SBLineRelease(line);
        SBParagraphRelease(paragraph);
        SBAlgorithmRelease(algorithm);
    }
    Laid(const Laid&) = delete;
    Laid& operator=(const Laid&) = delete;

    std::vector<SBLevel> levels() const {
        const SBLevel* p = SBParagraphGetLevelsPtr(paragraph);
        return {p, p + SBParagraphGetLength(paragraph)};
    }
    std::vector<SBRun> runs() const {
        const SBRun* p = SBLineGetRunsPtr(line);
        return {p, p + SBLineGetRunCount(line)};
    }
    // The logical indices in visual order, as a renderer draws them.
    std::vector<std::size_t> visual() const {
        std::vector<std::size_t> out;
        for (const SBRun& r : runs()) {
            for (SBUInteger i = 0; i < r.length; ++i)
                out.push_back(r.level & 1 ? r.offset + r.length - 1 - i : r.offset + i);
        }
        return out;
    }
};

std::string digits(const std::vector<SBLevel>& levels) {
    std::string out;
    for (SBLevel l : levels) out += static_cast<char>('0' + l);
    return out;
}

}  // namespace

UTest api_version{"version", tag{"api"}, [] {
    expect(eq(std::string_view{SBVersionGetString()}, "3.0.0"));
    expect(eq(std::string_view{SBVersionGetString()}, std::string_view{SHEENBIDI_VERSION_STRING}));
    expect(eq(SHEENBIDI_VERSION_MAJOR, 3));
}};

UTest api_bidi_types{"bidi types", tag{"api"}, [] {
    expect(eq(SBCodepointGetBidiType(U'a'), SBBidiTypeL));
    expect(eq(SBCodepointGetBidiType(U'א'), SBBidiTypeR));
    expect(eq(SBCodepointGetBidiType(U'ا'), SBBidiTypeAL));
    expect(eq(SBCodepointGetBidiType(U'1'), SBBidiTypeEN));
    expect(eq(SBCodepointGetBidiType(U'١'), SBBidiTypeAN));
    expect(eq(SBCodepointGetBidiType(U' '), SBBidiTypeWS));
    expect(eq(SBCodepointGetBidiType(U'⁧'), SBBidiTypeRLI));
    expect(eq(SBCodepointGetBidiType(U'̀'), SBBidiTypeNSM));
    expect(SBBidiTypeIsStrong(SBCodepointGetBidiType(U'א')));
    expect(SBBidiTypeIsWeak(SBBidiTypeEN));
    expect(SBBidiTypeIsNeutral(SBBidiTypeON));
    expect(SBBidiTypeIsFormat(SBBidiTypePDI));
    // Unicode 17.0: U+10940 SIDETIC LETTER N01 is right to left.
    expect(eq(SBCodepointGetBidiType(0x10940), SBBidiTypeR));
}};

UTest api_categories_mirrors_scripts{"categories mirrors scripts", tag{"api"}, [] {
    expect(eq(SBCodepointGetGeneralCategory(U'A'), SBGeneralCategoryLU));
    expect(eq(SBCodepointGetGeneralCategory(U'٣'), SBGeneralCategoryND));
    expect(SBGeneralCategoryIsLetter(SBCodepointGetGeneralCategory(U'ب')));
    expect(SBGeneralCategoryIsPunctuation(SBCodepointGetGeneralCategory(U'(')));
    expect(eq(SBCodepointGetMirror(U'('), U')'));
    expect(eq(SBCodepointGetMirror(U'«'), U'»'));
    expect(eq(SBCodepointGetMirror(U'a'), 0u));
    expect(eq(SBCodepointGetScript(U'ب'), SBScriptARAB));
    expect(eq(SBCodepointGetScript(U'א'), SBScriptHEBR));
    expect(eq(SBCodepointGetScript(U' '), SBScriptZYYY));
    expect(eq(SBCodepointGetScript(0x10940), SBScriptSIDT));
    expect(eq(SBScriptGetUnicodeTag(SBScriptARAB), 0x41726162u));  // 'Arab'
    expect(eq(SBScriptGetUnicodeTag(SBScriptSIDT), 0x53696474u));  // 'Sidt'
}};

UTest api_decoding{"decoding", tag{"api"}, [] {
    const std::string utf8 = "a\xD7\x90\xF0\x90\xA5\x80";  // a, U+05D0, U+10940
    const auto* bytes = reinterpret_cast<const SBUInt8*>(utf8.data());
    SBUInteger i = 0;
    expect(eq(SBCodepointDecodeNextFromUTF8(bytes, utf8.size(), &i), U'a'));
    expect(eq(SBCodepointDecodeNextFromUTF8(bytes, utf8.size(), &i), U'א'));
    expect(eq(SBCodepointDecodeNextFromUTF8(bytes, utf8.size(), &i), 0x10940u));
    expect(eq(i, utf8.size()));
    expect(eq(SBCodepointDecodeNextFromUTF8(bytes, utf8.size(), &i), SBCodepointInvalid));
    expect(eq(SBCodepointDecodePreviousFromUTF8(bytes, utf8.size(), &i), 0x10940u));

    const SBUInt16 utf16[] = {0xD802, 0xDD40, 0x05D0, 0xDC00};  // U+10940, U+05D0, a lone surrogate
    i = 0;
    expect(eq(SBCodepointDecodeNextFromUTF16(utf16, 4, &i), 0x10940u));
    expect(eq(SBCodepointDecodeNextFromUTF16(utf16, 4, &i), U'א'));
    expect(eq(SBCodepointDecodeNextFromUTF16(utf16, 4, &i), static_cast<SBCodepoint>(SBCodepointFaulty)));
    i = 4;
    expect(eq(SBCodepointDecodePreviousFromUTF16(utf16, 4, &i), static_cast<SBCodepoint>(SBCodepointFaulty)));
    expect(!(SBCodepointIsValid(0xD800u)));
    expect(SBCodepointIsSurrogate(0xDFFFu));

    const SBCodepointSequence seq{SBStringEncodingUTF8, utf8.data(), utf8.size()};
    i = 0;
    expect(eq(SBCodepointSequenceGetCodepointAt(&seq, &i), U'a'));
    i = utf8.size();
    expect(eq(SBCodepointSequenceGetCodepointBefore(&seq, &i), 0x10940u));
    expect(eq(i, 3u));
}};

UTest api_paragraph_boundaries{"paragraph boundaries", tag{"api"}, [] {
    const std::u32string text = U"abc\r\nאבג x";
    const auto seq = utf32(text);
    SBAlgorithmRef algorithm = SBAlgorithmCreate(&seq);
    const SBBidiType* types = SBAlgorithmGetBidiTypesPtr(algorithm);
    expect(eq(types[3], SBBidiTypeB));
    expect(eq(types[5], SBBidiTypeR));
    SBUInteger length = 0, separator = 0;
    SBAlgorithmGetParagraphBoundary(algorithm, 0, text.size(), &length, &separator);
    expect(eq(length, 5u));  // "abc\r\n": CR LF is one separator
    expect(eq(separator, 2u));
    SBAlgorithmGetParagraphBoundary(algorithm, 5, text.size() - 5, &length, &separator);
    expect(eq(length, 4u));
    expect(eq(separator, 1u));

    SBParagraphRef second = SBAlgorithmCreateParagraph(algorithm, 5, text.size() - 5, SBLevelDefaultLTR);
    expect(eq(SBParagraphGetOffset(second), 5u));
    expect(eq(SBParagraphGetLength(second), 4u));
    expect(eq(SBParagraphGetBaseLevel(second), 1));  // first strong is Hebrew
    SBParagraphRelease(second);
    SBAlgorithmRelease(algorithm);
}};

UTest api_levels_and_visual_order{"levels and visual order", tag{"api"}, [] {
    // "abc אבג" in an RTL paragraph: the Hebrew run first and reversed.
    const std::u32string text = U"abc אבג";
    Laid rtl(utf32(text), 1);
    expect(eq(digits(rtl.levels()), "2221111"));
    expect(eq(rtl.visual(), (std::vector<std::size_t>{6, 5, 4, 3, 0, 1, 2})));
    Laid ltr(utf32(text), SBLevelDefaultLTR);
    expect(eq(SBParagraphGetBaseLevel(ltr.paragraph), 0));
    expect(eq(digits(ltr.levels()), "0000111"));
    expect(eq(ltr.visual(), (std::vector<std::size_t>{0, 1, 2, 3, 6, 5, 4})));
    // No strong character: the default decides.
    Laid neutral_rtl(utf32(U"123 !"), SBLevelDefaultRTL);
    expect(eq(SBParagraphGetBaseLevel(neutral_rtl.paragraph), 1));
}};

UTest api_bracket_pairs{"bracket pairs", tag{"api"}, [] {
    // UAX #9's N0 example "AB(CD[&ef]!)gh" (uppercase right to left; here
    // Hebrew letters for A–D) in an RTL paragraph: both bracket pairs follow
    // the R before them, so they resolve to level 1 with "&" and "!", and only
    // "ef" and "gh" are at level 2 — the levels the example lists.
    const std::u32string text = U"אב(גד[&ef]!)gh";
    Laid laid(utf32(text), 1);
    expect(eq(digits(laid.levels()), "11111112211122"));
    // Every bracket is at an odd level, so all four are drawn mirrored. The
    // locator reports them in the line's visual order.
    SBMirrorLocatorRef locator = SBMirrorLocatorCreate();
    SBMirrorLocatorLoadLine(locator, laid.line, text.data());
    std::vector<std::pair<SBUInteger, SBCodepoint>> mirrored;
    while (SBMirrorLocatorMoveNext(locator)) {
        const SBMirrorAgent* agent = SBMirrorLocatorGetAgent(locator);
        expect(eq(agent->codepoint, static_cast<SBCodepoint>(text[agent->index])));
        mirrored.emplace_back(agent->index, agent->mirror);
    }
    expect(eq(mirrored, (std::vector<std::pair<SBUInteger, SBCodepoint>>{{9, U'['}, {11, U'('}, {2, U')'}, {5, U']'}})));
    SBMirrorLocatorReset(locator);
    expect(SBMirrorLocatorMoveNext(locator));
    expect(eq(SBMirrorLocatorGetAgent(locator)->index, mirrored.front().first));
    SBMirrorLocatorRelease(locator);
}};

UTest api_isolates{"isolates", tag{"api"}, [] {
    // An RLI … PDI isolate inside an LTR paragraph keeps "abc" outside it at 0.
    const std::u32string text = U"abc ⁧אב 12⁩ def";
    Laid laid(utf32(text), 0);
    const auto levels = laid.levels();
    expect(eq(levels[0], 0));
    expect(eq(levels[5], 1));   // Hebrew inside the isolate
    expect(eq(levels[8], 2));   // the digits after it, EN in an RTL isolate
    expect(eq(levels[text.size() - 1], 0));
}};

UTest api_script_locator{"script locator", tag{"api"}, [] {
    const std::string utf8 = "abc \xD8\xB9\xD8\xB1\xD8\xA8\xD9\x8A \xD7\x90";  // "abc عربي א"
    const SBCodepointSequence seq{SBStringEncodingUTF8, utf8.data(), utf8.size()};
    SBScriptLocatorRef locator = SBScriptLocatorCreate();
    SBScriptLocatorLoadCodepoints(locator, &seq);
    std::vector<SBScriptAgent> runs;
    while (SBScriptLocatorMoveNext(locator)) runs.push_back(*SBScriptLocatorGetAgent(locator));
    expect(fatal(eq(runs.size(), 3u)));
    expect(eq(runs[0].script, SBScriptLATN));
    expect(eq(runs[1].script, SBScriptARAB));
    expect(eq(runs[2].script, SBScriptHEBR));
    expect(eq(runs[2].offset + runs[2].length, utf8.size()));
    SBScriptLocatorReset(locator);
    expect(SBScriptLocatorMoveNext(locator));
    expect(eq(SBScriptLocatorGetAgent(locator)->offset, 0u));
    SBScriptLocatorRelease(SBScriptLocatorRetain(locator));
    SBScriptLocatorRelease(locator);
}};

UTest api_retain_release{"retain release", tag{"api"}, [] {
    const std::u32string text = U"abc";
    const auto seq = utf32(text);
    SBAlgorithmRef algorithm = SBAlgorithmCreate(&seq);
    expect(eq(SBAlgorithmRetain(algorithm), algorithm));
    SBParagraphRef paragraph = SBAlgorithmCreateParagraph(algorithm, 0, 3, 0);
    SBAlgorithmRelease(algorithm);
    SBAlgorithmRelease(algorithm);  // the paragraph keeps what it needs
    expect(eq(SBParagraphRetain(paragraph), paragraph));
    SBParagraphRelease(paragraph);
    SBLineRef line = SBParagraphCreateLine(paragraph, 0, 3);
    SBParagraphRelease(paragraph);
    expect(eq(SBLineGetOffset(line), 0u));
    expect(eq(SBLineGetLength(line), 3u));
    expect(eq(SBLineRetain(line), line));
    SBLineRelease(line);
    // The locator retains the line it loads, so it outlives this release.
    // (Release a mirror locator only after it has loaded a line: in 3.0.0 its
    // finalizer releases the line unconditionally, and releasing NULL crashes.)
    SBMirrorLocatorRef mirrors = SBMirrorLocatorCreate();
    SBMirrorLocatorLoadLine(mirrors, line, text.data());
    SBLineRelease(line);
    expect(eq(SBMirrorLocatorRetain(mirrors), mirrors));
    SBMirrorLocatorRelease(mirrors);
    expect(!(SBMirrorLocatorMoveNext(mirrors)));  // "abc": nothing mirrored
    SBMirrorLocatorRelease(mirrors);
}};

namespace {

struct Counting {
    int blocks = 0;
    int finalized = 0;
};

}  // namespace

UTest api_custom_allocator{"custom allocator", tag{"api"}, [] {
    static Counting counting;
    SBAllocatorProtocol protocol{};
    protocol.allocateBlock = [](SBUInteger size, void* info) -> void* {
        ++static_cast<Counting*>(info)->blocks;
        return std::malloc(size);
    };
    protocol.reallocateBlock = [](void* p, SBUInteger size, void*) -> void* { return std::realloc(p, size); };
    protocol.deallocateBlock = [](void* p, void*) { std::free(p); };
    protocol.finalize = [](void* info) { ++static_cast<Counting*>(info)->finalized; };
    SBAllocatorRef allocator = SBAllocatorCreate(&protocol, &counting);
    expect(fatal(ne(allocator, nullptr)));
    SBAllocatorRef previous = SBAllocatorGetDefault();
    SBAllocatorSetDefault(allocator);
    {
        Laid laid(utf32(U"abc אבג"), 1);
        expect(eq(digits(laid.levels()), "2221111"));
    }
    expect(gt(counting.blocks, 0));
    SBAllocatorSetDefault(previous);
    expect(eq(SBAllocatorRetain(allocator), allocator));
    SBAllocatorRelease(allocator);
    SBAllocatorRelease(allocator);
    expect(eq(counting.finalized, 1));
}};
