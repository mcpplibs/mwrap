import std;
import mcpplibs.mwrap.hidapi;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest hidapi_basic_api{"hidapi reports version, initializes, enumerates safely, and exits", tag{"hidapi"}, [] {
    using namespace mcpplibs::mwrap::hidapi::macros;
    expect(eq(HID_API_VERSION_MAJOR, 0));
    expect(eq(HID_API_VERSION_MINOR, 16));
    expect(eq(HID_API_VERSION_PATCH, 0));
    expect(eq(HID_API_VERSION, HID_API_MAKE_VERSION(0, 16, 0)));
    expect(eq(std::string_view{HID_API_VERSION_STR}, std::string_view{"0.16.0"}));

    const hid_api_version* v = hid_version();
    expect(v != nullptr);
    expect(eq(v->major, 0));
    expect(eq(v->minor, 16));
    expect(eq(v->patch, 0));
    expect(eq(std::string_view{hid_version_str()}, std::string_view{"0.16.0"}));

    expect(eq(hid_init(), 0));
    hid_device_info* devs = hid_enumerate(0, 0);
    if (devs != nullptr) {
        hid_free_enumeration(devs);
    }
    expect(eq(hid_exit(), 0));
}};
