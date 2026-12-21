# rapidcsv

[rapidcsv](https://github.com/d99kris/rapidcsv) 9.07, built in: a lightweight header-only C++ CSV parser with typed
column, row and cell access, custom separators, comments and converters. `compat.rapidcsv` exposes `src/rapidcsv.h`
(BSD-3-Clause) with zero dependencies, and `rapidcsv.cppm` makes it a pure C++23 module.
Upstream record: [upstreams/rapidcsv](../../upstreams/rapidcsv/upstream.toml).

| Feature | Modules |
|---|---|
| `rapidcsv` | `import mcpplibs.mwrap.rapidcsv;`: `src/rapidcsv.h` (namespace `rapidcsv`, no macro header) |

```cpp
import std;
import mcpplibs.mwrap.rapidcsv;

int main() {
    std::istringstream csv{"name,score\nalice,95\nbob,88\n"};
    rapidcsv::Document doc{csv};
    std::println("{} -> {}", doc.GetCell<std::string>("name", 0), doc.GetCell<int>("score", 0));
}
```

## What to know

- **Zero macro header.** `rapidcsv.h` defines no public macros, so everything is exported through
  `import mcpplibs.mwrap.rapidcsv;`.
- **Every `#include` before the first `import`.** Including `<rapidcsv.h>` alongside the module names the same
  `rapidcsv` entities ([the header-mix test](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py rapidcsv`): stream parsing, typed column/row/cell access,
custom delimiter/comment/row-label handling, mutate and save round trip, and header mix.
Export audit: [surface.toml](surface.toml). Template: [templates/rapidcsv](../../templates/rapidcsv).
