# yyjson

[yyjson](https://github.com/ibireme/yyjson) 0.13.0, built in: a high-performance ANSI C JSON reader and writer with
immutable and mutable DOM APIs, JSON Pointer, JSON Patch / Merge Patch, and optional JSON5 flags. `compat.yyjson`
compiles `src/yyjson.c` (MIT) from the release archive with zero dependencies, and these units make it a module.
Upstream record: [upstreams/yyjson](../../upstreams/yyjson/upstream.toml).

| Feature | Modules |
|---|---|
| `yyjson` | `import mcpplibs.mwrap.yyjson;`: `src/yyjson.h`, re-exporting `mcpplibs.mwrap.yyjson.macros` |

The 43 external functions and 28 types are exported unchanged in the global namespace. The 66 `static const` flags and
error codes (`YYJSON_READ_*`, `YYJSON_WRITE_*`, `YYJSON_PTR_ERR_*`, `YYJSON_PATCH_*`) and the 292 `static inline`
functions (`yyjson_read`, `yyjson_write`, `yyjson_obj_get`, `yyjson_mut_*`, …) have internal linkage in C++ and live
under their original names in `mcpplibs::mwrap::yyjson` (implemented in `yyjson_inline.cpp`).

The portable value macros (`YYJSON_VERSION_*`, `YYJSON_TYPE_*`, `YYJSON_SUBTYPE_*`, `YYJSON_WRITE_FP_TO_FLOAT`, …) and
`YYJSON_WRITE_FP_TO_FIXED` live in `mcpplibs::mwrap::yyjson::macros`. The four `for` loop macros (`yyjson_arr_foreach`,
`yyjson_obj_foreach`, `yyjson_mut_arr_foreach`, `yyjson_mut_obj_foreach`) stay macros in `<mwrap/yyjson/macros.hpp>`
without including `<yyjson.h>` (`unsafe_yyjson_get_first` / `unsafe_yyjson_get_next` are exported from
`mcpplibs::mwrap::yyjson` to back them); prefer the pure-module `yyjson_*_iter_*` APIs to avoid headers altogether.
Include `<mwrap/yyjson/macros.hpp>` before the first `import` only when calling the loop macros.

```cpp
import std;
import mcpplibs.mwrap.yyjson;

using namespace mcpplibs::mwrap::yyjson;
using namespace mcpplibs::mwrap::yyjson::macros;

int main() {
    constexpr std::string_view json = R"({"name":"yyjson","fast":true,"stars":4000})";
    yyjson_doc *doc = yyjson_read(json.data(), json.size(), YYJSON_READ_NOFLAG);
    yyjson_val *root = yyjson_doc_get_root(doc);
    std::println("{} {}", yyjson_get_str(yyjson_obj_get(root, "name")), yyjson_get_int(yyjson_obj_get(root, "stars")));
    yyjson_doc_free(doc);
}
```

## What to know

- **Use `using namespace mcpplibs::mwrap::yyjson;`.** Most of yyjson's public API is `static inline` (`yyjson_api_inline`),
  and its flags/codes are `static const`, so they are exposed in `mcpplibs::mwrap::yyjson` rather than global scope.
- **Compiler/build macros are skipped.** `YYJSON_DISABLE_*`, `YYJSON_GCC_VER`, `YYJSON_MSC_VER`, `yyjson_api`,
  `yyjson_likely`, and internal header helpers are omitted from `macros` because they vary by toolchain or are not values.
- **Every `#include` before the first `import`.** Including `<yyjson.h>` (or `<mwrap/yyjson/macros.hpp>`) alongside the
  module shares the same types and external functions ([the header-mix test](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py yyjson`): parsing, immutable/mutable round trip, JSON5, JSON
Pointer and Merge Patch, error reporting, pool allocator, macros, foreach loops, and header mix. Export audit:
[surface.toml](surface.toml). Template: [templates/yyjson](../../templates/yyjson).
