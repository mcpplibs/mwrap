# boost

Boost: Peer-reviewed portable C++ libraries. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/boost-m](https://github.com/mcpplibs/boost-m), as the package `mcpplibs.mwrap.boost`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["boost"]`. The feature depends on the package at the release that `[feature-deps.boost]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.boost;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.boost` itself.
- The package is an upstream-preserving wrapper of the Boost tree, one module per Boost library (`mcpplibs.mwrap.boost.<library>`); its own features select the libraries. The Boost tree is under the Boost Software License, which the package deploys beside programs.

This directory holds only this file.
