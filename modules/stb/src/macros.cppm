// mcpplibs.mwrap.stb.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::stb::macros (a named module cannot export a macro).
// Review every line: a macro that is not a constant expression needs `inline const`, one
// that is not a value at all moves to [skip] in surface.toml with its reason.
module;
#include <stb_image.h>
#include <stb_image_write.h>
#include <stb_truetype.h>
#include <stb_rect_pack.h>
#define STB_VORBIS_HEADER_ONLY
#include <stb_vorbis.c>
#undef STB_VORBIS_HEADER_ONLY
#include <stb_dxt.h>
#include <stb_perlin.h>

namespace mwrap_stb_capture {
inline constexpr auto value_STBI_VERSION = (STBI_VERSION);
inline constexpr auto value_STBTT_MACSTYLE_BOLD = (STBTT_MACSTYLE_BOLD);
inline constexpr auto value_STBTT_MACSTYLE_DONTCARE = (STBTT_MACSTYLE_DONTCARE);
inline constexpr auto value_STBTT_MACSTYLE_ITALIC = (STBTT_MACSTYLE_ITALIC);
inline constexpr auto value_STBTT_MACSTYLE_NONE = (STBTT_MACSTYLE_NONE);
inline constexpr auto value_STBTT_MACSTYLE_UNDERSCORE = (STBTT_MACSTYLE_UNDERSCORE);
inline constexpr auto value_STB_DXT_DITHER = (STB_DXT_DITHER);
inline constexpr auto value_STB_DXT_HIGHQUAL = (STB_DXT_HIGHQUAL);
inline constexpr auto value_STB_DXT_NORMAL = (STB_DXT_NORMAL);
using value_stbtt_vertex_type = stbtt_vertex_type;
template <class T> constexpr auto point_size(T x) { return STBTT_POINT_SIZE(x); }
}  // namespace mwrap_stb_capture

#undef STBI_VERSION
#undef STBTT_MACSTYLE_BOLD
#undef STBTT_MACSTYLE_DONTCARE
#undef STBTT_MACSTYLE_ITALIC
#undef STBTT_MACSTYLE_NONE
#undef STBTT_MACSTYLE_UNDERSCORE
#undef STB_DXT_DITHER
#undef STB_DXT_HIGHQUAL
#undef STB_DXT_NORMAL
#undef stbtt_vertex_type
#undef STBTT_POINT_SIZE

export module mcpplibs.mwrap.stb.macros;

export namespace mcpplibs::mwrap::stb::macros {
inline constexpr auto STBI_VERSION = mwrap_stb_capture::value_STBI_VERSION;
inline constexpr auto STBTT_MACSTYLE_BOLD = mwrap_stb_capture::value_STBTT_MACSTYLE_BOLD;
inline constexpr auto STBTT_MACSTYLE_DONTCARE = mwrap_stb_capture::value_STBTT_MACSTYLE_DONTCARE;
inline constexpr auto STBTT_MACSTYLE_ITALIC = mwrap_stb_capture::value_STBTT_MACSTYLE_ITALIC;
inline constexpr auto STBTT_MACSTYLE_NONE = mwrap_stb_capture::value_STBTT_MACSTYLE_NONE;
inline constexpr auto STBTT_MACSTYLE_UNDERSCORE = mwrap_stb_capture::value_STBTT_MACSTYLE_UNDERSCORE;
inline constexpr auto STB_DXT_DITHER = mwrap_stb_capture::value_STB_DXT_DITHER;
inline constexpr auto STB_DXT_HIGHQUAL = mwrap_stb_capture::value_STB_DXT_HIGHQUAL;
inline constexpr auto STB_DXT_NORMAL = mwrap_stb_capture::value_STB_DXT_NORMAL;
using stbtt_vertex_type = mwrap_stb_capture::value_stbtt_vertex_type;

// STBTT_POINT_SIZE(x) is (-(x)): stbtt_ScaleForPixelHeight and the font sizes of the packing
// calls read a negative size as points (an em height) rather than pixels.
template <class T> constexpr auto STBTT_POINT_SIZE(T x) { return mwrap_stb_capture::point_size(x); }
}  // namespace mcpplibs::mwrap::stb::macros
