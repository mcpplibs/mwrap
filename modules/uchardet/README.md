# uchardet

[uchardet](https://gitlab.freedesktop.org/uchardet/uchardet) 0.0.8, built in: encoding detector
library ported from Mozilla universal charset detector (MPL-1.1 / GPL-2.0-or-later /
LGPL-2.1-or-later). Upstream record: [upstreams/uchardet](../../upstreams/uchardet/upstream.toml).

| Feature | Modules |
|---|---|
| `uchardet` | `import mcpplibs.mwrap.uchardet;`: `<uchardet.h>` |

No `macros.hpp` or `.macros` module is needed (zero public macros).

```cpp
import std;
import mcpplibs.mwrap.uchardet;

int main() {
    uchardet_t ud = uchardet_new();
    const char text[] = "你好，世界！こんにちは世界";
    uchardet_handle_data(ud, text, sizeof(text) - 1);
    uchardet_data_end(ud);
    std::println("detected charset: {}", uchardet_get_charset(ud));
    uchardet_delete(ud);
}
```

## What to know

- **Zero dependencies.** Compiles `src/*.cpp` and `src/LangModels/*.cpp` directly into a static
  library.
- **Module compatibility patch.**
  [patches/0001-std-header-outside-extern-c.patch](patches/0001-std-header-outside-extern-c.patch)
  moves `#include <stddef.h>` outside `extern "C"` in `src/uchardet.h` for GCC 16 compatibility.
- **Compat header test.** `compat.uchardet` is authored in this repository (plain upstream URL, not
  yet in `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<uchardet.h>` before
  `import mcpplibs.mwrap.uchardet;` names the same entities
  ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py uchardet`): UTF-8 / ASCII detection, reset,
`tests/compat/`, header mix, and `quickstart` template. Export audit: [surface.toml](surface.toml).
Template: [templates/uchardet](../../templates/uchardet).
