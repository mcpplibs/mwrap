# llamacpp

llama.cpp: LLM inference in C/C++. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/llama.cpp-m](https://github.com/mcpplibs/llama.cpp-m), as the package `mcpplibs.mwrap.llamacpp`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["llamacpp"]`. The feature depends on the package at the release that `[feature-deps.llamacpp]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.llamacpp;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.llamacpp` itself.
- The feature brings the CPU backend, the package's default. Its other backends (`backend-vulkan`, `backend-metal`) depend on the platform and the hardware (Metal is for macOS only, and the package refuses it elsewhere), so they are not mirrored: a program that wants one depends on the package with that feature. The repository's CI decodes a model.

This directory holds this file and the tests of the feature: [tests/](tests) (`python3 tools/test_module.py llamacpp`).
