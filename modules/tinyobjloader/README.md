# tinyobjloader

[tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) 2.0.1, built in: single-header C++ Wavefront
`.obj`/`.mtl` loader (MIT). Upstream record:
[upstreams/tinyobjloader](../../upstreams/tinyobjloader/upstream.toml).

| Feature | Modules |
|---|---|
| `tinyobjloader` | `import mcpplibs.mwrap.tinyobjloader;`: `<tiny_obj_loader.h>` (`namespace tinyobj`) |

Zero public macros and zero `macros.hpp` are needed.

```cpp
import std;
import mcpplibs.mwrap.tinyobjloader;

int main() {
    const std::string obj =
        "v 0 0 0\n"
        "v 1 0 0\n"
        "v 0 1 0\n"
        "f 1 2 3\n";
    tinyobj::ObjReader reader;
    if (reader.ParseFromString(obj, "")) {
        std::println("loaded {} vertices", reader.GetAttrib().vertices.size() / 3);
    }
}
```

## What to know

- **C++ loader scope.** This module wraps the classic C++ `tiny_obj_loader.h` API (`namespace tinyobj`). The
  separate experimental C11 loader `tiny_obj_c.h` shipped in v2.0.1 is not wrapped here.
- **Compat header test.** `compat.tinyobjloader` is authored in this repository (plain upstream URL, not yet in
  `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<tiny_obj_loader.h>` before
  `import mcpplibs.mwrap.tinyobjloader;` names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py tinyobjloader`): `ObjReader` (vertices, normals, texcoords,
quad triangulation, materials), `LoadObj` with `MaterialStreamReader`, `LoadObjWithCallback`, `LoadMtl` and warning
reporting, `tests/compat/`, header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/tinyobjloader](../../templates/tinyobjloader).
