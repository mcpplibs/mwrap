# hidapi

[HIDAPI](https://github.com/libusb/hidapi) 0.16.0, built in: cross-platform C library for
communicating with USB and Bluetooth HID devices (BSD-3-Clause option). Upstream record:
[upstreams/hidapi](../../upstreams/hidapi/upstream.toml).

| Feature | Modules |
|---|---|
| `hidapi` | `import mcpplibs.mwrap.hidapi;`: `<hidapi.h>`, re-exporting `mcpplibs.mwrap.hidapi.macros` |

`HID_API_*` constants and `HID_API_MAKE_VERSION(mj, mn, p)` live in
`mcpplibs::mwrap::hidapi::macros` (no `macros.hpp` is needed).

```cpp
import std;
import mcpplibs.mwrap.hidapi;

int main() {
    const auto* ver = hid_version();
    std::println("hidapi {}.{}.{} ({})", ver->major, ver->minor, ver->patch, hid_version_str());
}
```

## What to know

- **libudev on Linux is libudev-zero.** `compat.libudev` builds a shared `libudev.so.1` from libudev-zero, which stands in
  for the system's libudev for the whole process; hotplug monitoring is more limited than with systemd's.
- **Platform backends.** Linux compiles `linux/hid.c` (hidraw) against `compat.libudev`
  (`libudev-zero` 1.0.5, adopted from `mcpp-index` into `mcpp/index/owned.toml`, ISC) and
  `-lpthread`. macOS compiles `mac/hid.c` against `IOKit` and `CoreFoundation`. Windows compiles
  `windows/hid.c` and `windows/hidapi_descriptor_reconstruct.c` with `HIDAPI_CMAKE_V0_BUILD` and
  `HID_API_NO_EXPORT_DEFINE` (static build).
- **Compat header test.** `compat.hidapi` is authored in this repository (plain upstream URL, not
  yet in `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<hidapi.h>` before
  `import mcpplibs.mwrap.hidapi;` names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py hidapi`): version/macro checks, `hid_init` /
`hid_exit`, `hid_enumerate(0, 0)` (safe with zero devices attached in headless CI), `tests/compat/`,
header mix, and `quickstart` template. Export audit: [surface.toml](surface.toml). Template:
[templates/hidapi](../../templates/hidapi).
