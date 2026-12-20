# nanoflann

[nanoflann](https://github.com/jlblancoc/nanoflann) 2.1.1, built in: k-d trees for nearest-neighbour, k-nearest and
radius search in any number of dimensions, over the caller's own data through an adaptor; static and dynamic indices,
L1, L2, L∞ and product-manifold metrics. Header only (BSD-2-Clause); `compat.nanoflann` provides the header, and these
units make it a module. Upstream record: [upstreams/nanoflann](../../upstreams/nanoflann/upstream.toml).

| Feature | Modules |
|---|---|
| `nanoflann` | `import mcpplibs.mwrap.nanoflann;`: namespace `nanoflann` of `nanoflann.hpp` (`nanoflann::detail` left out), re-exporting `mcpplibs.mwrap.nanoflann.macros` |

The macros are in `mcpplibs::mwrap::nanoflann::macros`: `NANOFLANN_VERSION`, `NANOFLANN_VERSION_STRING`, and the build's
`NANOFLANN_NODE_ALIGNMENT` (16) and `NANOFLANN_HAS_MANIFOLDS` (1). No macro has to stay one.

```cpp
import mcpplibs.mwrap.nanoflann;

struct Cloud {  // the dataset adaptor: a count and one coordinate at a time
    std::vector<std::array<double, 3>> points;
    std::size_t kdtree_get_point_count() const { return points.size(); }
    double kdtree_get_pt(std::size_t i, std::size_t d) const { return points[i][d]; }
    template <class Box> bool kdtree_get_bbox(Box&) const { return false; }
};
using Tree = nanoflann::KDTreeSingleIndexAdaptor<nanoflann::L2_Simple_Adaptor<double, Cloud>, Cloud, 3, std::size_t>;
Tree tree(3, cloud, nanoflann::KDTreeSingleIndexAdaptorParams(10));
tree.knnSearch(query, k, indices, squared_distances);
```

## What to know

- **L2 distances are squared**, radii given to `radiusSearch` too; L1 and L∞ are plain.
- **Deterministic by default.** With `n_thread_build` 1 (the default) a tree built twice from the same data is the same
  tree and answers the same; more threads build it in parallel.
- **The node alignment is the module's.** `NANOFLANN_NODE_ALIGNMENT` is fixed when the module is built (16); a unit
  cannot change it for itself.

Tests: [tests/](tests) (`python3 tools/test_module.py nanoflann`): k nearest and radius searches in 3 and 6 dimensions
against brute force, the same answers from a tree built twice, a dynamic index with points added and removed, the
macros, a header mix, and a compat header test. Export audit: [surface.toml](surface.toml). Template:
[templates/nanoflann](../../templates/nanoflann).
