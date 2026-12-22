#include <nanosvg.h>
#include <nanosvgrast.h>

import std;
import mcpplibs.mwrap.nanosvg;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw nanosvg headers and module name the same entities", tag{"header mix"}, [] {
    std::string svg = R"(<svg xmlns="http://www.w3.org/2000/svg" width="4" height="4"><rect width="4" height="4" fill="#ffffff"/></svg>)";
    NSVGimage* image = nsvgParse(svg.data(), "px", 96.0f);
    expect(fatal(ne(image, static_cast<NSVGimage*>(nullptr))));
    expect(eq(image->width, 4.0f));
    NSVGrasterizer* rast = nsvgCreateRasterizer();
    expect(fatal(ne(rast, static_cast<NSVGrasterizer*>(nullptr))));
    nsvgDeleteRasterizer(rast);
    nsvgDelete(image);
}};
