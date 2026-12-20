// mcpplibs.mwrap.giflib.macros — the macros of <gif_lib.h>, under their original names in
// mcpplibs::mwrap::giflib::macros (a named module cannot export a macro): the version, the result and error codes, the
// stamps, the extension codes and the disposal modes as constants, GIF_ASPECT_RATIO as a constexpr function.
module;
#include <gif_lib.h>

namespace mwrap_giflib_capture {
inline constexpr auto value_APPLICATION_EXT_FUNC_CODE = (APPLICATION_EXT_FUNC_CODE);
inline constexpr auto value_COMMENT_EXT_FUNC_CODE = (COMMENT_EXT_FUNC_CODE);
inline constexpr auto value_CONTINUE_EXT_FUNC_CODE = (CONTINUE_EXT_FUNC_CODE);
inline constexpr auto value_DISPOSAL_UNSPECIFIED = (DISPOSAL_UNSPECIFIED);
inline constexpr auto value_DISPOSE_BACKGROUND = (DISPOSE_BACKGROUND);
inline constexpr auto value_DISPOSE_DO_NOT = (DISPOSE_DO_NOT);
inline constexpr auto value_DISPOSE_PREVIOUS = (DISPOSE_PREVIOUS);
inline constexpr auto value_D_GIF_ERR_CLOSE_FAILED = (D_GIF_ERR_CLOSE_FAILED);
inline constexpr auto value_D_GIF_ERR_DATA_TOO_BIG = (D_GIF_ERR_DATA_TOO_BIG);
inline constexpr auto value_D_GIF_ERR_EOF_TOO_SOON = (D_GIF_ERR_EOF_TOO_SOON);
inline constexpr auto value_D_GIF_ERR_IMAGE_DEFECT = (D_GIF_ERR_IMAGE_DEFECT);
inline constexpr auto value_D_GIF_ERR_NOT_ENOUGH_MEM = (D_GIF_ERR_NOT_ENOUGH_MEM);
inline constexpr auto value_D_GIF_ERR_NOT_GIF_FILE = (D_GIF_ERR_NOT_GIF_FILE);
inline constexpr auto value_D_GIF_ERR_NOT_READABLE = (D_GIF_ERR_NOT_READABLE);
inline constexpr auto value_D_GIF_ERR_NO_COLOR_MAP = (D_GIF_ERR_NO_COLOR_MAP);
inline constexpr auto value_D_GIF_ERR_NO_IMAG_DSCR = (D_GIF_ERR_NO_IMAG_DSCR);
inline constexpr auto value_D_GIF_ERR_NO_SCRN_DSCR = (D_GIF_ERR_NO_SCRN_DSCR);
inline constexpr auto value_D_GIF_ERR_OPEN_FAILED = (D_GIF_ERR_OPEN_FAILED);
inline constexpr auto value_D_GIF_ERR_READ_FAILED = (D_GIF_ERR_READ_FAILED);
inline constexpr auto value_D_GIF_ERR_WRONG_RECORD = (D_GIF_ERR_WRONG_RECORD);
inline constexpr auto value_D_GIF_SUCCEEDED = (D_GIF_SUCCEEDED);
inline constexpr auto value_E_GIF_ERR_CLOSE_FAILED = (E_GIF_ERR_CLOSE_FAILED);
inline constexpr auto value_E_GIF_ERR_DATA_TOO_BIG = (E_GIF_ERR_DATA_TOO_BIG);
inline constexpr auto value_E_GIF_ERR_DISK_IS_FULL = (E_GIF_ERR_DISK_IS_FULL);
inline constexpr auto value_E_GIF_ERR_HAS_IMAG_DSCR = (E_GIF_ERR_HAS_IMAG_DSCR);
inline constexpr auto value_E_GIF_ERR_HAS_SCRN_DSCR = (E_GIF_ERR_HAS_SCRN_DSCR);
inline constexpr auto value_E_GIF_ERR_NOT_ENOUGH_MEM = (E_GIF_ERR_NOT_ENOUGH_MEM);
inline constexpr auto value_E_GIF_ERR_NOT_WRITEABLE = (E_GIF_ERR_NOT_WRITEABLE);
inline constexpr auto value_E_GIF_ERR_NO_COLOR_MAP = (E_GIF_ERR_NO_COLOR_MAP);
inline constexpr auto value_E_GIF_ERR_OPEN_FAILED = (E_GIF_ERR_OPEN_FAILED);
inline constexpr auto value_E_GIF_ERR_WRITE_FAILED = (E_GIF_ERR_WRITE_FAILED);
inline constexpr auto value_E_GIF_SUCCEEDED = (E_GIF_SUCCEEDED);
inline constexpr auto value_GIF87_STAMP = (GIF87_STAMP);
inline constexpr auto value_GIF89_STAMP = (GIF89_STAMP);
inline constexpr auto value_GIFLIB_MAJOR = (GIFLIB_MAJOR);
inline constexpr auto value_GIFLIB_MINOR = (GIFLIB_MINOR);
inline constexpr auto value_GIFLIB_RELEASE = (GIFLIB_RELEASE);
inline constexpr auto value_GIF_ERROR = (GIF_ERROR);
inline constexpr auto value_GIF_FONT_HEIGHT = (GIF_FONT_HEIGHT);
inline constexpr auto value_GIF_FONT_WIDTH = (GIF_FONT_WIDTH);
inline constexpr auto value_GIF_OK = (GIF_OK);
inline constexpr auto value_GIF_STAMP = (GIF_STAMP);
inline constexpr auto value_GIF_STAMP_LEN = (GIF_STAMP_LEN);
inline constexpr auto value_GIF_VERSION_POS = (GIF_VERSION_POS);
inline constexpr auto value_GRAPHICS_EXT_FUNC_CODE = (GRAPHICS_EXT_FUNC_CODE);
inline constexpr auto value_NO_TRANSPARENT_COLOR = (NO_TRANSPARENT_COLOR);
inline constexpr auto value_PLAINTEXT_EXT_FUNC_CODE = (PLAINTEXT_EXT_FUNC_CODE);
}  // namespace mwrap_giflib_capture

