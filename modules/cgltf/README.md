# cgltf

[cgltf](https://github.com/jkuhlmann/cgltf) 1.15, built in: the single-file glTF 2.0 loader and writer for C.
The implementation is `compat.cgltf@1.15` (the two upstream headers compiled once in a generated TU); these units
make it modules, the upstream names unchanged.
Upstream record: [upstreams/cgltf](../../upstreams/cgltf/upstream.toml).

| Feature | What it adds |
|---|---|
| `cgltf` | the modules below |

Modules:

- [`import mcpplibs.mwrap.cgltf;`](src/cgltf.cppm): the loader and writer, re-exporting `mcpplibs.mwrap.cgltf.write`
- [`import mcpplibs.mwrap.cgltf.write;`](src/write.cppm): `cgltf_write`, `cgltf_write_file`

Every `cgltf_*` type, enumerator and function of `<cgltf.h>` and `<cgltf_write.h>` is the upstream global, unchanged.
The implementation exists once in `compat.cgltf`: do not define `CGLTF_IMPLEMENTATION` or `CGLTF_WRITE_IMPLEMENTATION`
in the same program. The public headers define no object-like constant macro, so there is no `.macros` module.

```cpp
import std;
import mcpplibs.mwrap.cgltf;

int main() {
    const cgltf_options options{};
    cgltf_data* data = nullptr;
    if (cgltf_parse_file(&options, "model.gltf", &data) != cgltf_result_success) return 1;
    if (cgltf_load_buffers(&options, data, "model.gltf") == cgltf_result_success)
        std::println("{} meshes, {} materials", data->meshes_count, data->materials_count);
    cgltf_free(data);
}
```

Templates: [`cgltf`](../../templates/cgltf) (`mcpp new app --template mcpplibs.mwrap@<version>:cgltf`).

Tests: [tests/](tests) (`python3 tools/test_module.py cgltf`); [tests/compat](tests/compat) is the descriptor's own header test.
Migrated from [mcpplibs/cgltf-m](https://github.com/mcpplibs/cgltf-m) at `mwrap-1.15`, module names and API unchanged.
