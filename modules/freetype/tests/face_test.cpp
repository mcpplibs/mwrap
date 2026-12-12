// Faces through import mcpplibs.mwrap.freetype: the library and its memory,
// faces from memory, files and compressed streams, sizes, character maps and
// variation sequences, names and SFNT tables, metrics, kerning, variable
// fonts, PostScript and BDF faces, modules and properties, errors.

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

// An FT_Memory over the C heap that counts its live blocks.
struct CountingMemory {
    FT_MemoryRec_ rec{};
    long live = 0;
    CountingMemory() {
        rec.user = this;
        rec.alloc = [](FT_Memory m, long size) -> void* {
            ++static_cast<CountingMemory*>(m->user)->live;
            return std::malloc(static_cast<std::size_t>(size));
        };
        rec.free = [](FT_Memory m, void* block) {
            --static_cast<CountingMemory*>(m->user)->live;
            std::free(block);
        };
        rec.realloc = [](FT_Memory, long, long new_size, void* block) -> void* {
            return std::realloc(block, static_cast<std::size_t>(new_size));
        };
    }
};

struct Library {
    FT_Library lib{};
    Library() { expect(eq(FT_Init_FreeType(&lib), FT_Err_Ok)); }
    ~Library() { FT_Done_FreeType(lib); }
};

struct Face {
    std::vector<FT_Byte> buffer;
    FT_Face face{};
    Face(FT_Library lib, std::string_view name, FT_Long index = 0) : buffer(bytes(name)) {
        expect(!(buffer.empty())) << name;
        expect(eq(FT_New_Memory_Face(lib, buffer.data(), static_cast<FT_Long>(buffer.size()), index, &face), FT_Err_Ok))
            << name;
    }
    ~Face() {
        if (face)
            FT_Done_Face(face);
    }
    FT_Face operator->() const { return face; }
};

std::string sfnt_ascii(const FT_SfntName& name) {
    // Microsoft names are UTF-16BE; this keeps their ASCII.
    std::string out;
    for (FT_UInt i = 1; i < name.string_len; i += 2)
        out.push_back(static_cast<char>(name.string[i]));
    return out;
}

// The test font's glyph order (tools/make_test_fonts.py).
constexpr FT_UInt gid_A = 2, gid_V = 3, gid_o = 4, gid_emptyset = 8, gid_emptyset_slashed = 9;

}  // namespace

UTest library_version_reference_and_custom_memory{"version reference and custom memory", tag{"library"}, [] {
    Library l;
    FT_Int major = 0, minor = 0, patch = 0;
    FT_Library_Version(l.lib, &major, &minor, &patch);
    expect(eq(major, FREETYPE_MAJOR));
    expect(eq(minor, FREETYPE_MINOR));
    expect(eq(patch, FREETYPE_PATCH));
    expect(eq(std::tuple(major, minor, patch), std::tuple(2, 13, 3)));
    expect(eq(FT_Reference_Library(l.lib), FT_Err_Ok));
    expect(eq(FT_Done_Library(l.lib), FT_Err_Ok));  // one reference left
    expect(eq(FT_Get_TrueType_Engine_Type(l.lib), FT_TRUETYPE_ENGINE_TYPE_PATENTED));

    // A library on our own allocator: every block is returned.
    CountingMemory memory;
    FT_Library own{};
    expect(fatal(eq(FT_New_Library(&memory.rec, &own), FT_Err_Ok)));
    FT_Add_Default_Modules(own);
    FT_Set_Default_Properties(own);
    {
        auto font = bytes("mwrap-test.ttf");
        FT_Face face{};
        expect(fatal(eq(FT_New_Memory_Face(own, font.data(), static_cast<FT_Long>(font.size()), 0, &face), FT_Err_Ok)));
        expect(eq(FT_Set_Pixel_Sizes(face, 0, 24), FT_Err_Ok));
        expect(eq(FT_Load_Glyph(face, gid_A, FT_LOAD_RENDER), FT_Err_Ok));
        expect(gt(memory.live, 0));
        FT_Done_Face(face);
    }
    expect(eq(FT_Done_Library(own), FT_Err_Ok));
    expect(eq(memory.live, 0));
}};