#undef APPLICATION_EXT_FUNC_CODE
#undef COMMENT_EXT_FUNC_CODE
#undef CONTINUE_EXT_FUNC_CODE
#undef DISPOSAL_UNSPECIFIED
#undef DISPOSE_BACKGROUND
#undef DISPOSE_DO_NOT
#undef DISPOSE_PREVIOUS
#undef D_GIF_ERR_CLOSE_FAILED
#undef D_GIF_ERR_DATA_TOO_BIG
#undef D_GIF_ERR_EOF_TOO_SOON
#undef D_GIF_ERR_IMAGE_DEFECT
#undef D_GIF_ERR_NOT_ENOUGH_MEM
#undef D_GIF_ERR_NOT_GIF_FILE
#undef D_GIF_ERR_NOT_READABLE
#undef D_GIF_ERR_NO_COLOR_MAP
#undef D_GIF_ERR_NO_IMAG_DSCR
#undef D_GIF_ERR_NO_SCRN_DSCR
#undef D_GIF_ERR_OPEN_FAILED
#undef D_GIF_ERR_READ_FAILED
#undef D_GIF_ERR_WRONG_RECORD
#undef D_GIF_SUCCEEDED
#undef E_GIF_ERR_CLOSE_FAILED
#undef E_GIF_ERR_DATA_TOO_BIG
#undef E_GIF_ERR_DISK_IS_FULL
#undef E_GIF_ERR_HAS_IMAG_DSCR
#undef E_GIF_ERR_HAS_SCRN_DSCR
#undef E_GIF_ERR_NOT_ENOUGH_MEM
#undef E_GIF_ERR_NOT_WRITEABLE
#undef E_GIF_ERR_NO_COLOR_MAP
#undef E_GIF_ERR_OPEN_FAILED
#undef E_GIF_ERR_WRITE_FAILED
#undef E_GIF_SUCCEEDED
#undef GIF87_STAMP
#undef GIF89_STAMP
#undef GIFLIB_MAJOR
#undef GIFLIB_MINOR
#undef GIFLIB_RELEASE
#undef GIF_ERROR
#undef GIF_FONT_HEIGHT
#undef GIF_FONT_WIDTH
#undef GIF_OK
#undef GIF_STAMP
#undef GIF_STAMP_LEN
#undef GIF_VERSION_POS
#undef GIF_ASPECT_RATIO
#undef GRAPHICS_EXT_FUNC_CODE
#undef NO_TRANSPARENT_COLOR
#undef PLAINTEXT_EXT_FUNC_CODE

