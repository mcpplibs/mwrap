# tinygltf

[TinyGLTF](https://github.com/syoyo/tinygltf) 3.1.0, built in: a pure-C11 glTF 2.0 loader and writer with arena-based memory management, structured error reporting, strictness validation, and no external dependencies.
The implementation is `compat.tinygltf@3.1.0`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/tinygltf](../../upstreams/tinygltf/upstream.toml).

| Feature | What it adds |
|---|---|
| `tinygltf` | the modules below, with upstream's safe default (`TINYGLTF3_ENABLE_FS` off) |
| `tinygltf-fs` | implies `tinygltf` and enables `TINYGLTF3_ENABLE_FS` for default stdio callbacks in `tg3_parse_file()` / `tg3_write_to_file()` |

Modules:

- [`import mcpplibs.mwrap.tinygltf;`](src/tinygltf.cppm)
- [`import mcpplibs.mwrap.tinygltf.macros;`](src/macros.cppm)

Every C symbol from `tiny_gltf_v3.h` is exported unchanged (`tg3_parse`, `tg3_parse_glb`, `tg3_parse_file`, `tg3_write_to_memory`, `tg3_validate`, `tg3_model`, ...), together with the header's C++ convenience wrappers in `namespace tinygltf3` (`Model`, `ErrorStack`, `parse`, `parse_file`).
All constant macros (`TG3_MODE_TRIANGLES`, `TG3_COMPONENT_TYPE_FLOAT`, `TG3_TYPE_VEC3`, `TG3_INDEX_NONE`, `TG3_EXT_*`, ...) live in `mcpplibs::mwrap::tinygltf::macros`. No macro had to stay a macro, so there is no `<mwrap/tinygltf/macros.hpp>`.

```cpp
import std;
import mcpplibs.mwrap.tinygltf;

namespace m = mcpplibs::mwrap::tinygltf::macros;

int main() {
    constexpr std::string_view gltf = R"({"asset":{"version":"2.0"},"nodes":[{"name":"Root"}]})";
    tinygltf3::Model model;
    tinygltf3::ErrorStack errors;
    if (tinygltf3::parse(model, errors, reinterpret_cast<const std::uint8_t*>(gltf.data()), gltf.size()) == TG3_OK) {
        std::println("glTF {} with {} node(s)",
                     std::string_view(model->asset.version.data, model->asset.version.len),
                     model->nodes_count);
    }
}
```

Things that differ from using the header by hand, and upstream notes:

- **Never define `TINYGLTF3_IMPLEMENTATION`.** `tiny_gltf_v3.c` is compiled into `compat.tinygltf` once.
- **Filesystem I/O is opt-in, matching upstream.** With `tinygltf` alone, `TINYGLTF3_ENABLE_FS` is off so untrusted glTF inputs cannot trigger stdio `fopen()`; pass custom `tg3_fs_callbacks` or enable `tinygltf-fs` if you want default stdio file I/O.
- **Compile-time hooks and limits.** `TINYGLTF3_ASSERT`, `TINYGLTF3_MALLOC`, `TINYGLTF3_REALLOC`, `TINYGLTF3_FREE` are build-time hooks of `tiny_gltf_v3.c` and are skipped in `surface.toml`; `TINYGLTF3_MAX_NESTING_DEPTH` and `TINYGLTF3_MAX_STRING_LENGTH` use upstream defaults. Runtime memory budgets and custom allocators remain configurable per call via `tg3_memory_config`.
- **Upstream limitations (v3.1.0).** The C++20 coroutine entry point `tinygltf3::tg3_parse_coro` is declared in `tiny_gltf_v3.h` without a definition in `tiny_gltf_v3.c`, so Section 17 is not exported. Image decoding is supplied through `tg3_image_callbacks` (the `TINYGLTF3_ENABLE_STB_IMAGE*` comment macros are not wired in `tiny_gltf_v3.c`). Upstream v3 is a C11 rewrite (`tg3_*` API) and does not include the legacy v2 C++ `tiny_gltf.h` interface.

Templates: [`tinygltf`](../../templates/tinygltf) (`mcpp new app --template mcpplibs.mwrap@<version>:tinygltf`).

Tests: [tests/](tests) (`python3 tools/test_module.py tinygltf`), [tests/fs](tests/fs) (`tinygltf-fs`), and [tests/compat](tests/compat) (the descriptor's own header test).
