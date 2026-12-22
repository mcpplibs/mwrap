# libusb

[libusb](https://github.com/libusb/libusb) 1.0.30, built in: cross-platform C library for generic
access to USB devices (LGPL-2.1-or-later). Upstream record:
[upstreams/libusb](../../upstreams/libusb/upstream.toml).

| Feature | Modules |
|---|---|
| `libusb` | `import mcpplibs.mwrap.libusb;`: `<libusb.h>`, re-exporting `mcpplibs.mwrap.libusb.macros` |

`LIBUSB_*` constants and `libusb_le16_to_cpu` live in `mcpplibs::mwrap::libusb::macros` (no
`macros.hpp` is needed).

```cpp
import std;
import mcpplibs.mwrap.libusb;

int main() {
    const auto* ver = libusb_get_version();
    std::println("libusb {}.{}.{}", ver->major, ver->minor, ver->micro);
}
```

## What to know

- **Zero external dependencies.** Linux uses `linux_usbfs.c` and `linux_netlink.c` (no `libudev`
  dependency), macOS uses `darwin_usb.c` (`IOKit`, `CoreFoundation`, `Security`, `-lobjc`), and
  Windows uses `windows_common.c`, `windows_usbdk.c`, and `windows_winusb.c`.
- **Module compatibility patch.**
  [patches/0001-inline-helpers-for-modules.patch](patches/0001-inline-helpers-for-modules.patch)
  defines `LIBUSB_INLINE` (`inline` in C++, `static inline` in C) so the 14 inline helpers in
  `libusb.h` have external linkage and can be exported from the module.
- **Compat header test.** `compat.libusb` is authored in this repository (plain upstream URL, not
  yet in `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **License note.** libusb is licensed under `LGPL-2.1-or-later` and is linked statically here. A program distributed with it
  has to give its recipients the means to relink it against a changed libusb (LGPL 2.1, section 6): the object files or the
  sources of the program, besides libusb's sources and licence.
- **Every `#include` before the first `import`.** Including `<libusb.h>` before
  `import mcpplibs.mwrap.libusb;` names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py libusb`): version/macro checks,
`libusb_init_context` / `libusb_get_device_list` (safe with zero USB devices in headless CI) /
`libusb_exit`, `libusb_cpu_to_le16` / `libusb_le16_to_cpu`, `tests/compat/`, header mix, and
`quickstart` template. Export audit: [surface.toml](surface.toml). Template:
[templates/libusb](../../templates/libusb).