UTest library_modules_and_properties{"modules and properties", tag{"library"}, [] {
    Library l;
    expect(ne(FT_Get_Module(l.lib, "truetype"), nullptr));
    expect(ne(FT_Get_Module(l.lib, "cff"), nullptr));
    expect(ne(FT_Get_Module(l.lib, "smooth"), nullptr));
    expect(ne(FT_Get_Module(l.lib, "ot-svg"), nullptr));
    expect(eq(FT_Get_Module(l.lib, "no-such-module"), nullptr));
    expect(eq(FT_Add_Module(l.lib, nullptr), FT_Err_Invalid_Argument));

    FT_UInt version = TT_INTERPRETER_VERSION_35;
    expect(eq(FT_Property_Set(l.lib, "truetype", "interpreter-version", &version), FT_Err_Ok));
    FT_UInt got = 0;
    expect(eq(FT_Property_Get(l.lib, "truetype", "interpreter-version", &got), FT_Err_Ok));
    expect(eq(got, TT_INTERPRETER_VERSION_35));
    FT_UInt engine = FT_HINTING_ADOBE;
    expect(eq(FT_Property_Set(l.lib, "cff", "hinting-engine", &engine), FT_Err_Ok));
    expect(eq(FT_Property_Get(l.lib, "cff", "hinting-engine", &got), FT_Err_Ok));
    expect(eq(got, FT_HINTING_ADOBE));
    expect(eq(FT_Property_Set(l.lib, "truetype", "no-such-property", &version), FT_Err_Missing_Property));

    FT_Renderer smooth = FT_Get_Renderer(l.lib, FT_GLYPH_FORMAT_OUTLINE);
    expect(fatal(ne(smooth, nullptr)));
    expect(eq(FT_Set_Renderer(l.lib, smooth, 0, nullptr), FT_Err_Ok));

    // A driver removed is gone.
    expect(eq(FT_Remove_Module(l.lib, FT_Get_Module(l.lib, "bdf")), FT_Err_Ok));
    expect(eq(FT_Get_Module(l.lib, "bdf"), nullptr));
    expect(eq(FT_Remove_Module(l.lib, nullptr), FT_Err_Invalid_Driver_Handle));
}};

UTest face_from_memory_file_and_open_args{"from memory file and open args", tag{"face"}, [] {
    Library l;
    Face jb(l.lib, "JetBrainsMono.ttf");
    expect(eq(std::string_view{jb->family_name}, "JetBrains Mono"));
    expect(eq(std::string_view{jb->style_name}, "Regular"));
    expect(eq(jb->num_glyphs, 1179));
    expect(eq(jb->units_per_EM, 1000));
    expect(FT_IS_SCALABLE(jb.face));
    expect(FT_IS_SFNT(jb.face));
    expect(FT_HAS_HORIZONTAL(jb.face));
    expect(FT_IS_FIXED_WIDTH(jb.face));
    expect(FT_HAS_GLYPH_NAMES(jb.face));
    expect(FT_HAS_MULTIPLE_MASTERS(jb.face));
    expect(!(FT_HAS_FIXED_SIZES(jb.face)));
    expect(!(FT_IS_NAMED_INSTANCE(jb.face)));
    expect(!(FT_IS_TRICKY(jb.face)));
    expect(!(FT_IS_CID_KEYED(jb.face)));
    expect(eq(FT_HAS_FAST_GLYPHS(jb.face), 0));
    expect(eq(std::string_view{FT_Get_Postscript_Name(jb.face)}, "JetBrainsMono-Regular"));
    expect(eq(std::string_view{FT_Get_Font_Format(jb.face)}, "TrueType"));
    expect(eq(std::string_view{FT_Get_X11_Font_Format(jb.face)}, "TrueType"));
    expect(eq(std::string_view{FT_FACE_DRIVER_NAME(jb.face)}, "truetype"));
    expect(eq(jb->style_flags >> 16, 7));  // named instances: Thin … ExtraBold

    // The same font from its path, and through FT_Open_Args with parameters.
    FT_Face file{};
    expect(fatal(eq(FT_New_Face(l.lib, data("JetBrainsMono.ttf").string().c_str(), 0, &file), FT_Err_Ok)));
    expect(eq(file->num_glyphs, jb->num_glyphs));
    expect(ne(FT_Attach_File(file, data("no-such-file.afm").string().c_str()), FT_Err_Ok));
    expect(eq(FT_Reference_Face(file), FT_Err_Ok));
    expect(eq(FT_Done_Face(file), FT_Err_Ok));
    expect(eq(FT_Done_Face(file), FT_Err_Ok));

    auto font = bytes("mwrap-test.ttf");
    FT_Parameter params[] = {{FT_PARAM_TAG_IGNORE_SBIX, nullptr}};
    FT_Open_Args args{};
    args.flags = FT_OPEN_MEMORY | FT_OPEN_PARAMS;
    args.memory_base = font.data();
    args.memory_size = static_cast<FT_Long>(font.size());
    args.num_params = 1;
    args.params = params;
    FT_Face opened{};
    expect(fatal(eq(FT_Open_Face(l.lib, &args, 0, &opened), FT_Err_Ok)));
    expect(eq(std::string_view{opened->family_name}, "mwrap test"));
    // face_index -1: only count the faces.
    FT_Face probe{};
    expect(fatal(eq(FT_Open_Face(l.lib, &args, -1, &probe), FT_Err_Ok)));
    expect(eq(probe->num_faces, 1));
    FT_Done_Face(probe);
    FT_Done_Face(opened);
}};

