#include <libusb.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.libusb reports its version", tag{"compat"}, [] {
    const struct libusb_version* v = libusb_get_version();
    expect(v != nullptr);
    expect(eq(v->major, std::uint16_t{1}));
    expect(eq(v->minor, std::uint16_t{0}));
    expect(eq(v->micro, std::uint16_t{30}));
}};
