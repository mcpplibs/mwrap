// The switches through the modules: with harfbuzz-math, a no-unused-api build keeps the MATH table's API
// (the values HarfBuzz's own test-ot-math.c expects of MathTestFontFull.otf), and shaping is unchanged. What
// no-unused-api leaves out is not defined (a call to hb_buffer_serialize_glyphs does not link).
import std;
import mcpplibs.mwrap.harfbuzz;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

std::string font_path(std::string_view name) {
    const std::filesystem::path here = std::filesystem::path(std::source_location::current().file_name()).parent_path();
    const std::filesystem::path beside = here / "fonts" / name;
    return (std::filesystem::exists(beside) ? beside : std::filesystem::path("fonts") / name).string();
}

struct Font {
    hb_blob_t* blob = nullptr;
    hb_face_t* face = nullptr;
    hb_font_t* font = nullptr;
    explicit Font(std::string_view name) {
        blob = hb_blob_create_from_file_or_fail(font_path(name).c_str());
        face = hb_face_create(blob, 0);
        font = hb_font_create(face);
        hb_font_set_scale(font, 2000, 1000);
    }
    ~Font() { hb_font_destroy(font), hb_face_destroy(face), hb_blob_destroy(blob); }
    Font(const Font&) = delete;
    Font& operator=(const Font&) = delete;
};

}  // namespace

UTest cases{"harfbuzz.switches", [] {
    "the MATH table's API answers in a no-unused-api build"_test = [] {
        Font font{"MathTestFontFull.otf"};
        expect(fatal(font.blob != nullptr && hb_blob_get_length(font.blob) > 0));
        expect(hb_ot_math_has_data(font.face) != 0);
        expect(eq(hb_ot_math_get_constant(font.font, HB_OT_MATH_CONSTANT_DELIMITED_SUB_FORMULA_MIN_HEIGHT), 100));
        expect(eq(hb_ot_math_get_constant(font.font, HB_OT_MATH_CONSTANT_AXIS_HEIGHT), 400));
        expect(eq(hb_ot_math_get_constant(font.font, HB_OT_MATH_CONSTANT_SUPERSCRIPT_SHIFT_UP), 1100));
        expect(eq(hb_ot_math_get_constant(font.font, HB_OT_MATH_CONSTANT_STACK_GAP_MIN), 2800));
        hb_codepoint_t glyph = 0;
        expect(fatal(hb_font_get_nominal_glyph(font.font, 'A', &glyph) != 0));
        expect(eq(hb_ot_math_get_glyph_italics_correction(font.font, glyph), 394));
    };

    "shaping is unchanged under the switches"_test = [] {
        Font font{"MathTestFontFull.otf"};
        hb_buffer_t* buffer = hb_buffer_create();
        hb_buffer_add_utf8(buffer, "AB", -1, 0, -1);
        hb_buffer_guess_segment_properties(buffer);
        hb_shape(font.font, buffer, nullptr, 0);
        expect(eq(hb_buffer_get_length(buffer), 2u));
        hb_codepoint_t glyph = 0;
        expect(hb_font_get_nominal_glyph(font.font, 'A', &glyph) != 0 && eq(hb_buffer_get_glyph_infos(buffer, nullptr)[0].codepoint, glyph));
        hb_buffer_destroy(buffer);
    };
}};