UTest face_compressed_streams{"compressed streams", tag{"face"}, [] {
    Library l;
    CountingMemory memory;
    auto original = bytes("mwrap-test.ttf");
    for (auto [name, gzip] : {std::pair{"mwrap-test.ttf.gz", true}, std::pair{"mwrap-test.ttf.Z", false}}) {
        auto packed = bytes(name);
        FT_StreamRec source{};  // a memory stream: base and size, no read function
        source.base = packed.data();
        source.size = packed.size();
        source.memory = &memory.rec;
        auto open = [&](FT_StreamRec& stream) {
            return gzip ? FT_Stream_OpenGzip(&stream, &source) : FT_Stream_OpenLZW(&stream, &source);
        };
        FT_StreamRec stream{};
        expect(fatal(eq(open(stream), FT_Err_Ok))) << name;
        // A small gzip stream is decompressed whole into memory (base, no read
        // function), which FT_Stream_Read handles; LZW is read on demand.
        expect(eq(stream.read == nullptr, gzip)) << name;
        std::vector<unsigned char> out(original.size() + 16);
        unsigned long got = stream.read ? stream.read(&stream, 0, out.data(), out.size())
                                        : (std::copy_n(stream.base, stream.size, out.begin()), stream.size);
        expect(eq(got, original.size())) << name;
        expect(std::equal(original.begin(), original.end(), out.begin())) << name;
        stream.close(&stream);
        expect(eq(memory.live, 0)) << name;  // every block back

        // A face reads through the decompressing stream. FT_Open_Face gives the
        // stream the library's allocator, and FT_Done_Face closes it with that.
        FT_StreamRec face_stream{};
        expect(fatal(eq(open(face_stream), FT_Err_Ok))) << name;
        FT_Open_Args args{};
        args.flags = FT_OPEN_STREAM;
        args.stream = &face_stream;
        FT_Face face{};
        expect(fatal(eq(FT_Open_Face(l.lib, &args, 0, &face), FT_Err_Ok))) << name;
        expect(eq(std::string_view{face->family_name}, "mwrap test"));
        expect(eq(FT_Load_Glyph(face, 2, FT_LOAD_NO_SCALE), FT_Err_Ok));
        expect(eq(face->glyph->metrics.horiAdvance, 600));
        FT_Done_Face(face);
        memory.live = 0;  // the blocks the library's allocator released
    }

    // Whole-buffer gzip, and the configuration's absent bzip2.
    auto packed = bytes("mwrap-test.ttf.gz");
    std::vector<FT_Byte> out(original.size());
    FT_ULong length = out.size();
    expect(eq(FT_Gzip_Uncompress(&memory.rec, out.data(), &length, packed.data(), packed.size()), FT_Err_Ok));
    expect(eq(length, original.size()));
    expect(eq(out, original));
    FT_StreamRec source{}, stream{};
    source.base = packed.data();
    source.size = packed.size();
    source.memory = &memory.rec;
    expect(eq(FT_Stream_OpenBzip2(&stream, &source), FT_Err_Unimplemented_Feature));
    expect(eq(FT_Stream_OpenLZW(&stream, &source), FT_Err_Invalid_File_Format));
}};

UTest face_sizes_and_scaling{"sizes and scaling", tag{"face"}, [] {
    Library l;
    Face jb(l.lib, "JetBrainsMono.ttf");
    expect(eq(FT_Set_Char_Size(jb.face, 0, 16 * 64, 300, 300), FT_Err_Ok));
    expect(eq(jb->size->metrics.y_ppem, 67));  // 16 pt at 300 dpi
    expect(eq(FT_Set_Pixel_Sizes(jb.face, 0, 20), FT_Err_Ok));
    expect(eq(jb->size->metrics.y_ppem, 20));
    expect(eq(jb->size->metrics.x_ppem, 20));
    FT_Size_RequestRec request{FT_SIZE_REQUEST_TYPE_NOMINAL, 0, 32 * 64, 72, 72};
    expect(eq(FT_Request_Size(jb.face, &request), FT_Err_Ok));
    expect(eq(jb->size->metrics.y_ppem, 32));
    expect(eq(FT_MulFix(1000, jb->size->metrics.y_scale), 32 * 64));  // units_per_EM → 32 px in 26.6

    // A second size object, activated and released.
    FT_Size first = jb->size, second{};
    expect(fatal(eq(FT_New_Size(jb.face, &second), FT_Err_Ok)));
    expect(eq(FT_Activate_Size(second), FT_Err_Ok));
    expect(eq(FT_Set_Pixel_Sizes(jb.face, 0, 12), FT_Err_Ok));
    expect(eq(second->metrics.y_ppem, 12));
    expect(eq(first->metrics.y_ppem, 32));
    expect(eq(FT_Activate_Size(first), FT_Err_Ok));
    expect(eq(FT_Done_Size(second), FT_Err_Ok));
    expect(eq(jb->size->metrics.y_ppem, 32));

    // A transform applies to what is loaded next, and is read back.
    FT_Matrix matrix{0x10000, 0x5000, 0, 0x10000};
    FT_Vector delta{64, 0};
    FT_Set_Transform(jb.face, &matrix, &delta);
    FT_Matrix m{};
    FT_Vector d{};
    FT_Get_Transform(jb.face, &m, &d);
    expect(eq(m.xy, 0x5000));
    expect(eq(d.x, 64));
    FT_Set_Transform(jb.face, nullptr, nullptr);
}};

