# rpmalloc

[rpmalloc](https://github.com/mjansson/rpmalloc) 2.0.1, built in: cross-platform lock-free thread-caching 16-byte
aligned memory allocator, compiled without global `malloc` override (MIT). Upstream record:
[upstreams/rpmalloc](../../upstreams/rpmalloc/upstream.toml).

| Feature | Modules |
|---|---|
| `rpmalloc` | `import mcpplibs.mwrap.rpmalloc;`: `<rpmalloc.h>`, re-exporting `mcpplibs.mwrap.rpmalloc.macros` |

Portable `RPMALLOC_*` constants live in `mcpplibs::mwrap::rpmalloc::macros` (no `macros.hpp` is needed).

```cpp
import std;
import mcpplibs.mwrap.rpmalloc;

int main() {
    rpmalloc_initialize(nullptr);
    void* p = rpmalloc(128);
    std::println("usable={}", rpmalloc_usable_size(p));
    rpfree(p);
    rpmalloc_finalize();
}
```

## What to know

- **No global override.** `compat.rpmalloc` compiles `rpmalloc.c` without `ENABLE_OVERRIDE` so it coexists safely
  with the standard allocator and other libraries in `tests/all-features`.
- **Internal attribute macros skipped.** `RPMALLOC_EXPORT`, `RPMALLOC_RESTRICT`, `RPMALLOC_CACHE_ALIGNED`, and
  `RPMALLOC_ATTRIB_*` are skipped in [surface.toml](surface.toml).
- **Compat header test.** `compat.rpmalloc` is authored in this repository (plain upstream URL, not yet in
  `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<rpmalloc.h>` before `import mcpplibs.mwrap.rpmalloc;`
  names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py rpmalloc`): `rpmalloc`/`rpcalloc`/`rprealloc`/`rpaligned_alloc`
/`rpfree`, usable size, cross-thread init/finalize, `tests/compat/`, macros, header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/rpmalloc](../../templates/rpmalloc).
