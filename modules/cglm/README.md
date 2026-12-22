# cglm

[cglm](https://github.com/recp/cglm) 0.9.7, built in: OpenGL Mathematics (glm) for C via the compiled `glmc_*` call
ABI (MIT). Upstream record: [upstreams/cglm](../../upstreams/cglm/upstream.toml).

| Feature | Modules |
|---|---|
| `cglm` | `import mcpplibs.mwrap.cglm;`: `<cglm/call.h>` and `<cglm/version.h>`, re-exporting `mcpplibs.mwrap.cglm.macros` |

All portable `GLM_*`/`CGLM_*` constants, `GLM_SHUFFLE*` helpers, and the 17 `glmc_*` alias macros live as C++23
entities in `mcpplibs::mwrap::cglm::macros` (no `macros.hpp` is needed). The 4 `CGLM_INLINE` helpers
(`glmc_vec3_mix`, `glmc_vec3_mixc`, `glmc_vec4_mix`, `glmc_vec4_mixc`) live in `mcpplibs::mwrap::cglm`.

```cpp
import std;
import mcpplibs.mwrap.cglm;

int main() {
    vec3 a = {1.0f, 2.0f, 3.0f};
    vec3 b = {4.0f, 5.0f, 6.0f};
    std::println("dot = {}", glmc_vec3_dot(a, b));
}
```

## What to know

- **Vectors are not over-aligned.** The library and its consumers are built with upstream's `CGLM_ALL_UNALIGNED`: GCC 16
  drops the alignment attribute of `vec4` and its kin when they are read through a module.
- **GCC 16 `extern "C"` protection.** Upstream `<cglm/call.h>` opens `extern "C"` before including `common.h` and
  `call/io.h`. The wrapper header in `compat.cglm` pre-includes `<stdint.h>`, `<stddef.h>`, `<stdlib.h>`,
  `<math.h>`, `<float.h>`, `<stdbool.h>`, `<stdalign.h>`, and `<stdio.h>` outside `extern "C"` under C++.
- **Architecture-specific macros.** `CGLM_ARM64`, `CGLM_NEON_FP`, `CGLM_AVX_FP`, `CGLM_SSE_FP`, and `CGLM_SSE2_FP`
  are exported behind `#ifdef` guards in `macros.cppm`.
- **Internal macros skipped.** Alignment, branch-hint, visibility, and token-pasting macros are skipped in
  [surface.toml](surface.toml).
- **Compat header test.** `compat.cglm` is authored in this repository (plain upstream URL, not yet in
  `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<cglm/call.h>` before `import mcpplibs.mwrap.cglm;`
  names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py cglm`): vector/matrix/quaternion/projection math,
`glmc_vec3_mix`/`glmc_vec4_mix`, alias macros, `tests/compat/`, macros, header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/cglm](../../templates/cglm).
