# nanobind

nanobind: Small, fast Python bindings for C++. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/nanobind-m](https://github.com/mcpplibs/nanobind-m), as the package `mcpplibs.mwrap.nanobind`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["nanobind"]`. The feature depends on the package at the release that `[feature-deps.nanobind]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.nanobind;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.nanobind` itself.
- The package compiles the nanobind runtime in (its default feature `runtime`); its tests embed Python.

This directory holds only this file.
