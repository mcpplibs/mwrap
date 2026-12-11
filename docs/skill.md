---
name: mcpplibs-mwrap
description: Use when a C++23 program needs an established C or C++ library (zlib, zstd, lz4, cJSON, SQLite, Lua, libpng, Dear ImGui, ...) as a module - turn on its feature of mcpplibs.mwrap and `import mcpplibs.mwrap.<lib>;`.
---

# mcpplibs.mwrap

One package, one feature per library. A wrapper keeps the upstream names: only the `#include`
becomes an `import`. No library is on by default.

## Use a library

```toml
[dependencies]
mcpplibs.mwrap = { version = "2026.12.12.1", features = ["zlib", "cjson"] }
```

```cpp
import std;
import mcpplibs.mwrap;                 // every library whose feature is on: cJSON and zlib here

int main() {
    cJSON* doc = cJSON_Parse(R"({"a": 1})");
    std::println("{}", zlibVersion());
    cJSON_Delete(doc);
}
```

- `import mcpplibs.mwrap;` is the umbrella: it re-exports the module of each feature that is on. With
  **several features on, import the modules you use** (`import mcpplibs.mwrap.cjson; import mcpplibs.mwrap.zlib;`):
  the names of different libraries stay apart, a file loads only what it uses, and a clash points at the file
  that imports both. Say so when you write code for a project that turns on more than one library.
- mcpp 2026.12.12.1 or later (`[package] mcpp`): on Linux an earlier mcpp (2026.11.27.1 to 2026.12.9.1) refuses a program that
  uses `imgui` or `slint` with "libX11.so.6 is linked from one file and loaded from another".
- The module is `mcpplibs.mwrap.<lib>`; the feature is `<lib>` (a sub-feature is `<lib>-<name>`,
  for example `cjson-utils`). "The features" below lists every one.
- Macros: constants and computing macros are in `mcpplibs::mwrap::<lib>::macros`
  (`import mcpplibs.mwrap.<lib>.macros;`). A macro that has to stay one (a loop, token pasting) is in
  `<mwrap/<lib>/macros.hpp>`: include it before the imports.
- Not yet published: depend by repository, `mcpplibs.mwrap = { git = "https://github.com/mcpplibs/mwrap.git", features = [...] }`.
- Do not depend on the old package `mcpplibs.mwrap.<lib>` (zlib-m, lua-m, ...) and the collection's feature
  of the same library together: mcpp refuses two modules of one name. Use one of them.
- A complex library (opencv, ffmpeg, boost, ...) is a repository of its own, `mcpplibs/<lib>-m`, package
  `mcpplibs.mwrap.<lib>`. Once it is a feature of the collection, turn it on the same way; until then
  depend on its package: `mcpplibs.mwrap.opencv = "5.0.0.1"`. Writing both that and the collection in
  one table quotes the collection's key: `"mcpplibs.mwrap" = { ... }`.

## Look at a project

When the user asks what mwrap can do for their project: read its `mcpp.toml`, its `#include`s and its
`[dependencies]` (a vendored copy, a `compat.*` package or a hand-written C binding of a library the
collection has is a candidate for a feature). Name the features that fit and what each replaces, say
which libraries it would not touch, and ask what the user wants to know or do before changing anything.

## Find and learn a library

```
mcpp search mwrap                                   # the packages of the collection and the standalone ones
mcpp info mcpplibs.mwrap --fetch                    # features, versions, license
mcpp new demo --template mcpplibs.mwrap@2026.12.12.1:zlib # a runnable project for the library
mcpp new --list-templates mcpplibs.mwrap@2026.12.12.1
```

A library's page is `modules/<lib>/README.md` in the package (features, modules, macros, one example);
its tests in `modules/<lib>/tests/tests/` show the API in use. The export list is `modules/<lib>/src/<lib>.cppm`.
The upstream's own documentation is the API reference: the names are the same.

## The features

<!-- features:begin (tools/gen_readme.py writes this block from catalog.toml and mcpp.toml) -->

Turn on by name, `features = ["<feature>", ...]`:

- Compression: `zlib`, `zstd`, `xz`, `libarchive`, `lz4`
- Cryptography and hashing: `mbedtls`, `xxhash`
- Text and fonts: `freetype`, `harfbuzz`, `fribidi`, `sheenbidi`, `utf8proc`
- Images: `libpng`, `libwebp`, `wuffs`
- Audio and video: `libvpx`, `opus`, `miniaudio`, `dr_libs`
- Scripting and language bindings: `lua`, `quickjs_ng`, `pocketpy`
- Serialization and RPC: `cjson`
- Databases: `sqlite3`
- Base libraries and runtime: `libc`, `abseil`, `mimalloc`, `concurrentqueue`
- Geometry, physics and animation: `box2d`
- GUI and platform: `imgui`, `slint`, `accesskit`, `godot_cpp`
- AI inference: `llamacpp`
- Sub-features: `cjson-utils`, `concurrentqueue-c-api`, `concurrentqueue-no-thread-local`, `imgui-app`, `imgui-docking`, `imgui-docking-full`, `imgui-viewports`, `libwebp-demux`, `libwebp-mux`

In repositories of their own, not features yet (depend on the package `mcpplibs.mwrap.<lib>`): `openssl`, `md4c`, `libjpeg_turbo`, `basis_universal`, `opencv`, `ffmpeg`, `nanobind`, `protobuf`, `grpc`, `boost`, `jolt`, `manifold`, `meshoptimizer`, `cgltf`, `recastnavigation`, `acl`, `sdl3`, `onnxruntime`.

<!-- features:end -->

## Add a library to the collection

Read `.agents/skills/mwrap-add-library/SKILL.md` in the repository (https://github.com/mcpplibs/mwrap) and `docs/contributing.md`.
Check first that the library is known (upstream 1000+ stars, or the user's own `-m` repository at 100+ stars over a headers-only
upstream) and has no C++ modules upstream (then it goes to mcpp-index); otherwise stop and say so, and suggest a repository of
the user's own, `<owner>/<lib>-m`. An issue first, then one pull request: the user reviews it by hand and leaves the comment.

## Related

- `mcpp --agent-skill-doc`, `mcpp add --agent-skill-doc`: the build tool's own sheets.
- `spec/mwrap.md`: how any library is wrapped as modules; `docs/collection.md`: what the collection admits.
