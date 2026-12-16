# meshoptimizer

[meshoptimizer](https://github.com/zeux/meshoptimizer) 1.3, built in: mesh indexing, vertex cache / overdraw /
fetch optimization, simplification, meshlets, and the vertex and index codecs.
The implementation is `compat.meshoptimizer@1.3`, built from the upstream release sources with
`-ffp-contract=off -fno-fast-math`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/meshoptimizer](../../upstreams/meshoptimizer/upstream.toml).

| Feature | What it adds |
|---|---|
| `meshoptimizer` | the modules below |

Modules:

- [`import mcpplibs.mwrap.meshoptimizer;`](src/meshoptimizer.cppm): the whole API (9 types, 20 enumerators, 89 functions)
- [`import mcpplibs.mwrap.meshoptimizer.macros;`](src/macros.cppm): `MESHOPTIMIZER_VERSION` in
  `mcpplibs::mwrap::meshoptimizer::macros`

Every `meshopt_*` function, struct, enum and enumerator of `<meshoptimizer.h>` is the upstream global, the header's
C++ overloads over index types included. The other macros decorate the header's own declarations.

```cpp
import std;
import mcpplibs.mwrap.meshoptimizer;

int main() {
    std::vector<float> positions = {0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0};
    std::vector<unsigned int> indices{0, 1, 2, 0, 2, 3};
    meshopt_optimizeVertexCache(indices.data(), indices.data(), indices.size(), positions.size() / 3);
    std::vector<unsigned int> fewer(indices.size());
    const std::size_t kept = meshopt_simplify(fewer.data(), indices.data(), indices.size(), positions.data(),
                                              positions.size() / 3, 3 * sizeof(float), 3, 0.05f);
    std::println("{} of {} indices kept", kept, indices.size());
}
```

Templates: [`meshoptimizer`](../../templates/meshoptimizer) (`mcpp new app --template mcpplibs.mwrap@<version>:meshoptimizer`).

Tests: [tests/](tests) (`python3 tools/test_module.py meshoptimizer`); [tests/compat](tests/compat) is the descriptor's own header test.
Migrated from [mcpplibs/meshoptimizer-m](https://github.com/mcpplibs/meshoptimizer-m) at `mwrap-1.3.1`, module names and API unchanged.
