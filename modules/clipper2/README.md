# clipper2

[Clipper2](https://github.com/AngusJohnson/Clipper2) 2.0.1, built in: polygon boolean operations (union, intersection,
difference, xor under the even-odd, non-zero, positive and negative fill rules), offsetting, rectangle clipping,
Minkowski sums and triangulation, on integer (`Path64`) or floating (`PathD`) coordinates. `compat.clipper2` builds the
C++ library (`CPP/Clipper2Lib`, BSL-1.0) from the release archive, and these units make it a module. Upstream record:
[upstreams/clipper2](../../upstreams/clipper2/upstream.toml).

**Upstream is archived.** Its repository was archived in October 2026; 2.0.1 (2025-12-19) is its last release, and the
collection keeps that pin. A defect would be fixed here by a patch on the feature's dependency edge, with its reason, as the one below is.

| Feature | Modules |
|---|---|
| `clipper2` | `import mcpplibs.mwrap.clipper2;`: namespace `Clipper2Lib` of `clipper.h` (with the core, engine, offset, rectclip and minkowski headers) and `clipper.triangulation.h` |
| `clipper2-usingz` | `import mcpplibs.mwrap.clipper2.usingz;`: upstream's Clipper2Z (`USINGZ`) — a 64-bit `z` on every point, `SetZCallback` for an intersection's `z`, `MakePathZ`; implies `clipper2` |

Six integer constants upstream declares `const` at namespace scope (`precision_error_i` and the other error bits,
`CLIPPER2_MAX_DEC_PRECISION`) have internal linkage and cannot be exported: they are re-declared in
`mcpplibs::mwrap::clipper2`, with `CLIPPER2_VERSION`. No macro is part of the interface.

**One patch** ([patches/0001](patches/0001-inline-linkage-for-modules.patch), on the feature's dependency edge): the
entities the headers' own templates and inline functions use but declare `static` or `const` at namespace scope
(`DoError`, the error strings, `MidPoint`, `PI`, `MAX_DBL`, `max_coord`, `min_coord`, the `OutlinePolyPath` helpers) are
made `inline`. Included in a module's global fragment, a `static` entity is the module unit's own, and a template
instantiated in an importing unit cannot link to it (`ScalePath` calling `DoError` was an undefined reference). The
definitions are unchanged.

```cpp
import mcpplibs.mwrap.clipper2;
using namespace Clipper2Lib;

const Paths64 a{MakePath({0, 0, 100, 0, 100, 100, 0, 100})}, b{MakePath({50, 50, 150, 50, 150, 150, 50, 150})};
Paths64 both = Intersect(a, b, FillRule::NonZero);              // Area(both) == 2500
Paths64 grown = InflatePaths(a, 10, JoinType::Round, EndType::Polygon);
```

## What to know

- **`clipper2-usingz` is the whole program's.** `USINGZ` changes the layout of `Point64` and `PointD`, so the descriptor's
  feature defines it for every unit that sees the headers; with the feature on anywhere, every point has a `z`.
- **Integers are exact.** `Paths64` results are the same bytes on every platform; `PathsD` scale to integers at the
  precision given (`decimal_prec`, at most 8).
- **The DLL's C interface** (`clipper.export.h`) is not part of the module.

Tests: [tests/](tests) (`python3 tools/test_module.py clipper2`): the four operations and the fill rules by exact
areas, determinism, offsets, a rectangle clip, a Minkowski sum, a triangulation, the re-declared constants, a header mix,
[usingz/](tests/usingz) (z kept through a union and given at crossings), and a compat header test. Export audit:
[surface.toml](surface.toml). Template: [templates/clipper2](../../templates/clipper2).
