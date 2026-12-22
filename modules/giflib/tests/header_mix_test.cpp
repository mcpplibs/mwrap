// A unit that includes <gif_lib.h> and imports the module: every #include before the first import. The header's
// macros are active here.
#include <gif_lib.h>
import mcpplibs.mwrap.giflib;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_header_mix{"the header and the module name the same entities", tag{"header-mix"}, [] {
    const GifColorType colours[2] = {{0, 0, 0}, {255, 255, 255}};
    ColorMapObject* map = GifMakeMapObject(2, colours);
    expect(map != nullptr && map->ColorCount == 2);
    GifFreeMapObject(map);
    expect(eq(GIFLIB_MAJOR, 5));
    expect(eq(GIF_ASPECT_RATIO(0), 15.0 / 64.0));
}};
