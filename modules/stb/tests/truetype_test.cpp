// stb_truetype through the module, over a font the test builds in memory: two glyphs, `.notdef`
// (empty) and `A` (a square of 800 x 800 units at 100 .. 900, 1000 units to the em), so that no
// third-party font file is needed and every number below can be worked out by hand.
import std;
import mcpplibs.mwrap.stb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

using Bytes = std::vector<unsigned char>;

void u16(Bytes& b, unsigned v) {
    b.push_back(static_cast<unsigned char>(v >> 8));
    b.push_back(static_cast<unsigned char>(v));
}
void i16(Bytes& b, int v) { u16(b, static_cast<unsigned>(v) & 0xFFFFu); }
void u32(Bytes& b, std::uint32_t v) {
    u16(b, v >> 16);
    u16(b, v & 0xFFFFu);
}
void zeros(Bytes& b, std::size_t n) { b.insert(b.end(), n, 0); }

Bytes table_head() {
    Bytes t;
    u32(t, 0x00010000);  // version
    u32(t, 0);           // fontRevision
    u32(t, 0);           // checkSumAdjustment
    u32(t, 0x5F0F3CF5);  // magic
    u16(t, 0);           // flags
    u16(t, 1000);        // unitsPerEm
    zeros(t, 16);        // created, modified
    i16(t, 100);         // xMin
    i16(t, 0);           // yMin
    i16(t, 900);         // xMax
    i16(t, 800);         // yMax
    u16(t, 0);           // macStyle
    u16(t, 8);           // lowestRecPPEM
    i16(t, 2);           // fontDirectionHint
    i16(t, 1);           // indexToLocFormat: 32-bit offsets
    i16(t, 0);           // glyphDataFormat
    return t;
}

Bytes table_hhea() {
    Bytes t;
    u32(t, 0x00010000);
    i16(t, 800);   // ascender
    i16(t, -200);  // descender
    i16(t, 90);    // lineGap
    u16(t, 1000);  // advanceWidthMax
    zeros(t, 22);  // minLSB .. metricDataFormat
    u16(t, 2);     // numberOfHMetrics
    return t;
}

Bytes table_maxp() {
    Bytes t;
    u32(t, 0x00010000);
    u16(t, 2);  // numGlyphs
    zeros(t, 26);
    return t;
}

Bytes table_hmtx() {
    Bytes t;
    u16(t, 1000), i16(t, 0);    // .notdef
    u16(t, 1000), i16(t, 100);  // A
    return t;
}

// Format 6 (a trimmed table): the code point 'A' is glyph 1.
Bytes table_cmap() {
    Bytes t;
    u16(t, 0);   // version
    u16(t, 1);   // one encoding record
    u16(t, 3);   // Microsoft
    u16(t, 1);   // Unicode BMP
    u32(t, 12);  // the subtable follows
    u16(t, 6);   // format
    u16(t, 12);  // length
    u16(t, 0);   // language
    u16(t, 'A'); // firstCode
    u16(t, 1);   // entryCount
    u16(t, 1);   // glyphIdArray[0]
    return t;
}

// One contour, clockwise: (100,0) (100,800) (900,800) (900,0), every point on the curve.
Bytes glyph_a() {
    Bytes t;
    i16(t, 1);
    i16(t, 100), i16(t, 0), i16(t, 900), i16(t, 800);
    u16(t, 3);  // endPtsOfContours
    u16(t, 0);  // instructionLength
    for (int i = 0; i < 4; ++i) t.push_back(0x01);  // on curve, 16-bit deltas
    for (const int dx : {100, 0, 800, 0}) i16(t, dx);
    for (const int dy : {0, 800, 0, -800}) i16(t, dy);
    while (t.size() % 4 != 0) t.push_back(0);
    return t;
}

