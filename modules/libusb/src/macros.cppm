// mcpplibs.mwrap.libusb.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::libusb::macros (a named module cannot export a macro).
// Review every line: a macro that is not a constant expression needs `inline const`, one
// that is not a value at all moves to [skip] in surface.toml with its reason.
module;
#include <libusb.h>

namespace mwrap_libusb_capture {
inline constexpr auto value_LIBUSB_API_VERSION = (LIBUSB_API_VERSION);
inline constexpr auto value_LIBUSB_BT_CONTAINER_ID_SIZE = (LIBUSB_BT_CONTAINER_ID_SIZE);
inline constexpr auto value_LIBUSB_BT_PLATFORM_DESCRIPTOR_MIN_SIZE = (LIBUSB_BT_PLATFORM_DESCRIPTOR_MIN_SIZE);
inline constexpr auto value_LIBUSB_BT_SSPLUS_USB_DEVICE_CAPABILITY_SIZE = (LIBUSB_BT_SSPLUS_USB_DEVICE_CAPABILITY_SIZE);
inline constexpr auto value_LIBUSB_BT_SS_USB_DEVICE_CAPABILITY_SIZE = (LIBUSB_BT_SS_USB_DEVICE_CAPABILITY_SIZE);
inline constexpr auto value_LIBUSB_BT_USB_2_0_EXTENSION_SIZE = (LIBUSB_BT_USB_2_0_EXTENSION_SIZE);
inline constexpr auto value_LIBUSB_CONTROL_SETUP_SIZE = (LIBUSB_CONTROL_SETUP_SIZE);
inline constexpr auto value_LIBUSB_DEVICE_STRING_BYTES_MAX = (LIBUSB_DEVICE_STRING_BYTES_MAX);
inline constexpr auto value_LIBUSB_DT_BOS_MAX_SIZE = (LIBUSB_DT_BOS_MAX_SIZE);
inline constexpr auto value_LIBUSB_DT_BOS_SIZE = (LIBUSB_DT_BOS_SIZE);
inline constexpr auto value_LIBUSB_DT_CONFIG_SIZE = (LIBUSB_DT_CONFIG_SIZE);
inline constexpr auto value_LIBUSB_DT_DEVICE_CAPABILITY_SIZE = (LIBUSB_DT_DEVICE_CAPABILITY_SIZE);
inline constexpr auto value_LIBUSB_DT_DEVICE_SIZE = (LIBUSB_DT_DEVICE_SIZE);
inline constexpr auto value_LIBUSB_DT_ENDPOINT_AUDIO_SIZE = (LIBUSB_DT_ENDPOINT_AUDIO_SIZE);
inline constexpr auto value_LIBUSB_DT_ENDPOINT_SIZE = (LIBUSB_DT_ENDPOINT_SIZE);
inline constexpr auto value_LIBUSB_DT_HUB_NONVAR_SIZE = (LIBUSB_DT_HUB_NONVAR_SIZE);
inline constexpr auto value_LIBUSB_DT_INTERFACE_ASSOCIATION_SIZE = (LIBUSB_DT_INTERFACE_ASSOCIATION_SIZE);
inline constexpr auto value_LIBUSB_DT_INTERFACE_SIZE = (LIBUSB_DT_INTERFACE_SIZE);
inline constexpr auto value_LIBUSB_DT_SS_ENDPOINT_COMPANION_SIZE = (LIBUSB_DT_SS_ENDPOINT_COMPANION_SIZE);
inline constexpr auto value_LIBUSB_ENDPOINT_ADDRESS_MASK = (LIBUSB_ENDPOINT_ADDRESS_MASK);
inline constexpr auto value_LIBUSB_ENDPOINT_DIR_MASK = (LIBUSB_ENDPOINT_DIR_MASK);
inline constexpr auto value_LIBUSB_ERROR_COUNT = (LIBUSB_ERROR_COUNT);
inline constexpr auto value_LIBUSB_HOTPLUG_MATCH_ANY = (LIBUSB_HOTPLUG_MATCH_ANY);
inline constexpr auto value_LIBUSB_HOTPLUG_NO_FLAGS = (LIBUSB_HOTPLUG_NO_FLAGS);
inline constexpr auto value_LIBUSB_ISO_SYNC_TYPE_MASK = (LIBUSB_ISO_SYNC_TYPE_MASK);
inline constexpr auto value_LIBUSB_ISO_USAGE_TYPE_MASK = (LIBUSB_ISO_USAGE_TYPE_MASK);
inline constexpr auto value_LIBUSB_OPTION_WEAK_AUTHORITY = (LIBUSB_OPTION_WEAK_AUTHORITY);
inline constexpr auto value_LIBUSB_TRANSFER_TYPE_MASK = (LIBUSB_TRANSFER_TYPE_MASK);
}  // namespace mwrap_libusb_capture

