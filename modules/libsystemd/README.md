# libsystemd

The public client library of systemd: service readiness and watchdog notification, the journal, the sd-bus D-Bus
library, the sd-event loop, device and login information, JSON, Varlink and 128-bit IDs. LGPL-2.1-or-later.

- Feature: `libsystemd`. Platforms: Linux only, with glibc.
- Module: `import mcpplibs.mwrap.libsystemd;`
- `compat.libsystemd` builds `libsystemd.so.0` from the release with systemd's own Meson build and deploys it beside
  the program. Meson, Ninja, gperf, pkg-config, a Python with Jinja2 and the compiler are installed by xlings for
  the build: nothing has to be installed by hand.
- xz, lz4 and zstd are loaded at run time, from the system, to read compressed journal files.
- Constants are in `mcpplibs::mwrap::libsystemd::macros`, with `sd_id128_in_set` and `sd_bus_error_has_names` as
  functions.
- The `static inline` functions of the headers (`sd_id128_equal`, the `*_unrefp` ones for `_cleanup_`, ...) are
  functions of `mcpplibs::mwrap::libsystemd`.
- The macros that cannot be functions (sd-bus vtables, `SD_JSON_BUILD_*` and the `-bo` calls, `SD_VARLINK_DEFINE_*`,
  `SD_ID128_MAKE`, the `FOREACH` loops): `#include <mwrap/libsystemd/macros.hpp>`.

```cpp
import mcpplibs.mwrap.libsystemd;

sd_notify(0, "READY=1");

sd_event* loop = nullptr;
if (sd_event_default(&loop) >= 0) {
    // sd_event_add_io, sd_event_add_time_relative, sd_event_add_signal
    sd_event_loop(loop);
    sd_event_unref(loop);
}
```
