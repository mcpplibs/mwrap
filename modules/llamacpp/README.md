# llamacpp

llama.cpp b10069, standalone (a complex wrapper of its own repository): the feature `llamacpp` depends on the package
[`mcpplibs.mwrap.llamacpp`](https://github.com/mcpplibs/llama.cpp-m) b10069.2, which provides
`import mcpplibs.mwrap.llamacpp;`. The wrapper, its documentation and its upstream record are in that
repository; a program that wants another version of llama.cpp depends on the package itself.

The feature brings the CPU backend (the package's default); its other backends are features of the package itself, and llama.cpp-m's CI decodes a model.

This directory holds only the tests of the feature: [tests/](tests) (`python3 tools/test_module.py llamacpp`).
