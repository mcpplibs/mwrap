# flatbuffers

[FlatBuffers](https://github.com/google/flatbuffers) 26.12.11, built in: header-only C++ runtime for zero-copy
binary serialization (without `flatc`, Apache-2.0). Upstream record:
[upstreams/flatbuffers](../../upstreams/flatbuffers/upstream.toml).

| Feature | Modules |
|---|---|
| `flatbuffers` | `import mcpplibs.mwrap.flatbuffers;`: `<flatbuffers/flatbuffers.h>` (`namespace flatbuffers`), re-exporting `mcpplibs.mwrap.flatbuffers.macros` |

Portable `FLATBUFFERS_*` value macros live in `mcpplibs::mwrap::flatbuffers::macros` (no `macros.hpp` is needed).

```cpp
import std;
import mcpplibs.mwrap.flatbuffers;

int main() {
    flatbuffers::FlatBufferBuilder fbb;
    auto s = fbb.CreateString("hello flatbuffers");
    fbb.Finish(s);
    std::println("flatbuffers built {} bytes", fbb.GetSize());
}
```

## What to know

- **Runtime headers only.** Wraps `<flatbuffers/flatbuffers.h>` (`FlatBufferBuilder`, `Table`, `Vector`, `String`,
  `Verifier`, etc.); the `flatc` schema compiler is out of scope.
- **Module compatibility patch.** [patches/0001-inline-helpers-for-modules.patch](patches/0001-inline-helpers-for-modules.patch)
  converts `kFileIdentifierLength`, `StringLessThan`, `GetString`, `GetCstring`, `GetStringView`, and `VectorLength`
  from internal linkage (`static const` / `static inline`) to `inline constexpr` / `inline`.
- **Compat header test.** `compat.flatbuffers` is authored in this repository (plain upstream URL, not yet in
  `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<flatbuffers/flatbuffers.h>` before
  `import mcpplibs.mwrap.flatbuffers;` names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py flatbuffers`): table/string/vector building, file identifier,
`Verifier`, `GetString`/`GetStringView`/`VectorLength`, `tests/compat/`, header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/flatbuffers](../../templates/flatbuffers).
