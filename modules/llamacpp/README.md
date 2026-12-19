# llamacpp

llama.cpp: LLM inference in C/C++. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/llama.cpp-m](https://github.com/mcpplibs/llama.cpp-m), as the package `mcpplibs.mwrap.llamacpp`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["llamacpp"]`. The feature depends on the package at the release that `[feature-deps.llamacpp]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.llamacpp;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, own features and other releases are in the repository; a program that wants
  another release depends on `mcpplibs.mwrap.llamacpp` itself.
- The feature brings the CPU backend, the package's default; its other backends are features of the package itself, and the repository's CI decodes a model.

This directory holds this file and the tests of the feature: [tests/](tests) (`python3 tools/test_module.py llamacpp`).
