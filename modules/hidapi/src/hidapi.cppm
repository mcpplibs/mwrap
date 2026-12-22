// mcpplibs.mwrap.hidapi — HIDAPI cross-platform USB/Bluetooth HID C library, as a C module.
// Every exported name is the upstream global, unchanged; the macros are in the .macros module,
// re-exported here.
module;
#ifndef HID_API_NO_EXPORT_DEFINE
#define HID_API_NO_EXPORT_DEFINE
#endif
#include <hidapi.h>

export module mcpplibs.mwrap.hidapi;

export import mcpplibs.mwrap.hidapi.macros;

// types
export using ::hid_api_version;
export using ::hid_bus_type;
export using ::hid_device;
export using ::hid_device_;
export using ::hid_device_info;

// enumerators
export using ::HID_API_BUS_BLUETOOTH;
export using ::HID_API_BUS_I2C;
export using ::HID_API_BUS_SPI;
export using ::HID_API_BUS_UNKNOWN;
export using ::HID_API_BUS_USB;
export using ::HID_API_BUS_VIRTUAL;

// functions
export using ::hid_close;
export using ::hid_enumerate;
export using ::hid_error;
export using ::hid_exit;
export using ::hid_free_enumeration;
export using ::hid_get_device_info;
export using ::hid_get_feature_report;
export using ::hid_get_indexed_string;
export using ::hid_get_input_report;
export using ::hid_get_manufacturer_string;
export using ::hid_get_product_string;
export using ::hid_get_report_descriptor;
export using ::hid_get_serial_number_string;
export using ::hid_init;
export using ::hid_is_read_interrupted;
export using ::hid_open;
export using ::hid_open_path;
export using ::hid_read;
export using ::hid_read_clear_interrupt;
export using ::hid_read_error;
export using ::hid_read_interrupt;
export using ::hid_read_timeout;
export using ::hid_send_feature_report;
export using ::hid_send_output_report;
export using ::hid_set_nonblocking;
export using ::hid_set_num_input_buffers;
export using ::hid_version;
export using ::hid_version_str;
export using ::hid_write;