Bytes build_font() {
    const auto glyf = glyph_a();
    Bytes loca;
    u32(loca, 0);
    u32(loca, 0);  // .notdef is empty
    u32(loca, static_cast<std::uint32_t>(glyf.size()));
    struct Table {
        const char* tag;
        Bytes data;
    };
    const std::vector<Table> tables = {{"cmap", table_cmap()}, {"glyf", glyf}, {"head", table_head()}, {"hhea", table_hhea()},
                                       {"hmtx", table_hmtx()}, {"loca", loca}, {"maxp", table_maxp()}};
    Bytes font;
    u32(font, 0x00010000);
    u16(font, static_cast<unsigned>(tables.size()));
    u16(font, 64), u16(font, 2), u16(font, 48);  // searchRange, entrySelector, rangeShift
    std::size_t offset = 12 + 16 * tables.size();
    for (const auto& t : tables) {
        font.insert(font.end(), t.tag, t.tag + 4);
        u32(font, 0);  // checksum: not read
        u32(font, static_cast<std::uint32_t>(offset));
        u32(font, static_cast<std::uint32_t>(t.data.size()));
        offset += (t.data.size() + 3) & ~std::size_t{3};
    }
    for (const auto& t : tables) {
        font.insert(font.end(), t.data.begin(), t.data.end());
        while (font.size() % 4 != 0) font.push_back(0);
    }
    return font;
}

struct Font {
    Bytes data = build_font();
    stbtt_fontinfo info{};
    Font() { stbtt_InitFont(&info, data.data(), stbtt_GetFontOffsetForIndex(data.data(), 0)); }
};

}  // namespace

UTest font_is_read{"a font is recognised, and its code points and metrics are read", tag{"truetype"}, [] {
    Font font;
    expect(eq(stbtt_GetFontOffsetForIndex(font.data.data(), 0), 0));
    expect(eq(stbtt_GetFontOffsetForIndex(font.data.data(), 1), -1));
    expect(eq(stbtt_GetNumberOfFonts(font.data.data()), 1));
    expect(fatal(ne(stbtt_InitFont(&font.info, font.data.data(), 0), 0)));
    expect(eq(font.info.numGlyphs, 2));
    expect(eq(stbtt_FindGlyphIndex(&font.info, 'A'), 1));
    expect(eq(stbtt_FindGlyphIndex(&font.info, 'B'), 0));
    int ascent = 0, descent = 0, line_gap = 0;
    stbtt_GetFontVMetrics(&font.info, &ascent, &descent, &line_gap);
    expect(eq(ascent, 800));
    expect(eq(descent, -200));
    expect(eq(line_gap, 90));
    int advance = 0, bearing = 0;
    stbtt_GetCodepointHMetrics(&font.info, 'A', &advance, &bearing);
    expect(eq(advance, 1000));
    expect(eq(bearing, 100));
    expect(ne(stbtt_IsGlyphEmpty(&font.info, 0), 0));
    expect(eq(stbtt_IsGlyphEmpty(&font.info, 1), 0));
    expect(eq(stbtt_GetCodepointKernAdvance(&font.info, 'A', 'A'), 0));
}};

UTest font_is_refused{"bytes that are no font are not taken for one", tag{"truetype"}, [] {
    // The signature is checked by these two; stbtt_InitFont itself does not validate a table directory
    // (upstream: stb_truetype is for fonts you trust), so it is not called on junk.
    const Bytes junk(256, 0x41);
    expect(eq(stbtt_GetNumberOfFonts(junk.data()), 0));
    expect(eq(stbtt_GetFontOffsetForIndex(junk.data(), 0), -1));
}};

UTest scales{"a pixel height and an em size become the same kind of scale", tag{"truetype"}, [] {
    Font font;
    // ascent - descent = 1000 units: 20 pixels of height is 0.02 pixels to the unit, as 20 pixels to the em is.
    expect(near(stbtt_ScaleForPixelHeight(&font.info, 20.0f), 0.02f, 1e-6f));
    expect(near(stbtt_ScaleForMappingEmToPixels(&font.info, 20.0f), 0.02f, 1e-6f));
    expect(near(stbtt_ScaleForPixelHeight(&font.info, 40.0f), 0.04f, 1e-6f));
}};