UTest face_character_maps_and_variation_sequences{"character maps and variation sequences", tag{"face"}, [] {
    Library l;
    Face t(l.lib, "mwrap-test.ttf");
    expect(eq(FT_Select_Charmap(t.face, FT_ENCODING_UNICODE), FT_Err_Ok));
    expect(eq(t->charmap->encoding, FT_ENCODING_UNICODE));
    expect(eq(t->charmap->encoding, ft_encoding_unicode));
    expect(ge(FT_Get_Charmap_Index(t->charmap), 0));
    expect(eq(FT_Get_CMap_Format(t->charmap), 4));
    expect(eq(FT_Get_CMap_Language_ID(t->charmap), 0u));
    expect(eq(FT_Set_Charmap(t.face, t->charmaps[0]), FT_Err_Ok));
    expect(eq(FT_Select_Charmap(t.face, FT_ENCODING_UNICODE), FT_Err_Ok));
    expect(eq(FT_Select_Charmap(t.face, FT_ENCODING_BIG5), FT_Err_Invalid_Argument));

    expect(eq(FT_Get_Char_Index(t.face, 'A'), gid_A));
    expect(eq(FT_Get_Char_Index(t.face, 'Z'), 0u));
    std::vector<FT_ULong> codes;
    FT_UInt gindex = 0;
    for (FT_ULong c = FT_Get_First_Char(t.face, &gindex); gindex != 0; c = FT_Get_Next_Char(t.face, c, &gindex))
        codes.push_back(c);
    expect(eq(codes, (std::vector<FT_ULong>{0x20, 0x41, 0x56, 0x6F, 0x2205, 0x25A0, 0x2605, 0x2665})));

    char name[32]{};
    expect(eq(FT_Get_Glyph_Name(t.face, gid_o, name, sizeof name), FT_Err_Ok));
    expect(eq(std::string_view{name}, "o"));
    expect(eq(FT_Get_Name_Index(t.face, "emptyset.slashed"), gid_emptyset_slashed));

    // Unicode variation sequences (cmap format 14).
    expect(eq(FT_Face_GetCharVariantIndex(t.face, 0x2205, 0xFE00), gid_emptyset_slashed));
    expect(eq(FT_Face_GetCharVariantIsDefault(t.face, 0x2205, 0xFE00), 0));
    expect(eq(FT_Get_Char_Index(t.face, 0x2205), gid_emptyset));
    FT_UInt32* selectors = FT_Face_GetVariantSelectors(t.face);
    expect(fatal(ne(selectors, nullptr)));
    expect(eq(selectors[0], 0xFE00u));
    expect(eq(selectors[1], 0u));
    FT_UInt32* variants = FT_Face_GetVariantsOfChar(t.face, 0x2205);
    expect(fatal(ne(variants, nullptr)));
    expect(eq(variants[0], 0xFE00u));
    FT_UInt32* chars = FT_Face_GetCharsOfVariant(t.face, 0xFE00);
    expect(fatal(ne(chars, nullptr)));
    expect(eq(chars[0], 0x2205u));
    expect(eq(chars[1], 0u));
}};

