#include <hidapi.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.hidapi reports its version and exits cleanly", tag{"compat"}, [] {
    const struct hid_api_version* v = hid_version();
    expect(v != nullptr);
    expect(eq(v->major, 0));
    expect(eq(v->minor, 16));
    expect(eq(hid_init(), 0));
    expect(eq(hid_exit(), 0));
}};
