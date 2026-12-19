# ffmpeg

FFmpeg: Decoding, encoding and muxing audio and video. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/ffmpeg-m](https://github.com/mcpplibs/ffmpeg-m), as the package `mcpplibs.mwrap.ffmpeg`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["ffmpeg"]`. The feature depends on the package at the release that `[feature-deps.ffmpeg]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.ffmpeg;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.ffmpeg` itself.
- The package builds FFmpeg from source and deploys FFmpeg's license texts (LGPL and GPL) beside programs; read them for the build you ship.

This directory holds only this file.
