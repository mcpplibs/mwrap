# simdjson

[simdjson](https://github.com/simdjson/simdjson) 5.3.0, built in: the SIMD-accelerated C++ JSON parser with both the
DOM (`simdjson::dom`) and On-Demand (`simdjson::ondemand`) APIs and runtime CPU dispatch. `compat.simdjson` builds
upstream's official `singleheader/simdjson.cpp` amalgamation (Apache-2.0 / MIT) with `SIMDJSON_THREADS_ENABLED=1` by
default. Upstream record: [upstreams/simdjson](../../upstreams/simdjson/upstream.toml).

| Feature | Modules |
|---|---|
| `simdjson` | `import mcpplibs.mwrap.simdjson;`: `singleheader/simdjson.h` (`simdjson`, `simdjson::dom`, `simdjson::concepts`, `simdjson::constevalutil`, plus `ondemand`, `builder`, `builtin` aliases), re-exporting `mcpplibs.mwrap.simdjson.macros` |

Portable value macros (`SIMDJSON_VERSION`, `SIMDJSON_ALLOW_TRAILING_COMMAS`, `SIMDJSON_ENABLE_NAN_INF`,
`SIMDJSON_EXCEPTIONS`, `SIMDJSON_UTF8VALIDATION`) and `SIMDJSON_ROUNDUP_N` live in
`mcpplibs::mwrap::simdjson::macros`. Only `SIMDJSON_TRY` (an early-`return` control-flow macro) stays in
`<mwrap/simdjson/macros.hpp>` without including `<simdjson.h>`; include it before the first `import` only if you use
`SIMDJSON_TRY`.

```cpp
import std;
import mcpplibs.mwrap.simdjson;

int main() {
    auto json = simdjson::padded_string{R"({"name":"simdjson","speed":"GB/s"})"};
    simdjson::ondemand::parser parser;
    simdjson::ondemand::document doc = parser.iterate(json);
    std::println("{}", std::string_view{doc["name"].get_string()});
}
```

## What to know

- **Portable surface only.** Architecture-specific namespaces (`arm64`, `haswell`, `westmere`, `icelake`, `ppc64`,
  `lsx`, `lasx`, `rvv_vls`, `fallback`) and internal detail namespaces are excluded; use `simdjson::dom`,
  `simdjson::ondemand`, `simdjson::builder` and `simdjson::builtin` so dispatch stays portable.
- **Internal-linkage constants.** `DEFAULT_MAX_DEPTH`, `SIMDJSON_MAXSIZE_BYTES`, `SIMDJSON_MAX_DEPTH` and
  `SIMDJSON_PADDING` are non-`inline` `constexpr` in `<simdjson.h>` and cannot be re-exported by `using`; they are
  re-exported as `inline constexpr` under `mcpplibs::mwrap::simdjson`.
- **Builtin aliases.** `simdjson::builtin`, `simdjson::ondemand` and `simdjson::builder` are exported alongside the
  active `simdjson::SIMDJSON_BUILTIN_IMPLEMENTATION` declarations so `simdjson::ondemand::parser` and
  `simdjson::builder::string_builder` work with pure `import` on every architecture.
- **Four patches** on the feature's dependency edge:
  [patches/0001-named-detail-for-modules.patch](patches/0001-named-detail-for-modules.patch) gives the unnamed
  namespaces wrapping `backslash_and_quote` and `ignoring_visitor` inline names (`mwrap_stringparsing_detail`,
  `mwrap_ondemand_detail`) so GCC 16 accepts `visit_string`, `unescape` and `parser::visit` in the global fragment
  without rejecting TU-local types; [patches/0002-drop-self-iterator-alias.patch](patches/0002-drop-self-iterator-alias.patch)
  removes the redundant `using iterator = document_stream::iterator;` self-alias (9 backends) that GCC 16 rejects as a
  conflicting imported declaration in header-mix TUs;
  [patches/0003-inline-integer-string-finisher.patch](patches/0003-inline-integer-string-finisher.patch) makes
  `integer_string_finisher` `inline const` inside `inline namespace mwrap_numberparsing_detail` (9 backends) so GCC 16
  does not emit duplicate anonymous-namespace symbols in header-mix TUs;
  [patches/0004-inline-parse-float-fallback.patch](patches/0004-inline-parse-float-fallback.patch) does the same for
  `parse_float_fallback`, without which a pure-import program that reads a floating-point number on demand does not
  link on GCC 16. Lookup and ABI are unchanged.
- **On GCC, prefer `import` alone for On-Demand parsing.** A translation unit that also includes `<simdjson.h>` works
  for what [the header-mix test](tests/header_mix_test.cpp) does (DOM), but On-Demand number parsing in such a unit is
  still refused by GCC 16 ("symbol ... is already defined"): other internal-linkage helpers of the headers, which
  these patches do not rename, are emitted twice.
- **Platform-guarded exports.** `simdjson::padded_memory_map` is guarded by `SIMDJSON_HAS_PADDED_MEMORY_MAP` (POSIX
  only) and `simdjson::dom::stage1_worker` is guarded by `SIMDJSON_THREADS_ENABLED` (upstream `#undef`s it on Apple
  debug builds without `__OPTIMIZE__`).
- **Compiler/arch macros are skipped.** Warning-suppression, platform detection and internal dispatch macros are listed
  in `[skip]` in [surface.toml](surface.toml) (matching the Linux x86_64 CI audit target).
- **Every `#include` before the first `import`.** Including `<simdjson.h>` alongside the module names the same
  entities ([the header-mix test](tests/header_mix_test.cpp); see the GCC limit above).

Tests: [tests/](tests) (`python3 tools/test_module.py simdjson`): On-Demand parsing (floating-point numbers included), DOM parsing and error codes,
`padded_string` / `minify` / `validate_utf8`, `SIMDJSON_TRY` (headerless), macros, and header mix.
Export audit: [surface.toml](surface.toml). Template: [templates/simdjson](../../templates/simdjson).
