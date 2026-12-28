#include <string_view>

#ifdef __linux__
#include <libdecor.h>
#include <wayland-client-core.h>
#include <wayland-cursor.h>
#include <wayland-egl.h>
#include <wayland-version.h>
#include <xkbcommon/xkbcommon-compose.h>
#include <xkbcommon/xkbcommon.h>

#include "xdg-shell-client-protocol.h"
#endif

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest headers{"the headers are there, and ask for no library", tag{"compat"}, [] {
#ifdef __linux__
    expect(eq(std::string_view{WAYLAND_VERSION}, "1.24.0"));
    expect(eq(wl_fixed_from_int(3), 768));
    expect(eq(int{XKB_KEY_Escape}, 0xff1b));
    expect(ne(int{LIBDECOR_WINDOW_STATE_ACTIVE}, 0));
#else
    skip("Wayland is Linux's");
#endif
}};

UTest protocols{"a protocol's tables are linked, and name the core protocol's", tag{"compat"}, [] {
#ifdef __linux__
    expect(eq(std::string_view{xdg_wm_base_interface.name}, "xdg_wm_base"));
    expect(eq(std::string_view{wl_compositor_interface.name}, "wl_compositor"));
    expect(gt(xdg_toplevel_interface.method_count, 0));
#else
    skip("Wayland is Linux's");
#endif
}};
