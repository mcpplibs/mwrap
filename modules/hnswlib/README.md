# hnswlib

[hnswlib](https://github.com/nmslib/hnswlib) 0.9.0, built in: header-only C++ library for fast approximate
nearest-neighbor vector search using Hierarchical Navigable Small World graphs (Apache-2.0). This is the first library
in the `vector` category. Upstream record: [upstreams/hnswlib](../../upstreams/hnswlib/upstream.toml).

| Feature | Modules |
|---|---|
| `hnswlib` | `import mcpplibs.mwrap.hnswlib;`: `<hnswlib/hnswlib.h>` (`namespace hnswlib`) |

Zero `macros.hpp` and zero `.macros` module: `<hnswlib/hnswlib.h>` defines only internal SIMD/alignment macros.

```cpp
import std;
import mcpplibs.mwrap.hnswlib;

int main() {
    hnswlib::L2Space space(3);
    hnswlib::HierarchicalNSW<float> index(&space, 16, 8, 50);
    float v0[3] = {0.0f, 0.0f, 0.0f};
    float v1[3] = {1.0f, 2.0f, 2.0f};
    index.addPoint(v0, 42);
    index.addPoint(v1, 99);
    auto top = index.searchKnn(v1, 1).top();
    std::println("nearest label={} dist={:.3f}", top.second, top.first);
}
```

## What to know

- **Module compatibility patch.** [patches/0001-inline-helpers-for-modules.patch](patches/0001-inline-helpers-for-modules.patch)
  marks 36 namespace-scope `static` helper functions and SIMD function-pointer variables across `hnswlib.h`,
  `space_l2.h` and `space_ip.h` (including the x86 SSE/AVX/AVX-512 branches) as `inline` so GCC 16, Clang and MSVC do
  not expose TU-local entities from the module interface.
- **SIMD loads and stores through `memcpy`.** [patches/0002-unaligned-simd-access.patch](patches/0002-unaligned-simd-access.patch):
  GCC 16 drops the alignment attribute of the intrinsics' types when an inline function is compiled in a module's
  importer, so an unaligned load became an aligned one there and faulted.
- **Compat header test.** `compat.hnswlib` is authored in this repository (plain upstream URL, not yet in `mcpp-index`)
  and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<hnswlib/hnswlib.h>` before `import mcpplibs.mwrap.hnswlib;`
  names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py hnswlib`): `L2Space`, `InnerProductSpace`, `BruteforceSearch`,
`HierarchicalNSW` build/search/filter/delete/save+load round-trip, `tests/compat/`, header mix, and `quickstart`
template. Export audit: [surface.toml](surface.toml). Template: [templates/hnswlib](../../templates/hnswlib).
