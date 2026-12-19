# opencv

OpenCV: Computer vision and image processing. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/opencv-m](https://github.com/mcpplibs/opencv-m), as the package `mcpplibs.mwrap.opencv`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["opencv"]`. The feature depends on the package at the release that `[feature-deps.opencv]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.opencv;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, own features and other releases are in the repository; a program that wants
  another release depends on `mcpplibs.mwrap.opencv` itself.
- The feature brings the package as it is by default; OpenCV's other modules are features of the package itself (see its repository), so a program that needs one depends on the package with that feature.

This directory holds only this file.