UTest glyph_box_and_shape{"a glyph has the box and the outline the font gives it", tag{"truetype"}, [] {
    Font font;
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    stbtt_GetCodepointBox(&font.info, 'A', &x0, &y0, &x1, &y1);
    expect(eq(x0, 100));
    expect(eq(y0, 0));
    expect(eq(x1, 900));
    expect(eq(y1, 800));
    stbtt_vertex* vertices = nullptr;
    const int count = stbtt_GetGlyphShape(&font.info, 1, &vertices);
    expect(fatal(eq(count, 5)));  // a move, the sides, and the closing line
    expect(eq(vertices[0].type, static_cast<unsigned char>(STBTT_vmove)));
    for (int i = 1; i < count; ++i) expect(eq(vertices[i].type, static_cast<unsigned char>(STBTT_vline)));
    expect(eq(vertices[0].x, 100));
    expect(eq(vertices[0].y, 0));
    expect(eq(vertices[2].x, 900));
    expect(eq(vertices[2].y, 800));
    stbtt_FreeShape(&font.info, vertices);
}};

UTest glyph_is_rasterised{"a glyph is rasterised into a bitmap that is the square, solid", tag{"truetype"}, [] {
    Font font;
    const float scale = stbtt_ScaleForMappingEmToPixels(&font.info, 20.0f);
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    stbtt_GetCodepointBitmapBox(&font.info, 'A', scale, scale, &x0, &y0, &x1, &y1);
    // 100 .. 900 units across, 0 .. 800 up (y grows downward in the bitmap): 2 .. 18 and -16 .. 0 pixels.
    expect(eq(x0, 2));
    expect(eq(x1, 18));
    expect(eq(y0, -16));
    expect(eq(y1, 0));
    int w = 0, h = 0, xoff = 0, yoff = 0;
    unsigned char* bitmap = stbtt_GetCodepointBitmap(&font.info, scale, scale, 'A', &w, &h, &xoff, &yoff);
    expect(fatal(ne(bitmap, nullptr)));
    expect(eq(w, 16));
    expect(eq(h, 16));
    expect(eq(xoff, 2));
    expect(eq(yoff, -16));
    expect(std::all_of(bitmap, bitmap + w * h, [](unsigned char c) { return c == 255; }));
    stbtt_FreeBitmap(bitmap, nullptr);
    // A glyph with no outline has no bitmap.
    int ew = -1, eh = -1;
    unsigned char* none = stbtt_GetGlyphBitmap(&font.info, scale, scale, 0, &ew, &eh, nullptr, nullptr);
    expect(eq(ew, 0));
    expect(eq(eh, 0));
    expect(eq(none, nullptr));
}};

UTest glyph_into_a_buffer{"a glyph is drawn into a buffer of the caller's with a stride", tag{"truetype"}, [] {
    Font font;
    const float scale = stbtt_ScaleForMappingEmToPixels(&font.info, 20.0f);
    constexpr int stride = 24, rows = 20;
    std::vector<unsigned char> buffer(stride * rows, 0);
    stbtt_MakeGlyphBitmap(&font.info, buffer.data() + 2 * stride + 3, 16, 16, stride, scale, scale, 1);
    // Inside the square, solid; the margin the caller left, untouched.
    expect(eq(buffer[2 * stride + 3], static_cast<unsigned char>(255)));
    expect(eq(buffer[17 * stride + 18], static_cast<unsigned char>(255)));
    expect(eq(buffer[0], static_cast<unsigned char>(0)));
    expect(eq(buffer[2 * stride + 2], static_cast<unsigned char>(0)));
    expect(eq(buffer[18 * stride + 3], static_cast<unsigned char>(0)));
}};