UTest face_names_tables_and_flags{"names tables and flags", tag{"face"}, [] {
    Library l;
    Face t(l.lib, "mwrap-test.ttf");
    FT_UInt count = FT_Get_Sfnt_Name_Count(t.face);
    expect(gt(count, 0u));
    std::map<FT_UShort, std::string> names;
    for (FT_UInt i = 0; i < count; ++i) {
        FT_SfntName n{};
        expect(fatal(eq(FT_Get_Sfnt_Name(t.face, i, &n), FT_Err_Ok)));
        if (n.platform_id == TT_PLATFORM_MICROSOFT && n.encoding_id == TT_MS_ID_UNICODE_CS &&
            n.language_id == TT_MS_LANGID_ENGLISH_UNITED_STATES)
            names[n.name_id] = sfnt_ascii(n);
    }
    expect(eq(names[TT_NAME_ID_FONT_FAMILY], "mwrap test"));
    expect(eq(names[TT_NAME_ID_FONT_SUBFAMILY], "Regular"));
    expect(eq(names[TT_NAME_ID_PS_NAME], "mwraptest-Regular"));
    FT_SfntLangTag tag{};
    expect(eq(FT_Get_Sfnt_LangTag(t.face, 0x8000, &tag), FT_Err_Invalid_Table));  // name table format 0: no tags

    auto* head = static_cast<TT_Header*>(FT_Get_Sfnt_Table(t.face, FT_SFNT_HEAD));
    expect(fatal(ne(head, nullptr)));
    expect(eq(head->Units_Per_EM, 1000));
    auto* os2 = static_cast<TT_OS2*>(FT_Get_Sfnt_Table(t.face, FT_SFNT_OS2));
    expect(fatal(ne(os2, nullptr)));
    expect(eq(os2->usWeightClass, 400));
    expect(eq(std::string_view(reinterpret_cast<const char*>(os2->achVendID), 4), "MCPP"));
    auto* hhea = static_cast<TT_HoriHeader*>(FT_Get_Sfnt_Table(t.face, FT_SFNT_HHEA));
    expect(fatal(ne(hhea, nullptr)));
    expect(eq(hhea->Ascender, 800));
    expect(ne(FT_Get_Sfnt_Table(t.face, FT_SFNT_VHEA), nullptr));
    expect(ne(FT_Get_Sfnt_Table(t.face, FT_SFNT_POST), nullptr));
    auto* maxp = static_cast<TT_MaxProfile*>(FT_Get_Sfnt_Table(t.face, FT_SFNT_MAXP));
    expect(fatal(ne(maxp, nullptr)));
    expect(eq(maxp->numGlyphs, 11));
    expect(eq(FT_Get_Sfnt_Table(t.face, FT_SFNT_PCLT), nullptr));

    FT_ULong length = 0;
    expect(fatal(eq(FT_Load_Sfnt_Table(t.face, TTAG_head, 0, nullptr, &length), FT_Err_Ok)));
    expect(eq(length, 54u));
    std::vector<FT_Byte> raw(length);
    expect(fatal(eq(FT_Load_Sfnt_Table(t.face, TTAG_head, 0, raw.data(), &length), FT_Err_Ok)));
    expect(eq(raw[0] << 24 | raw[1] << 16 | raw[2] << 8 | raw[3], 0x00010000));
    expect(eq(FT_Load_Sfnt_Table(t.face, TTAG_GSUB, 0, nullptr, &length), FT_Err_Table_Missing));
    FT_ULong tables = 0;
    expect(fatal(eq(FT_Sfnt_Table_Info(t.face, 0, nullptr, &tables), FT_Err_Ok)));
    std::set<FT_ULong> tags;
    for (FT_UInt i = 0; i < tables; ++i) {
        FT_ULong tg = 0, len = 0;
        expect(fatal(eq(FT_Sfnt_Table_Info(t.face, i, &tg, &len), FT_Err_Ok)));
        tags.insert(tg);
    }
    for (FT_ULong expected : {TTAG_COLR, TTAG_CPAL, TTAG_SVG, TTAG_kern, TTAG_glyf, TTAG_cmap, FT_MAKE_TAG('v', 'm', 't', 'x')})
        expect(tags.contains(expected)) << expected;

    expect(eq(FT_Get_FSType_Flags(t.face), FT_FSTYPE_EDITABLE_EMBEDDING));
    expect(!(FT_Face_CheckTrueTypePatents(t.face)));
    expect(!(FT_Face_SetUnpatentedHinting(t.face, 1)));
    expect(FT_HAS_VERTICAL(t.face));
    expect(FT_HAS_KERNING(t.face));
    expect(FT_HAS_COLOR(t.face));
    expect(FT_HAS_SVG(t.face));
    expect(!(FT_HAS_SBIX(t.face)));
    expect(!(FT_HAS_SBIX_OVERLAY(t.face)));
    expect(!(FT_HAS_MULTIPLE_MASTERS(t.face)));
    expect(!(FT_IS_VARIATION(t.face)));

    Face jb(l.lib, "JetBrainsMono.ttf");
    expect(eq(FT_Get_Gasp(jb.face, 12), FT_GASP_DO_GRIDFIT | FT_GASP_DO_GRAY | FT_GASP_SYMMETRIC_GRIDFIT | FT_GASP_SYMMETRIC_SMOOTHING));
    expect(eq(FT_Get_Gasp(t.face, 12), FT_GASP_NO_TABLE));
    expect(eq(FT_Get_FSType_Flags(jb.face), FT_FSTYPE_INSTALLABLE_EMBEDDING));
}};

