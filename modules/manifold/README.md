# manifold

[Manifold](https://github.com/elalish/manifold) 3.5.5, built in: robust Boolean operations, hulls, level sets,
slices and extrusions of solids that stay solid.
The implementation is `compat.manifold@3.5.5`, built from the upstream release with `-DMANIFOLD_PAR=-1
-ffp-contract=off` (one thread, no floating-point contraction); these units make it a module, the upstream names
unchanged.
Upstream record: [upstreams/manifold](../../upstreams/manifold/upstream.toml).

| Feature | What it adds |
|---|---|
| `manifold` | the module below |

Module: [`import mcpplibs.mwrap.manifold;`](src/manifold.cppm): every public name of `<manifold/manifold.h>` and
`<manifold/polygon.h>` in `manifold`, `manifold::math` and `linalg` (196 names). The seven internal-linkage
constants are in `mcpplibs::mwrap::manifold` under their names: `kPi`, `kTwoPi`, `kHalfPi`, `DEFAULT_SEGMENTS`,
`DEFAULT_ANGLE`, `DEFAULT_LENGTH` and `identity`.

`CrossSection` is not here (it needs Clipper2; the backend is a stub in 3.5.5). Outlines are `manifold::Polygons`;
`Extrude`, `Revolve`, `Slice`, `Project` and `Triangulate` are all here.

```cpp
import std;
import mcpplibs.mwrap.manifold;

int main() {
    using manifold::Manifold;
    const Manifold part = Manifold::Cube(manifold::vec3(2.0), true) - Manifold::Cylinder(4.0, 0.5, 0.5, 48, true);
    const manifold::MeshGL mesh = part.GetMeshGL();
    std::println("volume {:.3f}, genus {}, {} triangles", part.Volume(), part.Genus(), mesh.NumTri());
}
```

With cl.exe, `linalg`'s free operators are not found through the module (`==` between two vectors is C2676): compare
components, or `#include` the headers for them.

Templates: [`manifold`](../../templates/manifold) (`mcpp new app --template mcpplibs.mwrap@<version>:manifold`).

Tests: [tests/](tests) (`python3 tools/test_module.py manifold`); [tests/compat](tests/compat) is the descriptor's own header test.
Migrated from [mcpplibs/manifold-m](https://github.com/mcpplibs/manifold-m) at `mwrap-3.5.5.1`, module names and API unchanged.
