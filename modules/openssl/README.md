# openssl

OpenSSL: TLS and general-purpose cryptography. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/openssl-m](https://github.com/mcpplibs/openssl-m), as the package `mcpplibs.mwrap.openssl`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["openssl"]`. The feature depends on the package at the release that `[feature-deps.openssl]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.openssl;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.openssl` itself.
- The library it links is OpenSSL's own build, made when the package is installed; it is the OpenSSL that the grpc feature links too, so a program with both links one.

This directory holds only this file.
