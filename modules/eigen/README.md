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
- **Module compatibility patch.**
  [patches/0001-inline-constants-and-helpers-for-modules.patch](patches/0001-inline-constants-and-helpers-for-modules.patch)
  converts 19 namespace-scope `const` flags/constants in `Constants.h` and `ReshapedHelper.h` to
  `inline constexpr` (`Dynamic`, `DynamicIndex`, `Infinity`, `RowMajorBit`, `AutoOrder`, ...), and
  removes `static` from `numext::signbit` and `toRotationMatrix` overloads so they can be exported.
- **Compat descriptors.** `compat.eigen` (and its optional `backend-openblas` target
  `compat.openblas`) were adopted from `mcpp-index` into `mcpp/index/owned.toml`.
- **Every `#include` before the first `import`.** Including `<Eigen/Dense>` before
  `import mcpplibs.mwrap.eigen;` names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py eigen`): matrix/vector arithmetic, QR solve,
eigenvalues, geometry (`AngleAxisd`/`Quaterniond`), `.macros` version/math constants, header mix,
and `quickstart` template. Export audit: [surface.toml](surface.toml). Template:
[templates/eigen](../../templates/eigen).
