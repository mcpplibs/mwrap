// mcpplibs.mwrap.nanosvg — NanoSVG 2026.07.09, single-header SVG parser and scanline rasterizer,
// as a C++23 module. Exports every global C type, enumerator and function from <nanosvg.h> and
// <nanosvgrast.h>, unchanged; no macro header is needed.
module;
#include <nanosvg.h>
#include <nanosvgrast.h>

export module mcpplibs.mwrap.nanosvg;

// types
export using ::NSVGfillRule;
export using ::NSVGflags;
export using ::NSVGgradient;
export using ::NSVGgradientStop;
export using ::NSVGimage;
export using ::NSVGlineCap;
export using ::NSVGlineJoin;
export using ::NSVGpaint;
export using ::NSVGpaintOrder;
export using ::NSVGpaintType;
export using ::NSVGpath;
export using ::NSVGrasterizer;
export using ::NSVGshape;
export using ::NSVGspreadType;

// enumerators
export using ::NSVG_CAP_BUTT;
export using ::NSVG_CAP_ROUND;
export using ::NSVG_CAP_SQUARE;
export using ::NSVG_FILLRULE_EVENODD;
export using ::NSVG_FILLRULE_NONZERO;
export using ::NSVG_FLAGS_VISIBLE;
export using ::NSVG_JOIN_BEVEL;
export using ::NSVG_JOIN_MITER;
export using ::NSVG_JOIN_ROUND;
export using ::NSVG_PAINT_COLOR;
export using ::NSVG_PAINT_FILL;
export using ::NSVG_PAINT_LINEAR_GRADIENT;
export using ::NSVG_PAINT_MARKERS;
export using ::NSVG_PAINT_NONE;
export using ::NSVG_PAINT_RADIAL_GRADIENT;
export using ::NSVG_PAINT_STROKE;
export using ::NSVG_PAINT_UNDEF;
export using ::NSVG_SPREAD_PAD;
export using ::NSVG_SPREAD_REFLECT;
export using ::NSVG_SPREAD_REPEAT;

// functions
export using ::nsvgCreateRasterizer;
export using ::nsvgDelete;
export using ::nsvgDeleteRasterizer;
export using ::nsvgDuplicatePath;
export using ::nsvgParse;
export using ::nsvgParseFromFile;
export using ::nsvgRasterize;
