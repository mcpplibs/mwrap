# gumbo

[gumbo-parser](https://github.com/google/gumbo-parser) 0.10.1, built in: pure C99 HTML5 parsing
library (Apache-2.0). Upstream record: [upstreams/gumbo](../../upstreams/gumbo/upstream.toml).

| Feature | Modules |
|---|---|
| `gumbo` | `import mcpplibs.mwrap.gumbo;`: `<gumbo.h>` |

No `macros.hpp` or `.macros` module is needed (zero public macros).

```cpp
import std;
import mcpplibs.mwrap.gumbo;

int main() {
    GumboOutput* out = gumbo_parse("<!doctype html><html><head><title>Hi</title></head><body><p>ok</p></body></html>");
    std::println("gumbo root tag: {}", gumbo_normalized_tagname(out->root->v.element.tag));
    gumbo_destroy_output(&kGumboDefaultOptions, out);
}
```

## What to know

- **The upstream is archived.** Google archived `google/gumbo-parser`; 0.10.1 is its last release. It
  remains a widely known dependency-free HTML5 parser in C99. The collection maintains the module
  wrapper only: it keeps no fork and makes no new upstream releases.
- **Zero dependencies.** Compiles the 11 C99 files under `src/`. On Windows, `visualc/include`
  supplies the bundled `strings.h` shim (kept private via `private_include_dirs`).
- **Compat header test.** `compat.gumbo` is authored in this repository (plain upstream URL, not
  yet in `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<gumbo.h>` before
  `import mcpplibs.mwrap.gumbo;` names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py gumbo`): HTML5 parsing, tag lookup,
attribute lookup, `tests/compat/`, header mix, and `quickstart` template. Export audit:
[surface.toml](surface.toml). Template: [templates/gumbo](../../templates/gumbo).
