import std;
import mcpplibs.mwrap.nanosvg;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest parse_and_rasterize_rect{"nsvgParse and nsvgRasterize render solid red rect", tag{"api"}, [] {
    std::string svg = R"(<svg xmlns="http://www.w3.org/2000/svg" width="16" height="16">)"
                      R"(<rect x="2" y="2" width="12" height="12" fill="#ff0000" stroke="#00ff00" )"
                      R"(stroke-width="1" stroke-linecap="round" stroke-linejoin="bevel"/></svg>)";
    NSVGimage* image = nsvgParse(svg.data(), "px", 96.0f);
    expect(fatal(ne(image, static_cast<NSVGimage*>(nullptr))));
    expect(eq(image->width, 16.0f));
    expect(eq(image->height, 16.0f));
    expect(fatal(ne(image->shapes, static_cast<NSVGshape*>(nullptr))));

    const NSVGshape* s = image->shapes;
    expect(eq(static_cast<int>(s->fill.type), static_cast<int>(NSVG_PAINT_COLOR)));
    expect(eq(static_cast<int>(s->stroke.type), static_cast<int>(NSVG_PAINT_COLOR)));
    expect(eq(static_cast<int>(s->strokeLineCap), static_cast<int>(NSVG_CAP_ROUND)));
    expect(eq(static_cast<int>(s->strokeLineJoin), static_cast<int>(NSVG_JOIN_BEVEL)));
    expect(ne(static_cast<unsigned>(s->flags) & static_cast<unsigned>(NSVG_FLAGS_VISIBLE), 0u));

    NSVGrasterizer* rast = nsvgCreateRasterizer();
    expect(fatal(ne(rast, static_cast<NSVGrasterizer*>(nullptr))));
    std::vector<unsigned char> rgba(16 * 16 * 4, 0);
    nsvgRasterize(rast, image, 0.0f, 0.0f, 1.0f, rgba.data(), 16, 16, 16 * 4);

    // Center pixel (8, 8) should be opaque red; corner (0, 0) transparent.
    const std::size_t center = (8 * 16 + 8) * 4;
    expect(eq(static_cast<unsigned>(rgba[center + 0]), 255u));
    expect(eq(static_cast<unsigned>(rgba[center + 1]), 0u));
    expect(eq(static_cast<unsigned>(rgba[center + 2]), 0u));
    expect(eq(static_cast<unsigned>(rgba[center + 3]), 255u));
    expect(eq(static_cast<unsigned>(rgba[3]), 0u));

    nsvgDeleteRasterizer(rast);
    nsvgDelete(image);
}};

UTest gradient_and_duplicate_path{"linear gradient parsing and nsvgDuplicatePath", tag{"api"}, [] {
    std::string svg = R"(<svg xmlns="http://www.w3.org/2000/svg" width="20" height="20">)"
                      R"(<defs><linearGradient id="g" x1="0" y1="0" x2="1" y2="0" spreadMethod="repeat">)"
                      R"(<stop offset="0%" stop-color="#000000"/>)"
                      R"(<stop offset="100%" stop-color="#0000ff"/></linearGradient></defs>)"
                      R"svg(<path d="M2,2 L18,2 L18,18 L2,18 Z" fill="url(#g)" fill-rule="evenodd"/></svg>)svg";
    NSVGimage* image = nsvgParse(svg.data(), "px", 96.0f);
    expect(fatal(ne(image, static_cast<NSVGimage*>(nullptr))));
    expect(fatal(ne(image->shapes, static_cast<NSVGshape*>(nullptr))));
    expect(eq(static_cast<int>(image->shapes->fill.type), static_cast<int>(NSVG_PAINT_LINEAR_GRADIENT)));
    expect(eq(static_cast<int>(image->shapes->fillRule), static_cast<int>(NSVG_FILLRULE_EVENODD)));
    expect(fatal(ne(image->shapes->fill.gradient, static_cast<NSVGgradient*>(nullptr))));
    expect(eq(static_cast<int>(image->shapes->fill.gradient->spread), static_cast<int>(NSVG_SPREAD_REPEAT)));
    expect(eq(image->shapes->fill.gradient->nstops, 2));

    expect(fatal(ne(image->shapes->paths, static_cast<NSVGpath*>(nullptr))));
    NSVGpath* dup = nsvgDuplicatePath(image->shapes->paths);
    expect(fatal(ne(dup, static_cast<NSVGpath*>(nullptr))));
    expect(eq(dup->npts, image->shapes->paths->npts));
    expect(eq(dup->closed, image->shapes->paths->closed));
    // Attach duplicate into the shape's linked list so nsvgDelete frees it cleanly.
    dup->next = image->shapes->paths->next;
    image->shapes->paths->next = dup;

    nsvgDelete(image);
}};

UTest parse_from_file_roundtrip{"nsvgParseFromFile reads an SVG file from disk", tag{"api"}, [] {
    const auto path = std::filesystem::temp_directory_path() / "mwrap_nanosvg_test.svg";
    {
        std::ofstream out(path);
        out << R"(<svg xmlns="http://www.w3.org/2000/svg" width="8" height="8"><circle cx="4" cy="4" r="3" fill="#0000ff"/></svg>)";
    }
    NSVGimage* image = nsvgParseFromFile(path.string().c_str(), "px", 96.0f);
    std::error_code ec;
    std::filesystem::remove(path, ec);

    expect(fatal(ne(image, static_cast<NSVGimage*>(nullptr))));
    expect(eq(image->width, 8.0f));
    expect(eq(image->height, 8.0f));
    expect(ne(image->shapes, static_cast<NSVGshape*>(nullptr)));
    nsvgDelete(image);
}};