#undef LIBUSB_API_VERSION
#undef LIBUSB_BT_CONTAINER_ID_SIZE
#undef LIBUSB_BT_PLATFORM_DESCRIPTOR_MIN_SIZE
#undef LIBUSB_BT_SSPLUS_USB_DEVICE_CAPABILITY_SIZE
#undef LIBUSB_BT_SS_USB_DEVICE_CAPABILITY_SIZE
#undef LIBUSB_BT_USB_2_0_EXTENSION_SIZE
#undef LIBUSB_CONTROL_SETUP_SIZE
#undef LIBUSB_DEVICE_STRING_BYTES_MAX
#undef LIBUSB_DT_BOS_MAX_SIZE
#undef LIBUSB_DT_BOS_SIZE
#undef LIBUSB_DT_CONFIG_SIZE
#undef LIBUSB_DT_DEVICE_CAPABILITY_SIZE
#undef LIBUSB_DT_DEVICE_SIZE
#undef LIBUSB_DT_ENDPOINT_AUDIO_SIZE
#undef LIBUSB_DT_ENDPOINT_SIZE
#undef LIBUSB_DT_HUB_NONVAR_SIZE
#undef LIBUSB_DT_INTERFACE_ASSOCIATION_SIZE
#undef LIBUSB_DT_INTERFACE_SIZE
#undef LIBUSB_DT_SS_ENDPOINT_COMPANION_SIZE
#undef LIBUSB_ENDPOINT_ADDRESS_MASK
#undef LIBUSB_ENDPOINT_DIR_MASK
#undef LIBUSB_ERROR_COUNT
#undef LIBUSB_HOTPLUG_MATCH_ANY
#undef LIBUSB_HOTPLUG_NO_FLAGS
#undef LIBUSB_ISO_SYNC_TYPE_MASK
#undef LIBUSB_ISO_USAGE_TYPE_MASK
#undef LIBUSB_OPTION_WEAK_AUTHORITY
#undef LIBUSB_TRANSFER_TYPE_MASK
#undef libusb_le16_to_cpu

export module mcpplibs.mwrap.libusb.macros;

