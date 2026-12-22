# SPIRV-Reflect

[SPIRV-Reflect](https://github.com/KhronosGroup/SPIRV-Reflect) `vulkan-sdk-1.4.357.0`, built in: Khronos' official C
reflection library for SPIR-V shader modules (descriptor sets, bindings, push constants, entry points, and interface
variables). `compat.spirv-reflect` compiles `spirv_reflect.c` (Apache-2.0) with zero dependencies and ships the bundled
SPIR-V unified grammar header. Upstream record: [upstreams/spirv_reflect](../../upstreams/spirv_reflect/upstream.toml).

| Feature | Modules |
|---|---|
| `spirv_reflect` | `import mcpplibs.mwrap.spirv_reflect;`: `spirv_reflect.h` (no macro header required) |

```cpp
import std;
import mcpplibs.mwrap.spirv_reflect;

void inspect(const void *spv_bytes, std::size_t size) {
    SpvReflectShaderModule module{};
    if (spvReflectCreateShaderModule(size, spv_bytes, &module) == SPV_REFLECT_RESULT_SUCCESS) {
        std::println("entry: {}", module.entry_point_name ? module.entry_point_name : "<none>");
        spvReflectDestroyShaderModule(&module);
    }
}
```

## What to know

- **Both interfaces.** The C functions and types, and the header's RAII class `spv_reflect::ShaderModule`, are exported
  under their upstream names.
- **Zero macro header.** The only public macro in `spirv_reflect.h` is `SPV_REFLECT_DEPRECATED` (a compiler attribute
  macro, skipped in `surface.toml`). Everything is exported directly via `import mcpplibs.mwrap.spirv_reflect;`.
- **Freestanding.** `compat.spirv-reflect` needs no Vulkan loader or external Vulkan headers.
- **Non-null pointers.** Upstream `spvReflectCreateShaderModule` calls `memset(p_module, 0, ...)` unconditionally and
  only checks `p_code` indirectly after the size check, so pass a valid `SpvReflectShaderModule` pointer and a non-null
  `p_code` when `size >= 20`.
- **Every `#include` before the first `import`.** Including `<spirv_reflect.h>` alongside the module names the same
  entities ([the header-mix test](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py spirv_reflect`): parsing a synthesized minimal compute shader
SPIR-V module, entry-point/stage/local-size reflection, descriptor/push-constant enumeration, error paths for invalid
magic and truncated input, and header mix. Export audit: [surface.toml](surface.toml).
Template: [templates/spirv_reflect](../../templates/spirv_reflect).
