// Glyphs through import mcpplibs.mwrap.freetype: loading and rendering in
// every mode, outlines (decomposition, boxes, transforms, emboldening,
// rasterisation into spans), glyph objects, the stroker, bitmap conversion
// and blending, synthesis, colour glyphs (COLR v0 layers, the COLR v1 paint
// graph, CPAL palettes), OT-SVG through renderer hooks, the cache
// subsystem, fixed-point and trigonometric arithmetic, lists.

import std;
import mcpplibs.mwrap.freetype;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

using namespace mcpplibs::mwrap::freetype::macros;

namespace {

std::filesystem::path data(std::string_view name) {
    return std::filesystem::path(std::source_location::current().file_name()).parent_path() / "data" / name;
}

std::vector<FT_Byte> bytes(std::string_view name) {
    std::ifstream in(data(name), std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

struct Library {
    FT_Library lib{};
    Library() { expect(eq(FT_Init_FreeType(&lib), FT_Err_Ok)); }
    ~Library() { FT_Done_FreeType(lib); }
};

struct Face {
    std::vector<FT_Byte> buffer;
    FT_Face face{};
    Face(FT_Library lib, std::string_view name) : buffer(bytes(name)) {
        expect(eq(FT_New_Memory_Face(lib, buffer.data(), static_cast<FT_Long>(buffer.size()), 0, &face), FT_Err_Ok))
            << name;
    }
    ~Face() {
        if (face)
            FT_Done_Face(face);
    }
    FT_Face operator->() const { return face; }
};

// The test font's glyph order (tools/make_test_fonts.py).
constexpr FT_UInt gid_A = 2, gid_o = 4, gid_heart = 5, gid_heart_inner = 6, gid_star = 7, gid_svgsquare = 10;

struct Segments {
    int move = 0, line = 0, conic = 0, cubic = 0;
};

Segments decompose(const FT_Outline& outline) {
    FT_Outline_Funcs funcs{};
    funcs.move_to = [](const FT_Vector*, void* u) { return ++static_cast<Segments*>(u)->move, 0; };
    funcs.line_to = [](const FT_Vector*, void* u) { return ++static_cast<Segments*>(u)->line, 0; };
    funcs.conic_to = [](const FT_Vector*, const FT_Vector*, void* u) { return ++static_cast<Segments*>(u)->conic, 0; };
    funcs.cubic_to = [](const FT_Vector*, const FT_Vector*, const FT_Vector*, void* u) {
        return ++static_cast<Segments*>(u)->cubic, 0;
    };
    Segments s;
    expect(eq(FT_Outline_Decompose(const_cast<FT_Outline*>(&outline), &funcs, &s), FT_Err_Ok));
    return s;
}

// A square outline, (x, y) to (x + side, y + side) in 26.6, counter-clockwise.
struct Square {
    FT_Vector points[4];
    unsigned char tags[4] = {FT_CURVE_TAG_ON, FT_CURVE_TAG_ON, FT_CURVE_TAG_ON, FT_CURVE_TAG_ON};
    unsigned short contours[1] = {3};
    FT_Outline outline{};
    Square(FT_Pos x, FT_Pos y, FT_Pos side) : points{{x, y}, {x + side, y}, {x + side, y + side}, {x, y + side}} {
        outline.n_contours = 1;
        outline.n_points = 4;
        outline.points = points;
        outline.tags = tags;
        outline.contours = contours;
        outline.flags = FT_OUTLINE_NONE;
    }
};

std::uint64_t coverage_sum(const FT_Bitmap& bitmap) {
    std::uint64_t sum = 0;
    for (unsigned r = 0; r < bitmap.rows; ++r)
        for (unsigned c = 0; c < bitmap.width; ++c)
            sum += bitmap.buffer[r * bitmap.pitch + c];
    return sum;
}

}  // namespace

UTest render_every_mode{"every mode", tag{"render"}, [] {
    Library l;
    Face jb(l.lib, "JetBrainsMono.ttf");
    expect(fatal(eq(FT_Set_Pixel_Sizes(jb.face, 0, 32), FT_Err_Ok)));
    FT_GlyphSlot slot = jb->glyph;

    expect(fatal(eq(FT_Load_Char(jb.face, 'A', FT_LOAD_RENDER), FT_Err_Ok)));
    expect(eq(slot->format, FT_GLYPH_FORMAT_BITMAP));
    expect(eq(slot->bitmap.pixel_mode, FT_PIXEL_MODE_GRAY));
    expect(eq(slot->bitmap.num_grays, 256));
    expect(gt(slot->bitmap.width, 10u));
    expect(gt(slot->bitmap.rows, 15u));
    expect(gt(coverage_sum(slot->bitmap), 0u));
    expect(eq(slot->advance.x % 64, 0));  // hinted: whole pixels
    expect(near(slot->linearHoriAdvance, 19.2 * 65536, 8));  // 600 units at 32 px, unhinted, 16.16

    expect(fatal(eq(FT_Load_Char(jb.face, 'A', FT_LOAD_RENDER | FT_LOAD_TARGET_MONO), FT_Err_Ok)));
    expect(eq(slot->bitmap.pixel_mode, FT_PIXEL_MODE_MONO));
    expect(eq(FT_LOAD_TARGET_MODE(FT_LOAD_TARGET_MONO), FT_RENDER_MODE_MONO));

    expect(fatal(eq(FT_Load_Char(jb.face, 'A', FT_LOAD_TARGET_LIGHT), FT_Err_Ok)));
    expect(eq(slot->format, FT_GLYPH_FORMAT_OUTLINE));
    expect(fatal(eq(FT_Render_Glyph(slot, FT_RENDER_MODE_LIGHT), FT_Err_Ok)));
    expect(eq(slot->bitmap.pixel_mode, FT_PIXEL_MODE_GRAY));

    // Subpixel rendering is the Harmony kind here (upstream's default
    // ftoption.h): a geometry, not a filter.
    expect(eq(FT_Library_SetLcdFilter(l.lib, FT_LCD_FILTER_DEFAULT), FT_Err_Unimplemented_Feature));
    unsigned char weights[FT_LCD_FILTER_FIVE_TAPS] = {0x08, 0x4D, 0x56, 0x4D, 0x08};
    expect(eq(FT_Library_SetLcdFilterWeights(l.lib, weights), FT_Err_Unimplemented_Feature));
    FT_Vector geometry[3] = {{-21, 0}, {0, 0}, {21, 0}};
    expect(eq(FT_Library_SetLcdGeometry(l.lib, geometry), FT_Err_Ok));
    expect(fatal(eq(FT_Load_Char(jb.face, 'A', FT_LOAD_TARGET_LCD), FT_Err_Ok)));
    expect(fatal(eq(FT_Render_Glyph(slot, FT_RENDER_MODE_LCD), FT_Err_Ok)));
    expect(eq(slot->bitmap.pixel_mode, FT_PIXEL_MODE_LCD));
    expect(eq(slot->bitmap.width % 3, 0u));
    expect(fatal(eq(FT_Load_Char(jb.face, 'A', FT_LOAD_TARGET_LCD_V), FT_Err_Ok)));
    expect(fatal(eq(FT_Render_Glyph(slot, FT_RENDER_MODE_LCD_V), FT_Err_Ok)));
    expect(eq(slot->bitmap.pixel_mode, FT_PIXEL_MODE_LCD_V));
    expect(eq(slot->bitmap.rows % 3, 0u));

    // Signed distance fields.
    expect(fatal(eq(FT_Load_Char(jb.face, 'o', FT_LOAD_DEFAULT), FT_Err_Ok)));
    expect(fatal(eq(FT_Render_Glyph(slot, FT_RENDER_MODE_SDF), FT_Err_Ok)));
    expect(eq(slot->bitmap.pixel_mode, FT_PIXEL_MODE_GRAY));
    expect(gt(slot->bitmap.width, 0u));

    // Unhinted, unscaled, no bitmap: font units in the outline.
    expect(fatal(eq(FT_Load_Char(jb.face, 'A', FT_LOAD_NO_SCALE | FT_LOAD_NO_HINTING | FT_LOAD_NO_BITMAP), FT_Err_Ok)));
    expect(eq(slot->metrics.horiAdvance, 600));
    FT_BBox box{};
    FT_Outline_Get_CBox(&slot->outline, &box);
    expect(eq(box.xMin, 50));
    expect(eq(box.xMax, 550));
    expect(eq(box.yMax, 730));

    // A composite glyph, unexpanded: its subglyphs.
    expect(fatal(eq(FT_Load_Char(jb.face, 0xC1, FT_LOAD_NO_SCALE | FT_LOAD_NO_RECURSE), FT_Err_Ok)));  // Á
    expect(eq(slot->format, FT_GLYPH_FORMAT_COMPOSITE));
    expect(fatal(eq(slot->num_subglyphs, 2u)));
    FT_Int index = 0, arg1 = 0, arg2 = 0;
    FT_UInt flags = 0;
    FT_Matrix transform{};
    expect(fatal(eq(FT_Get_SubGlyph_Info(slot, 0, &index, &flags, &arg1, &arg2, &transform), FT_Err_Ok)));
    expect(eq(static_cast<FT_UInt>(index), FT_Get_Char_Index(jb.face, 'A')));
    expect(ne(flags & FT_SUBGLYPH_FLAG_ARGS_ARE_XY_VALUES, 0u));
    expect(eq(transform.xx, 0x10000));
    expect(eq(FT_Get_SubGlyph_Info(slot, 2, &index, &flags, &arg1, &arg2, &transform), FT_Err_Invalid_Argument));

    // Bytecode hinting goes through the TrueType interpreter: a debug hook
    // sees every program run (here instead of running it).
    static int runs = 0;
    runs = 0;
    FT_Set_Debug_Hook(l.lib, FT_DEBUG_HOOK_TRUETYPE, [](void*) -> FT_Error { return ++runs, 0; });
    Face hooked(l.lib, "JetBrainsMono.ttf");
    FT_Set_Pixel_Sizes(hooked.face, 0, 15);
    FT_Load_Char(hooked.face, 'a', FT_LOAD_DEFAULT);
    expect(gt(runs, 0));
    FT_Set_Debug_Hook(l.lib, FT_DEBUG_HOOK_TRUETYPE, nullptr);
}};

UTest outline_decompose_and_measure{"decompose and measure", tag{"outline"}, [] {
    Library l;
    Face ttf(l.lib, "mwrap-test.ttf"), cff(l.lib, "mwrap-test.otf");
    expect(fatal(eq(FT_Load_Glyph(ttf.face, gid_A, FT_LOAD_NO_SCALE), FT_Err_Ok)));
    const FT_Outline& a = ttf->glyph->outline;
    expect(eq(a.n_contours, 1));
    expect(eq(a.n_points, 7));
    expect(eq(FT_Outline_Check(const_cast<FT_Outline*>(&a)), FT_Err_Ok));
    Segments s = decompose(a);
    expect(eq(s.move, 1));
    expect(eq(s.line, 7));  // six edges and the closing one
    FT_BBox box{};
    FT_Outline_Get_CBox(&a, &box);
    expect(eq(std::tuple(box.xMin, box.yMin, box.xMax, box.yMax), std::tuple(0, 0, 600, 700)));
    expect(eq(FT_Outline_Get_BBox(const_cast<FT_Outline*>(&a), &box), FT_Err_Ok));
    expect(eq(std::tuple(box.xMin, box.yMin, box.xMax, box.yMax), std::tuple(0, 0, 600, 700)));
    for (int i = 0; i < a.n_points; ++i)
        expect(eq(FT_CURVE_TAG(a.tags[i]), FT_CURVE_TAG_ON));

    expect(fatal(eq(FT_Load_Glyph(ttf.face, gid_o, FT_LOAD_NO_SCALE), FT_Err_Ok)));
    s = decompose(ttf->glyph->outline);
    expect(eq(s.conic, 4));  // TrueType: quadratic arcs
    expect(eq(s.cubic, 0));
    // The arcs' extremes are on-curve points: the exact box.
    expect(eq(FT_Outline_Get_BBox(&ttf->glyph->outline, &box), FT_Err_Ok));
    expect(eq(std::tuple(box.xMin, box.yMin, box.xMax, box.yMax), std::tuple(50, 0, 550, 500)));

    expect(fatal(eq(FT_Load_Glyph(cff.face, gid_o, FT_LOAD_NO_SCALE), FT_Err_Ok)));
    s = decompose(cff->glyph->outline);
    expect(eq(s.cubic, 4));  // CFF: cubic arcs
    expect(eq(s.conic, 0));

    // The orientation of TrueType contours, reversed.
    Face jb(l.lib, "JetBrainsMono.ttf");
    expect(fatal(eq(FT_Load_Char(jb.face, 'o', FT_LOAD_NO_SCALE), FT_Err_Ok)));
    expect(eq(FT_Outline_Get_Orientation(&jb->glyph->outline), FT_ORIENTATION_TRUETYPE));
    FT_Outline_Reverse(&jb->glyph->outline);
    expect(eq(FT_Outline_Get_Orientation(&jb->glyph->outline), FT_ORIENTATION_POSTSCRIPT));
    expect(eq(FT_Outline_GetInsideBorder(&jb->glyph->outline), FT_STROKER_BORDER_LEFT));
    expect(eq(FT_Outline_GetOutsideBorder(&jb->glyph->outline), FT_STROKER_BORDER_RIGHT));
}};

UTest outline_transform_embolden_and_rasterise{"transform embolden and rasterise", tag{"outline"}, [] {
    Library l;
    Square square(0, 0, 10 * 64);
    FT_Outline outline{};
    expect(fatal(eq(FT_Outline_New(l.lib, 4, 1, &outline), FT_Err_Ok)));
    expect(fatal(eq(FT_Outline_Copy(&square.outline, &outline), FT_Err_Ok)));
    expect(eq(FT_Outline_Get_Orientation(&outline), FT_ORIENTATION_POSTSCRIPT));

    FT_Outline_Translate(&outline, 64, 128);
    FT_BBox box{};
    FT_Outline_Get_CBox(&outline, &box);
    expect(eq(std::tuple(box.xMin, box.yMin, box.xMax, box.yMax), std::tuple(64, 128, 704, 768)));
    FT_Matrix twice{0x20000, 0, 0, 0x20000};
    FT_Outline_Transform(&outline, &twice);
    FT_Outline_Get_CBox(&outline, &box);
    expect(eq(std::tuple(box.xMin, box.yMin, box.xMax, box.yMax), std::tuple(128, 256, 1408, 1536)));
    // Emboldening keeps the left and bottom edges and grows the outline by
    // the strength to the right and up.
    expect(fatal(eq(FT_Outline_Embolden(&outline, 64), FT_Err_Ok)));
    FT_Outline_Get_CBox(&outline, &box);
    expect(eq(std::tuple(box.xMin, box.yMin, box.xMax, box.yMax), std::tuple(128, 256, 1472, 1600)));
    expect(fatal(eq(FT_Outline_EmboldenXY(&outline, 64, 0), FT_Err_Ok)));
    FT_Outline_Get_CBox(&outline, &box);
    expect(eq(std::tuple(box.xMin, box.yMin, box.xMax, box.yMax), std::tuple(128, 256, 1536, 1600)));
    expect(eq(FT_Outline_Done(l.lib, &outline), FT_Err_Ok));

    // Into a caller's bitmap: a whole-pixel square covers 100 pixels fully.
    Square px(64, 64, 10 * 64);
    std::vector<unsigned char> buffer(16 * 16);
    FT_Bitmap target{};
    target.rows = target.width = 16;
    target.pitch = 16;
    target.buffer = buffer.data();
    target.num_grays = 256;
    target.pixel_mode = FT_PIXEL_MODE_GRAY;
    expect(fatal(eq(FT_Outline_Get_Bitmap(l.lib, &px.outline, &target), FT_Err_Ok)));
    expect(eq(coverage_sum(target), 100u * 255u));
    expect(eq(buffer[15 * 16 + 1], 0));  // row 0 is the top: y in [15, 16) is outside
    expect(eq(buffer[14 * 16 + 1], 255));

    // Direct rendering into spans, with a half-pixel offset: the same area.
    Square half(32, 64, 10 * 64);
    struct Total {
        std::uint64_t area = 0;
        int calls = 0;
    } total;
    FT_Raster_Params params{};
    params.source = &half.outline;
    params.flags = FT_RASTER_FLAG_AA | FT_RASTER_FLAG_DIRECT | FT_RASTER_FLAG_CLIP;
    params.gray_spans = [](int, int count, const FT_Span* spans, void* user) {
        auto* t = static_cast<Total*>(user);
        ++t->calls;
        for (int i = 0; i < count; ++i)
            t->area += static_cast<std::uint64_t>(spans[i].len) * spans[i].coverage;
    };
    params.user = &total;
    params.clip_box = {0, 0, 32, 32};
    expect(fatal(eq(FT_Outline_Render(l.lib, &half.outline, &params), FT_Err_Ok)));
    expect(ge(total.calls, 10));
    // 100 px², the two half-covered columns at about half coverage.
    expect(near(static_cast<double>(total.area), 100.0 * 255.0, 10.0 * 2.0));
}};

UTest glyph_objects_transforms_and_stroking{"objects transforms and stroking", tag{"glyph"}, [] {
    Library l;
    Face t(l.lib, "mwrap-test.ttf");
    expect(fatal(eq(FT_Set_Pixel_Sizes(t.face, 0, 50), FT_Err_Ok)));  // 1 unit = 0.05 px
    expect(fatal(eq(FT_Load_Glyph(t.face, gid_A, FT_LOAD_NO_HINTING), FT_Err_Ok)));
    FT_Glyph glyph{};
    expect(fatal(eq(FT_Get_Glyph(t->glyph, &glyph), FT_Err_Ok)));
    expect(eq(glyph->format, FT_GLYPH_FORMAT_OUTLINE));
    expect(eq(glyph->advance.x, 30 << 16));  // 600 units, 16.16
    FT_BBox box{};
    FT_Glyph_Get_CBox(glyph, FT_GLYPH_BBOX_UNSCALED, &box);
    expect(eq(std::tuple(box.xMin, box.yMin, box.xMax, box.yMax), std::tuple(0, 0, 30 * 64, 35 * 64)));
    FT_Glyph_Get_CBox(glyph, FT_GLYPH_BBOX_PIXELS, &box);
    expect(eq(std::tuple(box.xMin, box.yMin, box.xMax, box.yMax), std::tuple(0, 0, 30, 35)));
    FT_Glyph_Get_CBox(glyph, ft_glyph_bbox_gridfit, &box);
    expect(eq(box.xMax, 30 * 64));

    FT_Glyph copy{};
    expect(fatal(eq(FT_Glyph_Copy(glyph, &copy), FT_Err_Ok)));
    FT_Matrix flip{-0x10000, 0, 0, 0x10000};
    FT_Vector shift{30 * 64, 0};
    expect(fatal(eq(FT_Glyph_Transform(copy, &flip, &shift), FT_Err_Ok)));
    FT_Glyph_Get_CBox(copy, FT_GLYPH_BBOX_UNSCALED, &box);
    expect(eq(std::tuple(box.xMin, box.xMax), std::tuple(0, 30 * 64)));  // mirrored in place

    // Stroked: the outline grows by the radius on every side.
    FT_Stroker stroker{};
    expect(fatal(eq(FT_Stroker_New(l.lib, &stroker), FT_Err_Ok)));
    FT_Stroker_Set(stroker, 2 * 64, FT_STROKER_LINECAP_ROUND, FT_STROKER_LINEJOIN_ROUND, 0);
    FT_Glyph stroked = glyph;
    expect(fatal(eq(FT_Glyph_Copy(glyph, &stroked), FT_Err_Ok)));
    expect(fatal(eq(FT_Glyph_Stroke(&stroked, stroker, 1), FT_Err_Ok)));
    FT_Glyph_Get_CBox(stroked, FT_GLYPH_BBOX_UNSCALED, &box);
    expect(le(box.xMin, -2 * 64 + 8));
    expect(ge(box.yMax, 37 * 64 - 8));
    FT_Glyph outer{};
    expect(fatal(eq(FT_Glyph_Copy(glyph, &outer), FT_Err_Ok)));
    expect(fatal(eq(FT_Glyph_StrokeBorder(&outer, stroker, 0, 1), FT_Err_Ok)));
    FT_Glyph_Get_CBox(outer, FT_GLYPH_BBOX_UNSCALED, &box);
    expect(le(box.xMin, -2 * 64 + 8));

    // To a bitmap glyph, replacing the outline glyph.
    FT_Vector origin{0, 0};
    expect(fatal(eq(FT_Glyph_To_Bitmap(&copy, FT_RENDER_MODE_NORMAL, &origin, 1), FT_Err_Ok)));
    expect(eq(copy->format, FT_GLYPH_FORMAT_BITMAP));
    auto* bitmap = reinterpret_cast<FT_BitmapGlyph>(copy);
    expect(eq(bitmap->bitmap.width, 30u));
    expect(eq(bitmap->bitmap.rows, 35u));
    expect(eq(bitmap->top, 35));

    FT_Glyph empty{};
    expect(fatal(eq(FT_New_Glyph(l.lib, FT_GLYPH_FORMAT_OUTLINE, &empty), FT_Err_Ok)));
    expect(eq(reinterpret_cast<FT_OutlineGlyph>(empty)->outline.n_points, 0));
    for (FT_Glyph g : {glyph, copy, stroked, outer, empty})
        FT_Done_Glyph(g);
    FT_Stroker_Done(stroker);
}};

UTest stroker_paths_borders_and_export{"paths borders and export", tag{"stroker"}, [] {
    Library l;
    FT_Stroker stroker{};
    expect(fatal(eq(FT_Stroker_New(l.lib, &stroker), FT_Err_Ok)));
    FT_Stroker_Set(stroker, 32, FT_STROKER_LINECAP_BUTT, FT_STROKER_LINEJOIN_MITER_FIXED, 4 << 16);

    // An open path: a line, a conic and a cubic.
    FT_Vector p0{0, 0}, p1{640, 0}, c{960, 320}, p2{640, 640}, c1{320, 960}, c2{0, 960}, p3{0, 640};
    expect(fatal(eq(FT_Stroker_BeginSubPath(stroker, &p0, 1), FT_Err_Ok)));
    expect(fatal(eq(FT_Stroker_LineTo(stroker, &p1), FT_Err_Ok)));
    expect(fatal(eq(FT_Stroker_ConicTo(stroker, &c, &p2), FT_Err_Ok)));
    expect(fatal(eq(FT_Stroker_CubicTo(stroker, &c1, &c2, &p3), FT_Err_Ok)));
    expect(fatal(eq(FT_Stroker_EndSubPath(stroker), FT_Err_Ok)));
    FT_UInt points = 0, contours = 0;
    expect(fatal(eq(FT_Stroker_GetCounts(stroker, &points, &contours), FT_Err_Ok)));
    expect(eq(contours, 1u));  // an open path strokes into one closed contour
    FT_Outline outline{};
    expect(fatal(eq(FT_Outline_New(l.lib, points, contours, &outline), FT_Err_Ok)));
    outline.n_points = outline.n_contours = 0;
    FT_Stroker_Export(stroker, &outline);
    expect(eq(static_cast<FT_UInt>(outline.n_points), points));
    expect(eq(FT_Outline_Check(&outline), FT_Err_Ok));
    FT_BBox box{};
    FT_Outline_Get_CBox(&outline, &box);
    expect(eq(box.yMin, -32));  // the bottom edge, half the width below
    FT_Outline_Done(l.lib, &outline);

    // A closed outline: both borders.
    FT_Stroker_Rewind(stroker);
    Square square(0, 0, 640);
    expect(fatal(eq(FT_Stroker_ParseOutline(stroker, &square.outline, 0), FT_Err_Ok)));
    for (FT_StrokerBorder border : {FT_STROKER_BORDER_LEFT, FT_STROKER_BORDER_RIGHT}) {
        expect(fatal(eq(FT_Stroker_GetBorderCounts(stroker, border, &points, &contours), FT_Err_Ok)));
        expect(eq(contours, 1u));
        expect(fatal(eq(FT_Outline_New(l.lib, points, contours, &outline), FT_Err_Ok)));
        outline.n_points = outline.n_contours = 0;
        FT_Stroker_ExportBorder(stroker, border, &outline);
        FT_Outline_Get_CBox(&outline, &box);
        // Counter-clockwise: the left border is the inside one.
        if (border == FT_STROKER_BORDER_LEFT)
            expect(eq(std::tuple(box.xMin, box.xMax), std::tuple(32, 608)));
        else
            expect(eq(std::tuple(box.xMin, box.xMax), std::tuple(-32, 672)));
        FT_Outline_Done(l.lib, &outline);
    }
    FT_Stroker_Done(stroker);
}};

UTest bitmap_convert_copy_embolden_blend{"convert copy embolden blend", tag{"bitmap"}, [] {
    Library l;
    Face t(l.lib, "mwrap-test.ttf");
    expect(fatal(eq(FT_Set_Pixel_Sizes(t.face, 0, 20), FT_Err_Ok)));
    expect(fatal(eq(FT_Load_Glyph(t.face, gid_A, FT_LOAD_RENDER | FT_LOAD_TARGET_MONO | FT_LOAD_MONOCHROME), FT_Err_Ok)));
    const FT_Bitmap& mono = t->glyph->bitmap;
    expect(fatal(eq(mono.pixel_mode, FT_PIXEL_MODE_MONO)));

    FT_Bitmap gray;
    FT_Bitmap_Init(&gray);
    expect(fatal(eq(FT_Bitmap_Convert(l.lib, &mono, &gray, 4), FT_Err_Ok)));
    expect(eq(gray.pixel_mode, FT_PIXEL_MODE_GRAY));
    expect(eq(gray.num_grays, 2));
    expect(eq(gray.width, mono.width));
    expect(eq(gray.pitch % 4, 0));
    std::uint64_t ones = 0;
    for (unsigned r = 0; r < mono.rows; ++r)
        for (unsigned x = 0; x < mono.width; ++x) {
            bool bit = mono.buffer[r * mono.pitch + x / 8] & (0x80 >> (x % 8));
            expect(eq(gray.buffer[r * gray.pitch + x], bit ? 1 : 0));
            ones += bit;
        }
    expect(gt(ones, 0u));

    FT_Bitmap copy;
    FT_Bitmap_Init(&copy);
    expect(fatal(eq(FT_Bitmap_Copy(l.lib, &gray, &copy), FT_Err_Ok)));
    expect(eq(coverage_sum(copy), coverage_sum(gray)));
    expect(fatal(eq(FT_Bitmap_Embolden(l.lib, &copy, 64, 64), FT_Err_Ok)));
    expect(eq(copy.width, gray.width + 1));
    expect(eq(copy.rows, gray.rows + 1));

    // Blend the coverage into a BGRA canvas in a colour.
    for (unsigned i = 0; i < gray.rows * static_cast<unsigned>(gray.pitch); ++i)
        gray.buffer[i] = gray.buffer[i] ? 255 : 0;
    gray.num_grays = 256;
    FT_Bitmap canvas;
    FT_Bitmap_Init(&canvas);
    FT_Vector at{0, 0};
    expect(fatal(eq(FT_Bitmap_Blend(l.lib, &gray, {0, 0}, &canvas, &at, FT_Color{0, 0, 255, 255}), FT_Err_Ok)));
    expect(eq(canvas.pixel_mode, FT_PIXEL_MODE_BGRA));
    std::uint64_t red = 0;
    for (unsigned r = 0; r < canvas.rows; ++r)
        for (unsigned x = 0; x < canvas.width; ++x) {
            const unsigned char* p = canvas.buffer + r * canvas.pitch + 4 * x;
            if (p[3] == 255) {
                expect(eq(std::tuple(p[0], p[1], p[2]), std::tuple(0, 0, 255)));
                ++red;
            }
        }
    expect(eq(red, ones));
    for (FT_Bitmap* b : {&gray, &copy, &canvas})
        expect(eq(FT_Bitmap_Done(l.lib, b), FT_Err_Ok));
}};

UTest synthesis_embolden_and_oblique{"embolden and oblique", tag{"synthesis"}, [] {
    Library l;
    Face t(l.lib, "mwrap-test.ttf");
    expect(fatal(eq(FT_Set_Pixel_Sizes(t.face, 0, 40), FT_Err_Ok)));
    FT_BBox plain{}, box{};
    expect(fatal(eq(FT_Load_Glyph(t.face, gid_A, FT_LOAD_NO_HINTING), FT_Err_Ok)));
    FT_Outline_Get_CBox(&t->glyph->outline, &plain);
    FT_Pos advance = t->glyph->advance.x;
    FT_GlyphSlot_Embolden(t->glyph);
    FT_Outline_Get_CBox(&t->glyph->outline, &box);
    expect(gt(box.xMax - box.xMin, plain.xMax - plain.xMin));
    expect(gt(t->glyph->advance.x, advance));

    // Oblique: the shear x += y × 0x0366A (about 12°), every point; Slant
    // takes both factors (y -= x × yslant).
    expect(fatal(eq(FT_Load_Glyph(t.face, gid_A, FT_LOAD_NO_HINTING), FT_Err_Ok)));
    const std::vector<FT_Vector> points(t->glyph->outline.points, t->glyph->outline.points + t->glyph->outline.n_points);
    FT_GlyphSlot_Oblique(t->glyph);
    for (std::size_t i = 0; i < points.size(); ++i) {
        expect(eq(t->glyph->outline.points[i].x, points[i].x + FT_MulFix(points[i].y, 0x0366A))) << i;
        expect(eq(t->glyph->outline.points[i].y, points[i].y)) << i;
    }
    expect(fatal(eq(FT_Load_Glyph(t.face, gid_A, FT_LOAD_NO_HINTING), FT_Err_Ok)));
    FT_GlyphSlot_Slant(t->glyph, 0x1000, 0x2000);
    for (std::size_t i = 0; i < points.size(); ++i) {
        expect(eq(t->glyph->outline.points[i].x, points[i].x + FT_MulFix(points[i].y, 0x1000))) << i;
        expect(eq(t->glyph->outline.points[i].y, points[i].y + FT_MulFix(points[i].x, -0x2000))) << i;
    }
    expect(fatal(eq(FT_Load_Glyph(t.face, gid_A, FT_LOAD_NO_HINTING), FT_Err_Ok)));
    FT_GlyphSlot_AdjustWeight(t->glyph, 0x0800, 0x0800);
    FT_Outline_Get_CBox(&t->glyph->outline, &box);
    expect(gt(box.xMax - box.xMin, plain.xMax - plain.xMin));

    expect(fatal(eq(FT_Load_Glyph(t.face, gid_A, FT_LOAD_RENDER), FT_Err_Ok)));
    expect(eq(FT_GlyphSlot_Own_Bitmap(t->glyph), FT_Err_Ok));
}};

UTest color_palettes_layers_and_paints{"palettes layers and paints", tag{"color"}, [] {
    Library l;
    Face t(l.lib, "mwrap-test.ttf");
    expect(fatal(eq(FT_Set_Pixel_Sizes(t.face, 0, 40), FT_Err_Ok)));
    FT_Palette_Data palettes{};
    expect(fatal(eq(FT_Palette_Data_Get(t.face, &palettes), FT_Err_Ok)));
    expect(eq(palettes.num_palettes, 2));
    expect(eq(palettes.num_palette_entries, 2));
    FT_Color* palette = nullptr;
    expect(fatal(eq(FT_Palette_Select(t.face, 1, &palette), FT_Err_Ok)));
    expect(fatal(ne(palette, nullptr)));
    // CPAL stores BGRA: #1A33CC, then #CCE6FF at half alpha.
    expect(eq(std::tuple(palette[0].red, palette[0].green, palette[0].blue, palette[0].alpha), std::tuple(0x1A, 0x33, 0xCC, 0xFF)));
    expect(eq(std::tuple(palette[1].red, palette[1].green, palette[1].blue, palette[1].alpha), std::tuple(0xCC, 0xE6, 0xFF, 0x80)));
    expect(eq(FT_Palette_Set_Foreground_Color(t.face, FT_Color{0, 0, 0, 255}), FT_Err_Ok));

    // COLR v0: the heart's two layers, each a glyph and a palette entry.
    FT_LayerIterator layers{};
    FT_UInt glyph = 0, color = 0;
    std::vector<std::pair<FT_UInt, FT_UInt>> seen;
    while (FT_Get_Color_Glyph_Layer(t.face, gid_heart, &glyph, &color, &layers))
        seen.emplace_back(glyph, color);
    expect(eq(seen, (std::vector<std::pair<FT_UInt, FT_UInt>>{{gid_heart, 0}, {gid_heart_inner, 1}})));
    expect(eq(layers.num_layers, 2u));
    // Rendered in colour: blended layers in BGRA.
    expect(fatal(eq(FT_Load_Glyph(t.face, gid_heart, FT_LOAD_COLOR | FT_LOAD_RENDER), FT_Err_Ok)));
    expect(eq(t->glyph->bitmap.pixel_mode, FT_PIXEL_MODE_BGRA));

    // COLR v1: the star is a layer list over a gradient and a solid fill.
    FT_OpaquePaint root{};
    expect(fatal(FT_Get_Color_Glyph_Paint(t.face, gid_star, FT_COLOR_NO_ROOT_TRANSFORM, &root)));
    FT_COLR_Paint paint{};
    expect(fatal(FT_Get_Paint(t.face, root, &paint)));
    expect(fatal(eq(paint.format, FT_COLR_PAINTFORMAT_COLR_LAYERS)));
    FT_LayerIterator it = paint.u.colr_layers.layer_iterator;
    expect(eq(it.num_layers, 2u));
    std::vector<FT_COLR_Paint> glyph_paints;
    FT_OpaquePaint layer{};
    while (FT_Get_Paint_Layers(t.face, &it, &layer)) {
        FT_COLR_Paint p{};
        expect(fatal(FT_Get_Paint(t.face, layer, &p)));
        glyph_paints.push_back(p);
    }
    expect(fatal(eq(glyph_paints.size(), 2u)));
    expect(eq(glyph_paints[0].format, FT_COLR_PAINTFORMAT_GLYPH));
    expect(eq(glyph_paints[0].u.glyph.glyphID, gid_star));
    FT_COLR_Paint gradient{};
    expect(fatal(FT_Get_Paint(t.face, glyph_paints[0].u.glyph.paint, &gradient)));
    expect(fatal(eq(gradient.format, FT_COLR_PAINTFORMAT_LINEAR_GRADIENT)));
    expect(eq(gradient.u.linear_gradient.colorline.extend, FT_COLR_PAINT_EXTEND_PAD));
    expect(eq(gradient.u.linear_gradient.p1.x, 800 << 16));
    FT_ColorStopIterator stops = gradient.u.linear_gradient.colorline.color_stop_iterator;
    expect(eq(stops.num_color_stops, 2u));
    FT_ColorStop stop{};
    expect(fatal(FT_Get_Colorline_Stops(t.face, &stop, &stops)));
    expect(eq(std::tuple(stop.stop_offset, stop.color.palette_index, stop.color.alpha), std::tuple(0, 0, 0x4000)));
    expect(fatal(FT_Get_Colorline_Stops(t.face, &stop, &stops)));
    expect(eq(std::tuple(stop.stop_offset, stop.color.palette_index), std::tuple(0x10000, 1)));
    expect(!(FT_Get_Colorline_Stops(t.face, &stop, &stops)));
    expect(eq(glyph_paints[1].u.glyph.glyphID, gid_heart_inner));
    FT_COLR_Paint solid{};
    expect(fatal(FT_Get_Paint(t.face, glyph_paints[1].u.glyph.paint, &solid)));
    expect(fatal(eq(solid.format, FT_COLR_PAINTFORMAT_SOLID)));
    expect(eq(std::tuple(solid.u.solid.color.palette_index, solid.u.solid.color.alpha), std::tuple(1, 0x2000)));
    // The clip box, scaled to the size: 800 × 750 units at 40 px per 1000.
    FT_ClipBox clip{};
    expect(fatal(FT_Get_Color_Glyph_ClipBox(t.face, gid_star, &clip)));
    expect(eq(std::tuple(clip.bottom_left.x, clip.bottom_left.y, clip.top_right.x, clip.top_right.y), std::tuple(0, 0, 32 * 64, 30 * 64)));
    expect(!(FT_Get_Color_Glyph_Paint(t.face, gid_A, FT_COLOR_INCLUDE_ROOT_TRANSFORM, &root)));
}};

UTest svg_renderer_hooks{"renderer hooks", tag{"svg"}, [] {
    Library l;
    struct State {
        int init = 0, free = 0, preset = 0, render = 0;
        std::string document;
        FT_UShort start = 0, end = 0, units = 0;
    };
    static State state;
    state = {};
    SVG_RendererHooks hooks{};
    hooks.init_svg = [](FT_Pointer* data) -> FT_Error {
        *data = &state;
        return ++state.init, FT_Err_Ok;
    };
    hooks.free_svg = [](FT_Pointer*) { ++state.free; };
    hooks.preset_slot = [](FT_GlyphSlot slot, FT_Bool, FT_Pointer*) -> FT_Error {
        auto* doc = static_cast<FT_SVG_Document>(slot->other);
        state.document.assign(reinterpret_cast<const char*>(doc->svg_document), doc->svg_document_length);
        state.start = doc->start_glyph_id;
        state.end = doc->end_glyph_id;
        state.units = doc->units_per_EM;
        // A 30 × 30 BGRA image, as a rasteriser would size the 600-unit square.
        slot->bitmap.rows = slot->bitmap.width = 30;
        slot->bitmap.pitch = 30 * 4;
        slot->bitmap.pixel_mode = FT_PIXEL_MODE_BGRA;
        slot->bitmap_left = 5;
        slot->bitmap_top = 30;
        return ++state.preset, FT_Err_Ok;
    };
    hooks.render_svg = [](FT_GlyphSlot slot, FT_Pointer*) -> FT_Error {
        for (unsigned i = 0; i < slot->bitmap.rows * static_cast<unsigned>(slot->bitmap.pitch); i += 4) {
            unsigned char* p = slot->bitmap.buffer + i;
            p[0] = 0xC0, p[1] = 0x50, p[2] = 0x20, p[3] = 0xFF;  // #2050C0, BGRA
        }
        return ++state.render, FT_Err_Ok;
    };
    expect(fatal(eq(FT_Property_Set(l.lib, "ot-svg", "svg-hooks", &hooks), FT_Err_Ok)));
    {
        Face t(l.lib, "mwrap-test.ttf");
        expect(fatal(eq(FT_Set_Pixel_Sizes(t.face, 0, 50), FT_Err_Ok)));
        expect(fatal(eq(FT_Load_Glyph(t.face, gid_svgsquare, FT_LOAD_COLOR), FT_Err_Ok)));
        expect(eq(t->glyph->format, FT_GLYPH_FORMAT_SVG));
        expect(fatal(eq(FT_Render_Glyph(t->glyph, FT_RENDER_MODE_NORMAL), FT_Err_Ok)));
        expect(eq(t->glyph->bitmap.pixel_mode, FT_PIXEL_MODE_BGRA));  // the slot keeps format SVG
        expect(eq(t->glyph->bitmap.buffer[3], 0xFF));
        expect(ne(state.document.find("<rect id=\"glyph10\""), std::string::npos));
        expect(eq(std::tuple(state.start, state.end, state.units), std::tuple(gid_svgsquare, gid_svgsquare, 1000)));
        expect(ge(state.preset, 1));
        expect(eq(state.render, 1));
        expect(eq(state.init, 1));
        // Without FT_LOAD_COLOR the glyph is its outline.
        expect(fatal(eq(FT_Load_Glyph(t.face, gid_svgsquare, FT_LOAD_DEFAULT), FT_Err_Ok)));
        expect(eq(t->glyph->format, FT_GLYPH_FORMAT_OUTLINE));
    }
    FT_Done_FreeType(l.lib);
    l.lib = nullptr;
    expect(eq(state.free, 1));
}};

UTest cache_manager_charmaps_images_and_sbits{"manager charmaps images and sbits", tag{"cache"}, [] {
    Library l;
    auto font = bytes("mwrap-test.ttf");
    struct Request {
        FT_Library lib;
        std::vector<FT_Byte>* font;
        int opened = 0;
    } request{l.lib, &font};
    auto requester = [](FTC_FaceID, FT_Library lib, FT_Pointer data, FT_Face* face) -> FT_Error {
        auto* r = static_cast<Request*>(data);
        ++r->opened;
        return FT_New_Memory_Face(lib, r->font->data(), static_cast<FT_Long>(r->font->size()), 0, face);
    };
    FTC_Manager manager{};
    expect(fatal(eq(FTC_Manager_New(l.lib, 0, 0, 0, requester, &request, &manager), FT_Err_Ok)));
    auto id = reinterpret_cast<FTC_FaceID>(std::uintptr_t{1});
    FT_Face face{};
    expect(fatal(eq(FTC_Manager_LookupFace(manager, id, &face), FT_Err_Ok)));
    expect(eq(std::string_view{face->family_name}, "mwrap test"));
    expect(fatal(eq(FTC_Manager_LookupFace(manager, id, &face), FT_Err_Ok)));
    expect(eq(request.opened, 1));  // cached

    FTC_ScalerRec scaler{id, 0, 24, 1, 0, 0};
    FT_Size size{};
    expect(fatal(eq(FTC_Manager_LookupSize(manager, &scaler, &size), FT_Err_Ok)));
    expect(eq(size->metrics.y_ppem, 24));

    FTC_CMapCache cmaps{};
    expect(fatal(eq(FTC_CMapCache_New(manager, &cmaps), FT_Err_Ok)));
    expect(eq(FTC_CMapCache_Lookup(cmaps, id, -1, 'A'), gid_A));
    expect(eq(FTC_CMapCache_Lookup(cmaps, id, -1, 'o'), gid_o));

    FTC_ImageCache images{};
    expect(fatal(eq(FTC_ImageCache_New(manager, &images), FT_Err_Ok)));
    FTC_ImageTypeRec type{id, 24, 24, FT_LOAD_DEFAULT};
    FTC_ImageTypeRec same = type;
    expect(FTC_IMAGE_TYPE_COMPARE(&type, &same));
    FT_Glyph image{};
    FTC_Node node{};
    expect(fatal(eq(FTC_ImageCache_Lookup(images, &type, gid_A, &image, &node), FT_Err_Ok)));
    expect(eq(image->format, FT_GLYPH_FORMAT_OUTLINE));
    FTC_Node_Unref(node, manager);
    expect(fatal(eq(FTC_ImageCache_LookupScaler(images, &scaler, FT_LOAD_RENDER, gid_A, &image, nullptr), FT_Err_Ok)));
    expect(eq(image->format, FT_GLYPH_FORMAT_BITMAP));

    FTC_SBitCache sbits{};
    expect(fatal(eq(FTC_SBitCache_New(manager, &sbits), FT_Err_Ok)));
    FTC_SBit sbit{};
    type.flags = FT_LOAD_RENDER;
    expect(fatal(eq(FTC_SBitCache_Lookup(sbits, &type, gid_A, &sbit, nullptr), FT_Err_Ok)));
    expect(near(sbit->xadvance, 14, 1));  // 600 units at 24 px, hinted
    expect(eq(sbit->format, FT_PIXEL_MODE_GRAY));
    expect(gt(sbit->width, 0));
    expect(fatal(eq(FTC_SBitCache_LookupScaler(sbits, &scaler, FT_LOAD_RENDER, gid_o, &sbit, nullptr), FT_Err_Ok)));
    expect(gt(sbit->height, 0));

    FTC_Manager_RemoveFaceID(manager, id);
    FTC_Manager_Reset(manager);
    expect(fatal(eq(FTC_Manager_LookupFace(manager, id, &face), FT_Err_Ok)));
    expect(eq(request.opened, 2));
    FTC_Manager_Done(manager);
}};

UTest arithmetic_fixed_point_and_trigonometry{"fixed point and trigonometry", tag{"arithmetic"}, [] {
    expect(eq(FT_MulFix(3 << 16, 0x8000), 3 << 15));
    expect(eq(FT_DivFix(1 << 16, 4 << 16), 0x4000));
    expect(eq(FT_MulDiv(1000, 3, 4), 750));
    expect(eq(FT_RoundFix(0x18000), 0x20000));
    expect(eq(FT_CeilFix(0x10001), 0x20000));
    expect(eq(FT_FloorFix(0x1FFFF), 0x10000));
    expect(near(FT_Cos(0), 0x10000, 1));
    expect(near(FT_Sin(FT_ANGLE_PI2), 0x10000, 1));
    expect(near(FT_Tan(FT_ANGLE_PI4), 0x10000, 2));
    expect(near(FT_Atan2(1 << 16, 1 << 16), FT_ANGLE_PI4, 1));
    expect(eq(FT_Angle_Diff(FT_ANGLE_PI2, -FT_ANGLE_PI2), FT_ANGLE_PI));  // normalised to (-π, π]
    expect(eq(FT_Angle_Diff(FT_ANGLE_PI4, FT_ANGLE_PI2), FT_ANGLE_PI4));
    FT_Vector v{};
    FT_Vector_Unit(&v, FT_ANGLE_PI2);
    expect(near(v.x, 0, 2));
    expect(near(v.y, 0x10000, 1));
    v = {3 << 16, 4 << 16};
    expect(near(FT_Vector_Length(&v), 5 << 16, 1));
    FT_Fixed length = 0;
    FT_Angle angle = 0;
    FT_Vector_Polarize(&v, &length, &angle);
    expect(near(length, 5 << 16, 1));
    expect(near(angle, FT_Atan2(3 << 16, 4 << 16), 1));
    FT_Vector back{};
    FT_Vector_From_Polar(&back, length, angle);
    expect(near(back.x, v.x, 4));
    expect(near(back.y, v.y, 4));
    FT_Vector_Rotate(&v, FT_ANGLE_PI);
    expect(near(v.x, -(3 << 16), 4));
    expect(near(v.y, -(4 << 16), 4));
    FT_Matrix scale{2 << 16, 0, 0, 3 << 16}, shear{1 << 16, 1 << 16, 0, 1 << 16};
    FT_Vector p{1 << 16, 1 << 16};
    FT_Vector_Transform(&p, &scale);
    expect(eq(std::tuple(p.x, p.y), std::tuple(2 << 16, 3 << 16)));
    FT_Matrix_Multiply(&scale, &shear);  // shear := scale × shear
    expect(eq(std::tuple(shear.xx, shear.xy, shear.yx, shear.yy), std::tuple(2 << 16, 2 << 16, 0, 3 << 16)));
    expect(fatal(eq(FT_Matrix_Invert(&scale), FT_Err_Ok)));
    expect(eq(scale.xx, 0x8000));
    expect(near(scale.yy, 0x5555, 1));
    FT_Matrix singular{1 << 16, 1 << 16, 1 << 16, 1 << 16};
    expect(eq(FT_Matrix_Invert(&singular), FT_Err_Invalid_Argument));
}};

UTest list_add_find_iterate_finalize{"add find iterate finalize", tag{"list"}, [] {
    struct Memory {
        FT_MemoryRec_ rec{};
        int live = 0;
    } memory;
    memory.rec.user = &memory;
    memory.rec.alloc = [](FT_Memory m, long size) -> void* {
        ++static_cast<Memory*>(m->user)->live;
        return std::calloc(1, static_cast<std::size_t>(size));
    };
    memory.rec.free = [](FT_Memory m, void* block) {
        --static_cast<Memory*>(m->user)->live;
        std::free(block);
    };
    memory.rec.realloc = [](FT_Memory, long, long n, void* block) -> void* {
        return std::realloc(block, static_cast<std::size_t>(n));
    };
    FT_ListRec list{};
    expect(FT_IS_EMPTY(list));
    int values[3] = {10, 20, 30};
    for (int i = 0; i < 3; ++i) {
        auto node = static_cast<FT_ListNode>(memory.rec.alloc(&memory.rec, sizeof(FT_ListNodeRec)));
        node->data = &values[i];
        i == 2 ? FT_List_Insert(&list, node) : FT_List_Add(&list, node);  // 30, 10, 20
    }
    expect(!(FT_IS_EMPTY(list)));
    FT_ListNode twenty = FT_List_Find(&list, &values[1]);
    expect(fatal(ne(twenty, nullptr)));
    FT_List_Up(&list, twenty);  // 20, 30, 10
    std::vector<int> order;
    expect(eq(FT_List_Iterate(
                  &list,
                  [](FT_ListNode node, void* user) -> FT_Error {
                      static_cast<std::vector<int>*>(user)->push_back(*static_cast<int*>(node->data));
                      return FT_Err_Ok;
                  },
                  &order), FT_Err_Ok));
    expect(eq(order, (std::vector<int>{20, 30, 10})));
    FT_ListNode thirty = FT_List_Find(&list, &values[2]);
    FT_List_Remove(&list, thirty);
    memory.rec.free(&memory.rec, thirty);
    int destroyed = 0;
    FT_List_Finalize(
        &list, [](FT_Memory, void*, void* user) { ++*static_cast<int*>(user); }, &memory.rec, &destroyed);
    expect(eq(destroyed, 2));
    expect(FT_IS_EMPTY(list));
    expect(eq(memory.live, 0));
}};
