# yaml_cpp

[yaml-cpp](https://github.com/jbeder/yaml-cpp) 0.9.0, built in: YAML 1.2 parser, DOM `Node` API, `Emitter`,
`FpToString`, Base64 `Binary` helpers, and event-driven `Parser` / `EmitFromEvents` API (MIT). `compat.yaml-cpp`
compiles upstream's static library with `YAML_CPP_STATIC_DEFINE` across Linux, macOS and Windows. Upstream record:
[upstreams/yaml_cpp](../../upstreams/yaml_cpp/upstream.toml).

| Feature | Modules |
|---|---|
| `yaml_cpp` | `import mcpplibs.mwrap.yaml_cpp;`: `yaml-cpp/yaml.h`, `yaml-cpp/fptostring.h`, and `yaml-cpp/emitfromevents.h` (`YAML`, `YAML::EmitterStyle`, `YAML::ErrorMsg`, `YAML::NodeType`) |

No macros are part of the public interface (visibility, deprecation, `YAML_CPP_NOEXCEPT`, and the internal
`YAML_DEFINE_CONVERT_STREAMABLE*` helpers are skipped in [surface.toml](surface.toml)); no `macros.hpp` or `.macros`
module is needed.

```cpp
import std;
import mcpplibs.mwrap.yaml_cpp;

int main() {
    YAML::Node cfg = YAML::Load("name: mwrap\nports: [80, 443]\n");
    std::println("{} -> {}", cfg["name"].as<std::string>(), cfg["ports"][1].as<int>());
}
```

## What to know

- **One patch** ([patches/0001-inline-constants-for-modules.patch](patches/0001-inline-constants-for-modules.patch),
  on the feature's dependency edge): marks `YAML::NullAnchor` and all 55 `YAML::ErrorMsg::*` string constants
  `inline const`. Non-`inline` `const` variables have internal linkage, cannot be exported by `using`, and would cause
  inline exception constructors referencing `ErrorMsg::*` to expose TU-local entities on GCC 16.
- **Internal namespaces excluded.** `YAML::detail`, `YAML::conversion`, and `YAML::RegEx` are not exported.
- **`contrib/graphbuilder.h` is omitted.** Upstream declares `GraphBuilderInterface::~GraphBuilderInterface()` pure
  virtual without a definition; consumers needing it can include the header directly before the first `import`.
- **`YAML::IsNull(const Node&)` has no upstream definition.** `null.h` keeps its legacy declaration only; call
  `node.IsNull()` instead.
- **Every `#include` before the first `import`.** Including `<yaml-cpp/yaml.h>`, `<yaml-cpp/fptostring.h>` and
  `<yaml-cpp/emitfromevents.h>` alongside the module names the same entities
  ([the header-mix test](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py yaml_cpp`): `Load`/`LoadAll`/`LoadFile`/`LoadAllFromFile`,
all scalar/container conversions, `Emitter`/`Dump`, `FpToString`, Base64 `Binary`, `Parser`/`EmitFromEvents`,
exceptions and `ErrorMsg`/`NullAnchor`, `Clone`/`operator==`, and header mix.
Export audit: [surface.toml](surface.toml). Template: [templates/yaml_cpp](../../templates/yaml_cpp).
