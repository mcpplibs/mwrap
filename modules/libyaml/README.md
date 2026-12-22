# libyaml

[libyaml](https://github.com/yaml/libyaml) 0.2.7, built in: C library for parsing and emitting YAML 1.1 (MIT).
`compat.libyaml` builds the static C library (`YAML_DECLARE_STATIC`) with `config.h` kept strictly private across Linux,
macOS and Windows. Upstream record: [upstreams/libyaml](../../upstreams/libyaml/upstream.toml).

| Feature | Modules |
|---|---|
| `libyaml` | `import mcpplibs.mwrap.libyaml;`: `<yaml.h>` (`yaml_*`, `YAML_*`), re-exporting `mcpplibs.mwrap.libyaml.macros` |

All 11 `YAML_*_TAG` string macros live in `mcpplibs::mwrap::libyaml::macros`. Zero `macros.hpp` is needed.

```cpp
import std;
import mcpplibs.mwrap.libyaml;

int main() {
    std::println("libyaml {}", yaml_get_version_string());
}
```

## What to know

- **Module compatibility patch.** [patches/0001-std-headers-outside-extern-c.patch](patches/0001-std-headers-outside-extern-c.patch)
  includes the C standard headers `yaml.h` uses before its `extern "C"` block: inside it, GCC refuses a program that also
  imports `std` (conflicting language linkage).
- **Static library ABI.** `compat.libyaml` implies `staticlib` (`YAML_DECLARE_STATIC`) so Windows does not expect DLL
  imports.
- **Compat header test.** `compat.libyaml` is authored in this repository (plain upstream URL, not yet in `mcpp-index`)
  and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<yaml.h>` before `import mcpplibs.mwrap.libyaml;` names
  the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py libyaml`): version string/numbers, parser event stream and
document DOM loading, emitter round-trip back to YAML text, invalid YAML error path, `YAML_*_TAG` macros,
`tests/compat/`, header mix, and `quickstart` template. Export audit: [surface.toml](surface.toml). Template:
[templates/libyaml](../../templates/libyaml).
