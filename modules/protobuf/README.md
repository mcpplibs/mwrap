# protobuf

Protocol Buffers: Protocol Buffers serialization. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/protobuf-m](https://github.com/mcpplibs/protobuf-m), as the package `mcpplibs.mwrap.protobuf`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["protobuf"]`. The feature depends on the package at the release that `[feature-deps.protobuf]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.protobuf;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.protobuf` itself.
- The package's own features are the sub-features `protobuf-gzip` (the gzip streams), `protobuf-upb` (protobuf's C runtime) and `protobuf-codegen` (protoc, its module plugin and the `protogen` build rule: `import protogen;` in a `build.mcpp`; the feature's dependency is re-exported for it).
- It is built on the Abseil that the grpc feature uses, so a program with both links one protobuf and one Abseil.

This directory holds only this file.
