# jolt

Jolt Physics: Multithreaded 3D rigid-body physics. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/jolt-m](https://github.com/mcpplibs/jolt-m), as the package `mcpplibs.mwrap.jolt`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["jolt"]`. The feature depends on the package at the release that `[feature-deps.jolt]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.jolt;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.jolt` itself.
- The package vendors Jolt Physics, under the MIT license, and builds it for cross-platform determinism.

This directory holds only this file.