UTest face_advances_and_kerning{"advances and kerning", tag{"face"}, [] {
    Library l;
    Face t(l.lib, "mwrap-test.ttf");
    FT_Fixed advance = 0;
    expect(eq(FT_Get_Advance(t.face, gid_A, FT_LOAD_NO_SCALE, &advance), FT_Err_Ok));
    expect(eq(advance, 600));
    FT_Fixed advances[3]{};
    expect(eq(FT_Get_Advances(t.face, gid_A, 3, FT_LOAD_NO_SCALE, advances), FT_Err_Ok));
    expect(eq(advances[0], 600));
    expect(eq(advances[2], 600));
    expect(eq(FT_Get_Advance(t.face, gid_A, FT_LOAD_NO_SCALE | FT_LOAD_VERTICAL_LAYOUT, &advance), FT_Err_Ok));
    expect(eq(advance, 1000));

    FT_Vector kern{};
    expect(eq(FT_Get_Kerning(t.face, gid_A, gid_V, FT_KERNING_UNSCALED, &kern), FT_Err_Ok));
    expect(eq(kern.x, -80));
    expect(eq(FT_Get_Kerning(t.face, gid_V, gid_o, FT_KERNING_UNSCALED, &kern), FT_Err_Ok));
    expect(eq(kern.x, -40));
    expect(eq(FT_Get_Kerning(t.face, gid_o, gid_A, FT_KERNING_UNSCALED, &kern), FT_Err_Ok));
    expect(eq(kern.x, 0));
    expect(fatal(eq(FT_Set_Pixel_Sizes(t.face, 0, 100), FT_Err_Ok)));  // 1 unit = 0.1 px
    expect(eq(FT_Get_Kerning(t.face, gid_A, gid_V, FT_KERNING_UNFITTED, &kern), FT_Err_Ok));
    expect(eq(kern.x, -8 * 64));
    expect(eq(FT_Get_Kerning(t.face, gid_A, gid_V, FT_KERNING_DEFAULT, &kern), FT_Err_Ok));
    expect(eq(kern.x, -8 * 64));
    expect(eq(FT_Get_Kerning(t.face, gid_A, gid_V, ft_kerning_default, &kern), FT_Err_Ok));
    FT_Fixed track = 0;
    expect(eq(FT_Get_Track_Kerning(t.face, 12 << 16, 0, &track), FT_Err_Unimplemented_Feature));  // Type 1 only

    // PFR queries on another format: the face's own data, and an error that
    // says it is not PFR.
    FT_UInt outline_resolution = 0, metrics_resolution = 0;
    FT_Fixed x_scale = 0, y_scale = 0;
    expect(eq(FT_Get_PFR_Metrics(t.face, &outline_resolution, &metrics_resolution, &x_scale, &y_scale), FT_Err_Unknown_File_Format));
    expect(eq(outline_resolution, 1000u));
    expect(eq(x_scale, t->size->metrics.x_scale));
    expect(eq(FT_Get_PFR_Kerning(t.face, gid_A, gid_V, &kern), FT_Err_Ok));
    expect(eq(kern.x, -80));
    FT_Pos pfr_advance = 0;
    expect(eq(FT_Get_PFR_Advance(t.face, gid_A, &pfr_advance), FT_Err_Invalid_Argument));
    FT_WinFNT_HeaderRec header{};
    expect(eq(FT_Get_WinFNT_Header(t.face, &header), FT_Err_Invalid_Argument));
}};

UTest face_variable_font{"variable font", tag{"face"}, [] {
    Library l;
    Face jb(l.lib, "JetBrainsMono.ttf");
    FT_MM_Var* mm = nullptr;
    expect(fatal(eq(FT_Get_MM_Var(jb.face, &mm), FT_Err_Ok)));
    expect(fatal(eq(mm->num_axis, 1u)));
    expect(eq(mm->axis[0].tag, FT_MAKE_TAG('w', 'g', 'h', 't')));
    expect(eq(mm->axis[0].minimum, 100 << 16));
    expect(eq(mm->axis[0].def, 400 << 16));
    expect(eq(mm->axis[0].maximum, 800 << 16));
    expect(eq(mm->num_namedstyles, 7u));
    FT_UInt flags = 99;
    expect(eq(FT_Get_Var_Axis_Flags(mm, 0, &flags), FT_Err_Ok));
    expect(eq(flags & FT_VAR_AXIS_FLAG_HIDDEN, 0u));
    FT_UInt default_instance = 0;
    expect(eq(FT_Get_Default_Named_Instance(jb.face, &default_instance), FT_Err_Ok));
    expect(eq(default_instance, 4u));  // Regular, 1-based

    FT_Load_Glyph(jb.face, FT_Get_Char_Index(jb.face, 'o'), FT_LOAD_NO_SCALE);
    FT_BBox regular{};
    FT_Outline_Get_CBox(&jb->glyph->outline, &regular);

    FT_Fixed bold[] = {700 << 16};
    expect(fatal(eq(FT_Set_Var_Design_Coordinates(jb.face, 1, bold), FT_Err_Ok)));
    expect(FT_IS_VARIATION(jb.face));
    FT_Fixed coords[1]{};
    expect(eq(FT_Get_Var_Design_Coordinates(jb.face, 1, coords), FT_Err_Ok));
    expect(eq(coords[0], 700 << 16));
    expect(eq(FT_Get_Var_Blend_Coordinates(jb.face, 1, coords), FT_Err_Ok));
    expect(gt(coords[0], 0));
    expect(le(coords[0], 0x10000));
    expect(eq(FT_Get_MM_Blend_Coordinates(jb.face, 1, coords), FT_Err_Ok));
    FT_Load_Glyph(jb.face, FT_Get_Char_Index(jb.face, 'o'), FT_LOAD_NO_SCALE);
    FT_BBox heavy{};
    FT_Outline_Get_CBox(&jb->glyph->outline, &heavy);
    expect(ne(heavy.xMin, regular.xMin));  // the stems thicken

    FT_Fixed normalized[] = {0};
    expect(eq(FT_Set_Var_Blend_Coordinates(jb.face, 1, normalized), FT_Err_Ok));
    expect(eq(FT_Set_MM_Blend_Coordinates(jb.face, 1, normalized), FT_Err_Ok));
    expect(eq(FT_Set_Named_Instance(jb.face, 6), FT_Err_Ok));  // Bold
    expect(eq(FT_Get_Var_Design_Coordinates(jb.face, 1, coords), FT_Err_Ok));
    expect(eq(coords[0], 700 << 16));
    expect(FT_IS_NAMED_INSTANCE(jb.face));
    // Type 1 multiple-master queries refuse a TrueType GX font.
    FT_Multi_Master t1mm{};
    expect(ne(FT_Get_Multi_Master(jb.face, &t1mm), FT_Err_Ok));
    FT_Long design[] = {500};
    expect(ne(FT_Set_MM_Design_Coordinates(jb.face, 1, design), FT_Err_Ok));
    FT_UInt weights_length = 1;
    FT_Fixed weights[1]{};
    expect(ne(FT_Get_MM_WeightVector(jb.face, &weights_length, weights), FT_Err_Ok));
    expect(ne(FT_Set_MM_WeightVector(jb.face, 1, weights), FT_Err_Ok));
    expect(eq(FT_Done_MM_Var(l.lib, mm), FT_Err_Ok));

    // A named instance opened directly: face_index carries it in bits 16-30.
    Face bold_face(l.lib, "JetBrainsMono.ttf", (6 << 16) | 0);
    expect(FT_IS_NAMED_INSTANCE(bold_face.face));
    expect(eq(std::string_view{bold_face->style_name}, "Bold"));
}};

