# eigen

[Eigen](https://gitlab.com/libeigen/eigen) 5.0.1, built in: header-only C++ template library for
dense linear algebra (`<Eigen/Dense>`, MPL-2.0). Upstream record:
[upstreams/eigen](../../upstreams/eigen/upstream.toml).

| Feature | Modules |
|---|---|
| `eigen` | `import mcpplibs.mwrap.eigen;`: `<Eigen/Dense>` (`namespace Eigen`, excluding `Eigen::internal`), re-exporting `mcpplibs.mwrap.eigen.macros` |

Portable `EIGEN_*` version, math, and tuning constants, `EIGEN_DEFAULT_DENSE_INDEX_TYPE`, and
`EIGEN_VERSION_AT_LEAST(x, y, z)` live in `mcpplibs::mwrap::eigen::macros` (no `macros.hpp` is
needed).

```cpp
import std;
import mcpplibs.mwrap.eigen;

int main() {
    Eigen::Matrix2d a;
    a << 1.0, 2.0, 3.0, 4.0;
    Eigen::Vector2d b(5.0, 6.0);
    Eigen::Vector2d x = a.colPivHouseholderQr().solve(b);
    std::println("eigen solved x = [{}, {}]", x[0], x[1]);
}
```

## What to know

- **Dense umbrella header.** Wraps `<Eigen/Dense>` (`Core`, `LU`, `Cholesky`, `QR`, `SVD`,
  `Geometry`, `Eigenvalues`). `Eigen::internal` is excluded from the module export audit.
  `Eigen/Sparse` and `unsupported/` are not wrapped in this feature.
- **Module compatibility patches.** Six, applied to `compat.eigen` for this feature:
  - [0001](patches/0001-inline-constants-and-helpers-for-modules.patch) makes 19 namespace-scope
    `const` flags and constants `inline constexpr` (`Dynamic`, `Infinity`, `RowMajorBit`, ...) and
    removes `static` from `numext::signbit` and `toRotationMatrix`, so they can be exported.
  - [0002](patches/0002-external-linkage-for-namespace-scope-functions.patch) gives the other
    `static` namespace-scope functions external linkage: a module interface may not expose a
    translation-unit-local entity.
  - [0003](patches/0003-enum-initializers-for-modules.patch) wraps enumerator initializers in
    `int(...)` where a later enumerator of the same enum refers to them. GCC 16 otherwise rejects
    `#include <Eigen/Dense>` beside the import with "definition of 'enum ...' does not match".
  - [0004](patches/0004-unaligned-accesses-through-memcpy.patch) does unaligned vector loads and
    stores with `memcpy` on GCC. GCC 16 drops the `aligned(1)` attribute of `__m128_u` and its
    siblings across a module, so `_mm_loadu_*` in an importer became an aligned load and crashed.
  - [0005](patches/0005-intrinsics-with-cxx-linkage.patch) includes the intrinsic headers inside
    `extern "C"` on Windows only. Elsewhere that gave the intrinsics another language linkage than
    in other module units (glaze's), and GCC rejected a program importing both.
  - [0006](patches/0006-name-the-block-householder-call.patch) names
    `internal::apply_block_householder_on_the_left` at its call. Only argument-dependent lookup found
    it, and cl.exe (Windows on ARM64) discards such a declaration from a module.
- **Compat descriptors.** `compat.eigen` (and its optional `backend-openblas` target
  `compat.openblas`) were adopted from `mcpp-index` into `mcpp/index/owned.toml`.
- **Every `#include` before the first `import`.** Including `<Eigen/Dense>` before
  `import mcpplibs.mwrap.eigen;` names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py eigen`): matrix/vector arithmetic, QR solve,
eigenvalues, geometry (`AngleAxisd`/`Quaterniond`), `.macros` version/math constants, header mix,
and `quickstart` template. Export audit: [surface.toml](surface.toml). Template:
[templates/eigen](../../templates/eigen).
