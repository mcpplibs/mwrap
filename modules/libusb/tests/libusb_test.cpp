import std;
import mcpplibs.mwrap.libusb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest libusb_basic_api{"libusb reports version, initializes safely, and checks inline helpers", tag{"libusb"}, [] {
    using namespace mcpplibs::mwrap::libusb::macros;
    expect(LIBUSB_API_VERSION >= 0x0100010A);
    expect(eq(libusb_le16_to_cpu(0x1234), std::uint16_t{0x1234}));
    expect(eq(libusb_cpu_to_le16(0x5678), std::uint16_t{0x5678}));

    const libusb_version* v = libusb_get_version();
    expect(v != nullptr);
    expect(eq(v->major, std::uint16_t{1}));
    expect(eq(v->minor, std::uint16_t{0}));
    expect(eq(v->micro, std::uint16_t{30}));
    expect(std::string_view{libusb_strerror(LIBUSB_SUCCESS)}.size() > 0);

    libusb_context* ctx = nullptr;
    int rc = libusb_init_context(&ctx, nullptr, 0);
    if (rc == LIBUSB_SUCCESS && ctx != nullptr) {
        libusb_device** list = nullptr;
        auto n = libusb_get_device_list(ctx, &list);
        if (n >= 0 && list != nullptr) {
            libusb_free_device_list(list, 1);
        }
        libusb_exit(ctx);
    }
}};