UTest face_post_script_and_cid{"post script and cid", tag{"face"}, [] {
    Library l;
    Face cff(l.lib, "mwrap-test.otf");
    expect(eq(std::string_view{FT_Get_Font_Format(cff.face)}, "CFF"));
    expect(eq(std::string_view{FT_FACE_DRIVER_NAME(cff.face)}, "cff"));
    PS_FontInfoRec info{};
    expect(fatal(eq(FT_Get_PS_Font_Info(cff.face, &info), FT_Err_Ok)));
    expect(eq(std::string_view{info.full_name}, "mwrap test CFF Regular"));
    expect(eq(std::string_view{info.family_name}, "mwrap test CFF"));
    expect(eq(std::string_view{info.weight}, "Regular"));
    expect(FT_Has_PS_Glyph_Names(cff.face));
    PS_PrivateRec priv{};
    expect(ne(FT_Get_PS_Font_Private(cff.face, &priv), FT_Err_Ok));  // CFF keeps no Type 1 private dict
    expect(eq(FT_Get_PS_Font_Value(cff.face, PS_DICT_FONT_NAME, 0, nullptr, 0), 0));  // Type 1 dictionaries only
    FT_Bool cid_keyed = 1;
    expect(eq(FT_Get_CID_Is_Internally_CID_Keyed(cff.face, &cid_keyed), FT_Err_Ok));
    expect(!(cid_keyed));
    const char *registry = nullptr, *ordering = nullptr;
    FT_Int supplement = 0;
    expect(ne(FT_Get_CID_Registry_Ordering_Supplement(cff.face, &registry, &ordering, &supplement), FT_Err_Ok));
    FT_UInt cid = 0;
    expect(ne(FT_Get_CID_From_Glyph_Index(cff.face, gid_A, &cid), FT_Err_Ok));

    Face t(l.lib, "mwrap-test.ttf");
    expect(eq(FT_Get_PS_Font_Info(t.face, &info), FT_Err_Invalid_Argument));
    expect(!(FT_Has_PS_Glyph_Names(t.face)));  // claimed only by PostScript-based formats
    expect(FT_HAS_GLYPH_NAMES(t.face));        // the post table's names
}};

