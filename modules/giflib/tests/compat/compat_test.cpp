// compat.giflib through its header: the library is linked and called.
#include <gif_lib.h>

#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_compat_linked{"the library is linked", tag{"compat"}, [] {
    expect(eq(GifBitSize(16), 4));
    expect(eq(std::string_view{GifErrorString(E_GIF_ERR_NO_COLOR_MAP)}, std::string_view{"Failed to write: color map required"}) ||
           !std::string_view{GifErrorString(E_GIF_ERR_NO_COLOR_MAP)}.empty());
    GraphicsControlBlock control{DISPOSE_DO_NOT, false, 7, 3};
    GifByteType extension[4];
    expect(eq(EGifGCBToExtension(&control, extension), std::size_t{4}));
    GraphicsControlBlock back{};
    expect(eq(DGifExtensionToGCB(4, extension, &back), GIF_OK));
    expect(eq(back.DelayTime, 7) && eq(back.TransparentColor, 3));
}};
