# onnxruntime

ONNX Runtime: ONNX model inference. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/onnxruntime-m](https://github.com/mcpplibs/onnxruntime-m), as the package `mcpplibs.mwrap.onnxruntime`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["onnxruntime"]`. The feature depends on the package at the release that `[feature-deps.onnxruntime]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.onnxruntime;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.onnxruntime` itself.
- The runtime comes from the `compat.onnxruntime` package that the wrapper depends on.

This directory holds only this file.
