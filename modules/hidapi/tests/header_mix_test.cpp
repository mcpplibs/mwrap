#ifndef HID_API_NO_EXPORT_DEFINE
#define HID_API_NO_EXPORT_DEFINE
#endif
#include <hidapi.h>

import std;
import mcpplibs.mwrap.hidapi;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <hidapi.h> and module name the same entities", tag{"mix"}, [] {
    const hid_api_version* v = hid_version();
    expect(v != nullptr);
    expect(eq(v->major, 0));
    expect(eq(v->minor, 16));
}};
