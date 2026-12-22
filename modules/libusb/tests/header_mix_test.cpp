#include <libusb.h>

import std;
import mcpplibs.mwrap.libusb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <libusb.h> and module name the same entities", tag{"mix"}, [] {
    const libusb_version* v = libusb_get_version();
    expect(v != nullptr);
    expect(eq(v->major, std::uint16_t{1}));
    expect(eq(v->micro, std::uint16_t{30}));
}};