export module mcpplibs.mwrap.giflib.macros;

export namespace mcpplibs::mwrap::giflib::macros {
inline constexpr auto APPLICATION_EXT_FUNC_CODE = mwrap_giflib_capture::value_APPLICATION_EXT_FUNC_CODE;
inline constexpr auto COMMENT_EXT_FUNC_CODE = mwrap_giflib_capture::value_COMMENT_EXT_FUNC_CODE;
inline constexpr auto CONTINUE_EXT_FUNC_CODE = mwrap_giflib_capture::value_CONTINUE_EXT_FUNC_CODE;
inline constexpr auto DISPOSAL_UNSPECIFIED = mwrap_giflib_capture::value_DISPOSAL_UNSPECIFIED;
inline constexpr auto DISPOSE_BACKGROUND = mwrap_giflib_capture::value_DISPOSE_BACKGROUND;
inline constexpr auto DISPOSE_DO_NOT = mwrap_giflib_capture::value_DISPOSE_DO_NOT;
inline constexpr auto DISPOSE_PREVIOUS = mwrap_giflib_capture::value_DISPOSE_PREVIOUS;
inline constexpr auto D_GIF_ERR_CLOSE_FAILED = mwrap_giflib_capture::value_D_GIF_ERR_CLOSE_FAILED;
inline constexpr auto D_GIF_ERR_DATA_TOO_BIG = mwrap_giflib_capture::value_D_GIF_ERR_DATA_TOO_BIG;
inline constexpr auto D_GIF_ERR_EOF_TOO_SOON = mwrap_giflib_capture::value_D_GIF_ERR_EOF_TOO_SOON;
inline constexpr auto D_GIF_ERR_IMAGE_DEFECT = mwrap_giflib_capture::value_D_GIF_ERR_IMAGE_DEFECT;
inline constexpr auto D_GIF_ERR_NOT_ENOUGH_MEM = mwrap_giflib_capture::value_D_GIF_ERR_NOT_ENOUGH_MEM;
inline constexpr auto D_GIF_ERR_NOT_GIF_FILE = mwrap_giflib_capture::value_D_GIF_ERR_NOT_GIF_FILE;
inline constexpr auto D_GIF_ERR_NOT_READABLE = mwrap_giflib_capture::value_D_GIF_ERR_NOT_READABLE;
inline constexpr auto D_GIF_ERR_NO_COLOR_MAP = mwrap_giflib_capture::value_D_GIF_ERR_NO_COLOR_MAP;
inline constexpr auto D_GIF_ERR_NO_IMAG_DSCR = mwrap_giflib_capture::value_D_GIF_ERR_NO_IMAG_DSCR;
inline constexpr auto D_GIF_ERR_NO_SCRN_DSCR = mwrap_giflib_capture::value_D_GIF_ERR_NO_SCRN_DSCR;
inline constexpr auto D_GIF_ERR_OPEN_FAILED = mwrap_giflib_capture::value_D_GIF_ERR_OPEN_FAILED;
inline constexpr auto D_GIF_ERR_READ_FAILED = mwrap_giflib_capture::value_D_GIF_ERR_READ_FAILED;
inline constexpr auto D_GIF_ERR_WRONG_RECORD = mwrap_giflib_capture::value_D_GIF_ERR_WRONG_RECORD;
inline constexpr auto D_GIF_SUCCEEDED = mwrap_giflib_capture::value_D_GIF_SUCCEEDED;
inline constexpr auto E_GIF_ERR_CLOSE_FAILED = mwrap_giflib_capture::value_E_GIF_ERR_CLOSE_FAILED;
inline constexpr auto E_GIF_ERR_DATA_TOO_BIG = mwrap_giflib_capture::value_E_GIF_ERR_DATA_TOO_BIG;
inline constexpr auto E_GIF_ERR_DISK_IS_FULL = mwrap_giflib_capture::value_E_GIF_ERR_DISK_IS_FULL;
inline constexpr auto E_GIF_ERR_HAS_IMAG_DSCR = mwrap_giflib_capture::value_E_GIF_ERR_HAS_IMAG_DSCR;
inline constexpr auto E_GIF_ERR_HAS_SCRN_DSCR = mwrap_giflib_capture::value_E_GIF_ERR_HAS_SCRN_DSCR;
inline constexpr auto E_GIF_ERR_NOT_ENOUGH_MEM = mwrap_giflib_capture::value_E_GIF_ERR_NOT_ENOUGH_MEM;
inline constexpr auto E_GIF_ERR_NOT_WRITEABLE = mwrap_giflib_capture::value_E_GIF_ERR_NOT_WRITEABLE;
inline constexpr auto E_GIF_ERR_NO_COLOR_MAP = mwrap_giflib_capture::value_E_GIF_ERR_NO_COLOR_MAP;
inline constexpr auto E_GIF_ERR_OPEN_FAILED = mwrap_giflib_capture::value_E_GIF_ERR_OPEN_FAILED;
inline constexpr auto E_GIF_ERR_WRITE_FAILED = mwrap_giflib_capture::value_E_GIF_ERR_WRITE_FAILED;
inline constexpr auto E_GIF_SUCCEEDED = mwrap_giflib_capture::value_E_GIF_SUCCEEDED;
inline constexpr auto GIF87_STAMP = mwrap_giflib_capture::value_GIF87_STAMP;
inline constexpr auto GIF89_STAMP = mwrap_giflib_capture::value_GIF89_STAMP;
inline constexpr auto GIFLIB_MAJOR = mwrap_giflib_capture::value_GIFLIB_MAJOR;
inline constexpr auto GIFLIB_MINOR = mwrap_giflib_capture::value_GIFLIB_MINOR;
inline constexpr auto GIFLIB_RELEASE = mwrap_giflib_capture::value_GIFLIB_RELEASE;
inline constexpr auto GIF_ERROR = mwrap_giflib_capture::value_GIF_ERROR;
inline constexpr auto GIF_FONT_HEIGHT = mwrap_giflib_capture::value_GIF_FONT_HEIGHT;
inline constexpr auto GIF_FONT_WIDTH = mwrap_giflib_capture::value_GIF_FONT_WIDTH;
inline constexpr auto GIF_OK = mwrap_giflib_capture::value_GIF_OK;
inline constexpr auto GIF_STAMP = mwrap_giflib_capture::value_GIF_STAMP;
inline constexpr auto GIF_STAMP_LEN = mwrap_giflib_capture::value_GIF_STAMP_LEN;
inline constexpr auto GIF_VERSION_POS = mwrap_giflib_capture::value_GIF_VERSION_POS;
inline constexpr auto GRAPHICS_EXT_FUNC_CODE = mwrap_giflib_capture::value_GRAPHICS_EXT_FUNC_CODE;
inline constexpr auto NO_TRANSPARENT_COLOR = mwrap_giflib_capture::value_NO_TRANSPARENT_COLOR;
inline constexpr auto PLAINTEXT_EXT_FUNC_CODE = mwrap_giflib_capture::value_PLAINTEXT_EXT_FUNC_CODE;


// GIF_ASPECT_RATIO(n): upstream's expression, unchanged — n + 15/64 (each argument evaluated once).
constexpr double GIF_ASPECT_RATIO(double n) noexcept { return n + 15.0 / 64.0; }
}  // namespace mcpplibs::mwrap::giflib::macros
