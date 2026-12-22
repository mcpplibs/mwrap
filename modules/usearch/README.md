# usearch

[USearch](https://github.com/unum-cloud/USearch) 2.26.6, built in: header-only C++ HNSW approximate
nearest-neighbor vector search engine with zero external dependencies (`USEARCH_USE_NUMKONG=0`,
`USEARCH_USE_OPENMP=0`, Apache-2.0). Upstream record: [upstreams/usearch](../../upstreams/usearch/upstream.toml).

| Feature | Modules |
|---|---|
| `usearch` | `import mcpplibs.mwrap.usearch;`: `<usearch/index_dense.hpp>` (`namespace unum::usearch`) |

No `macros.hpp` is needed.

```cpp
import std;
import mcpplibs.mwrap.usearch;

int main() {
    using namespace unum::usearch;
    auto metric = metric_punned_t::builtin(3, metric_kind_t::l2sq_k, scalar_kind_t::f32_k);
    auto index = index_dense_t::make(metric);
    index.reserve(4);
    float v[3] = {1.0f, 2.0f, 2.0f};
    index.add(42, v);
    std::println("nearest={}", index.search(v, 1)[0].member.key);
}
```

## What to know

- **Module compatibility patch.** [patches/0001-inline-helpers-for-modules.patch](patches/0001-inline-helpers-for-modules.patch)
  adds the missing `#include <exception>` for `std::uncaught_exceptions()` and changes `usearch_raise_runtime_error`,
  `is_dummy`, `join` (in `index.hpp` and `index_dense.hpp`), and `unreserved` from internal linkage (`static` /
  non-`inline constexpr`) to `inline` / `inline constexpr`.
- **Compat header test.** `compat.usearch` is authored in this repository (plain upstream URL, not yet in
  `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<usearch/index_dense.hpp>` before
  `import mcpplibs.mwrap.usearch;` names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py usearch`): L2 and cosine `index_dense_t` insert, search,
`contains`, `remove`, `dimensions`, `tests/compat/`, header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/usearch](../../templates/usearch).