UTest face_bdf_bitmap_font{"bdf bitmap font", tag{"face"}, [] {
    Library l;
    const std::string bdf = R"(STARTFONT 2.1
FONT -mcpp-mwrap-Medium-R-Normal--8-80-75-75-C-80-ISO10646-1
SIZE 8 75 75
FONTBOUNDINGBOX 8 8 0 -1
STARTPROPERTIES 4
FONT_ASCENT 7
FONT_DESCENT 1
CHARSET_REGISTRY "ISO10646"
CHARSET_ENCODING "1"
ENDPROPERTIES
CHARS 1
STARTCHAR A
ENCODING 65
SWIDTH 500 0
DWIDTH 8 0
BBX 8 8 0 -1
BITMAP
18
24
42
42
7E
42
42
00
ENDCHAR
ENDFONT
)";
    FT_Face face{};
    expect(fatal(eq(FT_New_Memory_Face(l.lib, reinterpret_cast<const FT_Byte*>(bdf.data()), static_cast<FT_Long>(bdf.size()), 0,
                                 &face), FT_Err_Ok)));
    expect(eq(std::string_view{FT_Get_Font_Format(face)}, "BDF"));
    expect(FT_HAS_FIXED_SIZES(face));
    expect(!(FT_IS_SCALABLE(face)));
    expect(fatal(eq(face->num_fixed_sizes, 1)));
    expect(eq(face->available_sizes[0].height, 8));
    const char *encoding = nullptr, *registry = nullptr;
    expect(fatal(eq(FT_Get_BDF_Charset_ID(face, &encoding, &registry), FT_Err_Ok)));
    expect(eq(std::string_view{registry}, "ISO10646"));
    expect(eq(std::string_view{encoding}, "1"));
    BDF_PropertyRec property{};
    expect(fatal(eq(FT_Get_BDF_Property(face, "FONT_ASCENT", &property), FT_Err_Ok)));
    expect(eq(property.type, BDF_PROPERTY_TYPE_INTEGER));
    expect(eq(property.u.integer, 7));
    expect(eq(FT_Select_Size(face, 0), FT_Err_Ok));
    expect(fatal(eq(FT_Load_Char(face, 'A', FT_LOAD_RENDER), FT_Err_Ok)));
    const FT_Bitmap& bitmap = face->glyph->bitmap;
    expect(eq(bitmap.pixel_mode, FT_PIXEL_MODE_MONO));
    expect(eq(bitmap.pixel_mode, ft_pixel_mode_mono));
    expect(eq(bitmap.width, 8u));
    expect(eq(bitmap.rows, 8u));
    const unsigned char rows[] = {0x18, 0x24, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x00};
    for (unsigned r = 0; r < 8; ++r)
        expect(eq(bitmap.buffer[r * bitmap.pitch], rows[r])) << r;
    expect(eq(face->glyph->advance.x, 8 * 64));
    FT_Done_Face(face);
}};

UTest errors_codes_and_strings{"codes and strings", tag{"errors"}, [] {
    Library l;
    const std::vector<FT_Byte> garbage(4096, 0x5A);  // no format's signature
    FT_Face face{};
    FT_Error error = FT_New_Memory_Face(l.lib, garbage.data(), static_cast<FT_Long>(garbage.size()), 0, &face);
    expect(eq(error, FT_Err_Unknown_File_Format));
    expect(eq(FT_ERROR_BASE(error), FT_Err_Unknown_File_Format));
    expect(eq(FT_ERROR_MODULE(error), 0u));
    expect(eq(FT_ERROR_BASE(FT_Err_Out_Of_Memory | FT_Mod_Err_Base), FT_Err_Out_Of_Memory));
    expect(eq(FT_Err_Ok, 0));
    expect(eq(FT_Err_Cannot_Open_Resource, 0x01));
    expect(eq(FT_Err_Invalid_Glyph_Index, 0x10));
    expect(eq(FT_Err_Missing_SVG_Hooks, 0x9E));
    expect(gt(FT_Err_Max, FT_Err_Missing_SVG_Hooks));
    expect(eq(FT_Mod_Err_Base, 0));
    // FT_CONFIG_OPTION_ERROR_STRINGS is off in this configuration, as in
    // upstream's default ftoption.h: FT_Error_String has no strings to return.
    expect(eq(FT_Error_String(FT_Err_Unknown_File_Format), nullptr));
    expect(eq(FT_New_Face(l.lib, data("no-such-font.ttf").string().c_str(), 0, &face), FT_Err_Cannot_Open_Resource));
    expect(eq(FT_Set_Char_Size(nullptr, 0, 64, 72, 72), FT_Err_Invalid_Face_Handle));
    // The validation modules are not built (upstream's default modules.cfg).
    Face t(l.lib, "mwrap-test.ttf");
    FT_Bytes base{}, gdef{}, gpos{}, gsub{}, jstf{};
    expect(eq(FT_OpenType_Validate(t.face, FT_VALIDATE_OT, &base, &gdef, &gpos, &gsub, &jstf), FT_Err_Unimplemented_Feature));
    FT_OpenType_Free(t.face, nullptr);
    FT_Bytes tables[FT_VALIDATE_GX_LENGTH]{};
    expect(eq(FT_TrueTypeGX_Validate(t.face, FT_VALIDATE_GX, tables, FT_VALIDATE_GX_LENGTH), FT_Err_Unimplemented_Feature));
    FT_TrueTypeGX_Free(t.face, nullptr);
    FT_Bytes kern_table{};
    expect(eq(FT_ClassicKern_Validate(t.face, FT_VALIDATE_MS, &kern_table), FT_Err_Unimplemented_Feature));
    FT_ClassicKern_Free(t.face, nullptr);
    // Logging is compiled out (no FT_DEBUG_LOGGING): the entry points are no-ops.
    FT_Trace_Set_Level("any:7");
    FT_Trace_Set_Default_Level();
    FT_Set_Log_Handler(nullptr);
    FT_Set_Default_Log_Handler();
}};
