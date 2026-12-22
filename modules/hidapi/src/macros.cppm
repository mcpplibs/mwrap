// mcpplibs.mwrap.hidapi.macros — HID_API_* constants and HID_API_MAKE_VERSION from <hidapi.h>,
// under their original names in mcpplibs::mwrap::hidapi::macros (a named module cannot export a
// macro). Export/stringification helpers are listed under [skip] in surface.toml.
module;
#ifndef HID_API_NO_EXPORT_DEFINE
#define HID_API_NO_EXPORT_DEFINE
#endif
#include <hidapi.h>

namespace mwrap_hidapi_capture {
inline constexpr auto value_HID_API_MAX_NUM_INPUT_BUFFERS = (HID_API_MAX_NUM_INPUT_BUFFERS);
inline constexpr auto value_HID_API_MAX_REPORT_DESCRIPTOR_SIZE = (HID_API_MAX_REPORT_DESCRIPTOR_SIZE);
inline constexpr auto value_HID_API_VERSION = (HID_API_VERSION);
inline constexpr auto value_HID_API_VERSION_MAJOR = (HID_API_VERSION_MAJOR);
inline constexpr auto value_HID_API_VERSION_MINOR = (HID_API_VERSION_MINOR);
inline constexpr auto value_HID_API_VERSION_PATCH = (HID_API_VERSION_PATCH);
inline constexpr auto value_HID_API_VERSION_STR = (HID_API_VERSION_STR);
}  // namespace mwrap_hidapi_capture

#undef HID_API_MAX_NUM_INPUT_BUFFERS
#undef HID_API_MAX_REPORT_DESCRIPTOR_SIZE
#undef HID_API_VERSION
#undef HID_API_VERSION_MAJOR
#undef HID_API_VERSION_MINOR
#undef HID_API_VERSION_PATCH
#undef HID_API_VERSION_STR
#undef HID_API_MAKE_VERSION

export module mcpplibs.mwrap.hidapi.macros;

export namespace mcpplibs::mwrap::hidapi::macros {
inline constexpr auto HID_API_MAX_NUM_INPUT_BUFFERS = mwrap_hidapi_capture::value_HID_API_MAX_NUM_INPUT_BUFFERS;
inline constexpr auto HID_API_MAX_REPORT_DESCRIPTOR_SIZE = mwrap_hidapi_capture::value_HID_API_MAX_REPORT_DESCRIPTOR_SIZE;
inline constexpr auto HID_API_VERSION = mwrap_hidapi_capture::value_HID_API_VERSION;
inline constexpr auto HID_API_VERSION_MAJOR = mwrap_hidapi_capture::value_HID_API_VERSION_MAJOR;
inline constexpr auto HID_API_VERSION_MINOR = mwrap_hidapi_capture::value_HID_API_VERSION_MINOR;
inline constexpr auto HID_API_VERSION_PATCH = mwrap_hidapi_capture::value_HID_API_VERSION_PATCH;
inline constexpr auto HID_API_VERSION_STR = mwrap_hidapi_capture::value_HID_API_VERSION_STR;

inline constexpr int HID_API_MAKE_VERSION(int mj, int mn, int p) noexcept {
    return (mj << 24) | (mn << 8) | p;
}
}  // namespace mcpplibs::mwrap::hidapi::macros
