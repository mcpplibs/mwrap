---
name: mcpplibs-mwrap
description: Use when a C++23 program needs a well-known C or C++ library (zlib, zstd, lz4, cJSON, SQLite, Lua, libpng, Dear ImGui, ...) as a module - turn on its feature of mcpplibs.mwrap and `import mcpplibs.mwrap.<lib>;`.
---

# mcpplibs.mwrap

One package, one feature per library. A wrapper keeps the upstream names: only the `#include`
becomes an `import`. No library is on by default.

## Use a library

```toml
[dependencies]
mcpplibs.mwrap = { version = "2026.12.18.2", features = ["zlib", "cjson"] }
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
- Do not depend on the old package `mcpplibs.mwrap.<lib>` (zlib-m, lua-m, ...) and the collection's feature
  of the same library together: mcpp refuses two modules of one name. Use one of them.
- A complex library (opencv, ffmpeg, boost, ...) is a repository of its own and has no feature here: run
  `mcpp info <its package> --agent-skill-doc` for its own sheet. A manifest that names the collection and such a package quotes
  one of the two keys, `"mcpplibs.mwrap" = { ... }`.

## Look at a project

When the user asks what mwrap can do for their project: read its `mcpp.toml`, its `#include`s and its
`[dependencies]` (a vendored copy, a `compat.*` package or a hand-written C binding of a library the
collection has is a candidate for a feature). Name the features that fit and what each replaces, say
which libraries it would not touch, and ask what the user wants to know or do before changing anything.

## Find and learn a library

```
mcpp search mwrap                                   # the packages of the collection and the standalone ones
mcpp info mcpplibs.mwrap --fetch                    # features, versions, license
mcpp new demo --template mcpplibs.mwrap@2026.12.18.2:zlib # a runnable project for the library
mcpp new --list-templates mcpplibs.mwrap@2026.12.18.2
```

A library's page is `modules/<lib>/README.md` in the package (features, modules, macros, one example);
its tests in `modules/<lib>/tests/` show the API in use. The export list is `modules/<lib>/src/<lib>.cppm`.
The upstream's own documentation is the API reference: the names are the same.

## The features

<!-- features:begin (tools/gen_readme.py writes this block from catalog.toml and mcpp.toml) -->

Turn on by name, `features = ["<feature>", ...]`:

- Audio and video: `dr_libs`, `libvpx`, `miniaudio`, `opus`
- Base libraries and runtime: `abseil`, `libc`
- Compression: `libarchive`, `lz4`, `xz`, `zlib`, `zstd`
- Cryptography and hashing: `mbedtls`, `xxhash`
- Databases: `sqlite3`
- Geometry, physics and animation: `acl`, `box2d`, `cgltf`, `manifold`, `meshoptimizer`, `recastnavigation`, `tinygltf`
- GUI and platform: `accesskit`, `godot_cpp`, `imgui`, `slint`
- Images: `basis_universal`, `libpng`, `libwebp`, `stb`, `wuffs`
- LLM infrastructure: `llamacpp`
- Logging, testing and tooling: `spdlog`
- Memory and concurrency: `concurrentqueue`, `mimalloc`
- Networking: `c_ares`
- Parsing and data formats: `cjson`, `md4c`
- Scripting and language bindings: `lua`, `pocketpy`, `quickjs_ng`
- Serialization and RPC: `glaze`
- Text, fonts and encodings: `freetype`, `fribidi`, `harfbuzz`, `sheenbidi`, `utf8proc`
- Sub-features: `cjson-utils`, `concurrentqueue-c-api`, `concurrentqueue-no-thread-local`, `imgui-app`, `imgui-docking`, `imgui-docking-full`, `imgui-viewports`, `libwebp-demux`, `libwebp-mux`, `recastnavigation-crowd`, `recastnavigation-debug-utils`, `recastnavigation-tilecache`, `spdlog-std-format`, `tinygltf-fs`

In repositories of their own, kept apart on purpose (no version crosses repositories), so not features: `mcpp info <package> --agent-skill-doc` prints each one's own sheet and how to use it. Packages: `mcpplibs.mwrap.openssl`, `mcpplibs.mwrap.libjpeg_turbo`, `mcpplibs.mwrap.opencv`, `mcpplibs.mwrap.ffmpeg`, `mcpplibs.mwrap.nanobind`, `mcpplibs.mwrap.protobuf`, `mcpplibs.mwrap.grpc`, `mcpplibs.mwrap.boost`, `mcpplibs.mwrap.jolt`, `mcpplibs.mwrap.sdl3`, `mcpplibs.mwrap.onnxruntime`.

<!-- features:end -->

## Add a library to the collection

Read `.agents/skills/mwrap-add-library/SKILL.md` in the repository (https://github.com/mcpplibs/mwrap) and `docs/contributing.md`.
Check first that the library is known (upstream 1000+ stars, or the user's own `-m` repository at 100+ stars over a headers-only
upstream) and has no C++ modules upstream (then it goes to mcpp-index); otherwise stop and say so, and suggest a repository of
the user's own, `<owner>/<lib>-m`. An issue first, then one pull request: the user reviews it by hand and leaves the comment.

## Related

- `mcpp --agent-skill-doc`, `mcpp add --agent-skill-doc`: the build tool's own sheets.
- `spec/mwrap.md`: how any library is wrapped as modules; `docs/collection.md`: what the collection admits.