export namespace mcpplibs::mwrap::libusb::macros {
inline constexpr auto LIBUSB_API_VERSION = mwrap_libusb_capture::value_LIBUSB_API_VERSION;
inline constexpr auto LIBUSB_BT_CONTAINER_ID_SIZE = mwrap_libusb_capture::value_LIBUSB_BT_CONTAINER_ID_SIZE;
inline constexpr auto LIBUSB_BT_PLATFORM_DESCRIPTOR_MIN_SIZE = mwrap_libusb_capture::value_LIBUSB_BT_PLATFORM_DESCRIPTOR_MIN_SIZE;
inline constexpr auto LIBUSB_BT_SSPLUS_USB_DEVICE_CAPABILITY_SIZE = mwrap_libusb_capture::value_LIBUSB_BT_SSPLUS_USB_DEVICE_CAPABILITY_SIZE;
inline constexpr auto LIBUSB_BT_SS_USB_DEVICE_CAPABILITY_SIZE = mwrap_libusb_capture::value_LIBUSB_BT_SS_USB_DEVICE_CAPABILITY_SIZE;
inline constexpr auto LIBUSB_BT_USB_2_0_EXTENSION_SIZE = mwrap_libusb_capture::value_LIBUSB_BT_USB_2_0_EXTENSION_SIZE;
inline constexpr auto LIBUSB_CONTROL_SETUP_SIZE = mwrap_libusb_capture::value_LIBUSB_CONTROL_SETUP_SIZE;
inline constexpr auto LIBUSB_DEVICE_STRING_BYTES_MAX = mwrap_libusb_capture::value_LIBUSB_DEVICE_STRING_BYTES_MAX;
inline constexpr auto LIBUSB_DT_BOS_MAX_SIZE = mwrap_libusb_capture::value_LIBUSB_DT_BOS_MAX_SIZE;
inline constexpr auto LIBUSB_DT_BOS_SIZE = mwrap_libusb_capture::value_LIBUSB_DT_BOS_SIZE;
inline constexpr auto LIBUSB_DT_CONFIG_SIZE = mwrap_libusb_capture::value_LIBUSB_DT_CONFIG_SIZE;
inline constexpr auto LIBUSB_DT_DEVICE_CAPABILITY_SIZE = mwrap_libusb_capture::value_LIBUSB_DT_DEVICE_CAPABILITY_SIZE;
inline constexpr auto LIBUSB_DT_DEVICE_SIZE = mwrap_libusb_capture::value_LIBUSB_DT_DEVICE_SIZE;
inline constexpr auto LIBUSB_DT_ENDPOINT_AUDIO_SIZE = mwrap_libusb_capture::value_LIBUSB_DT_ENDPOINT_AUDIO_SIZE;
inline constexpr auto LIBUSB_DT_ENDPOINT_SIZE = mwrap_libusb_capture::value_LIBUSB_DT_ENDPOINT_SIZE;
inline constexpr auto LIBUSB_DT_HUB_NONVAR_SIZE = mwrap_libusb_capture::value_LIBUSB_DT_HUB_NONVAR_SIZE;
inline constexpr auto LIBUSB_DT_INTERFACE_ASSOCIATION_SIZE = mwrap_libusb_capture::value_LIBUSB_DT_INTERFACE_ASSOCIATION_SIZE;
inline constexpr auto LIBUSB_DT_INTERFACE_SIZE = mwrap_libusb_capture::value_LIBUSB_DT_INTERFACE_SIZE;
inline constexpr auto LIBUSB_DT_SS_ENDPOINT_COMPANION_SIZE = mwrap_libusb_capture::value_LIBUSB_DT_SS_ENDPOINT_COMPANION_SIZE;
inline constexpr auto LIBUSB_ENDPOINT_ADDRESS_MASK = mwrap_libusb_capture::value_LIBUSB_ENDPOINT_ADDRESS_MASK;
inline constexpr auto LIBUSB_ENDPOINT_DIR_MASK = mwrap_libusb_capture::value_LIBUSB_ENDPOINT_DIR_MASK;
inline constexpr auto LIBUSB_ERROR_COUNT = mwrap_libusb_capture::value_LIBUSB_ERROR_COUNT;
inline constexpr auto LIBUSB_HOTPLUG_MATCH_ANY = mwrap_libusb_capture::value_LIBUSB_HOTPLUG_MATCH_ANY;
inline constexpr auto LIBUSB_HOTPLUG_NO_FLAGS = mwrap_libusb_capture::value_LIBUSB_HOTPLUG_NO_FLAGS;
inline constexpr auto LIBUSB_ISO_SYNC_TYPE_MASK = mwrap_libusb_capture::value_LIBUSB_ISO_SYNC_TYPE_MASK;
inline constexpr auto LIBUSB_ISO_USAGE_TYPE_MASK = mwrap_libusb_capture::value_LIBUSB_ISO_USAGE_TYPE_MASK;
inline constexpr auto LIBUSB_OPTION_WEAK_AUTHORITY = mwrap_libusb_capture::value_LIBUSB_OPTION_WEAK_AUTHORITY;
inline constexpr auto LIBUSB_TRANSFER_TYPE_MASK = mwrap_libusb_capture::value_LIBUSB_TRANSFER_TYPE_MASK;
inline constexpr auto libusb_le16_to_cpu = &::libusb_cpu_to_le16;
}  // namespace mcpplibs::mwrap::libusb::macros
