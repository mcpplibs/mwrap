# libjpeg_turbo

libjpeg-turbo: SIMD-accelerated JPEG coding. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/libjpeg-turbo-m](https://github.com/mcpplibs/libjpeg-turbo-m), as the package `mcpplibs.mwrap.libjpeg_turbo`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["libjpeg_turbo"]`. The feature depends on the package at the release that `[feature-deps.libjpeg_turbo]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.libjpeg_turbo;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.libjpeg_turbo` itself.
- The API is TurboJPEG's (compression, decompression, lossless transforms). The package vendors libjpeg-turbo, under the IJG and Modified BSD licenses, and deploys their texts beside programs.

This directory holds only this file.
