# grpc

gRPC: RPC over HTTP/2 with Protocol Buffers. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/grpc-m](https://github.com/mcpplibs/grpc-m), as the package `mcpplibs.mwrap.grpc`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["grpc"]`. The feature depends on the package at the release that `[feature-deps.grpc]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.grpc;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, own features and other releases are in the repository; a program that wants
  another release depends on `mcpplibs.mwrap.grpc` itself.
- Linux and macOS only: the package has no Windows entry in the index, so the feature does not resolve on Windows.

This directory holds only this file.
