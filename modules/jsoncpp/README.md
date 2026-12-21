# JsonCpp

[JsonCpp](https://github.com/open-source-parsers/jsoncpp) 1.9.8, built in: the classic C++ JSON parser, DOM value
model (`Json::Value`), and stream/string writers (`CharReaderBuilder`, `StreamWriterBuilder`). `compat.jsoncpp` compiles
the three upstream `src/lib_json/*.cpp` sources (MIT) with zero dependencies, and these units make it a module.
Upstream record: [upstreams/jsoncpp](../../upstreams/jsoncpp/upstream.toml).

| Feature | Modules |
|---|---|
| `jsoncpp` | `import mcpplibs.mwrap.jsoncpp;`: `include/json/json.h` (namespace `Json`), re-exporting `mcpplibs.mwrap.jsoncpp.macros` |

The value macros (`JSON_USE_EXCEPTION`, `JSON_USE_NULLREF`, `JSON_USE_INT64_DOUBLE_CONVERSION`, `JSONCPP_VERSION_*`,
`JSONCPP_USE_SECURE_MEMORY`) live in `mcpplibs::mwrap::jsoncpp::macros`. Compatibility attribute macros (`JSONCPP_OVERRIDE`,
`JSONCPP_DEPRECATED`, `JSONCPP_NORETURN`, …) are skipped in `surface.toml`.

```cpp
import std;
import mcpplibs.mwrap.jsoncpp;

int main() {
    Json::Value root;
    Json::CharReaderBuilder rb;
    std::string errs;
    std::istringstream in{R"({"name":"jsoncpp","ok":true})"};
    if (!Json::parseFromStream(rb, in, &root, &errs)) return 1;
    std::println("{} {}", root["name"].asString(), root["ok"].asBool());
}
```

## What to know

- **Every `#include` before the first `import`.** Including `<json/json.h>` alongside the module names the same `Json`
  entities ([the header-mix test](tests/header_mix_test.cpp)).
- **Default configuration.** Exceptions are enabled (`JSON_USE_EXCEPTION == 1`), `JSON_USE_NULLREF == 1`, and secure
  zeroing on free is off (`JSONCPP_USE_SECURE_MEMORY == 0`).

Tests: [tests/](tests) (`python3 tools/test_module.py jsoncpp`): `CharReaderBuilder` / `StreamWriterBuilder` round
trip, `parseFromStream`, parse errors, `Json::Path`, `Json::Value` types/iteration/equality, macros, and header mix.
Export audit: [surface.toml](surface.toml). Template: [templates/jsoncpp](../../templates/jsoncpp).
