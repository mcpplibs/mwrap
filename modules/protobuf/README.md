# protobuf

Protocol Buffers: Protocol Buffers serialization. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/protobuf-m](https://github.com/mcpplibs/protobuf-m), as the package `mcpplibs.mwrap.protobuf`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["protobuf"]`. The feature depends on the package at the release that `[feature-deps.protobuf]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.protobuf;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, own features and other releases are in the repository; a program that wants
  another release depends on `mcpplibs.mwrap.protobuf` itself.
- `gzip`, `upb` and `codegen` (protoc, its module plugin and the build rule) are features of the package itself, so a program that needs one depends on the package with that feature. It is built on the Abseil that the grpc feature uses, so a program with both links one protobuf and one Abseil.

This directory holds only this file.
