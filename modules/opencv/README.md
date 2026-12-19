# opencv

OpenCV: Computer vision and image processing. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/opencv-m](https://github.com/mcpplibs/opencv-m), as the package `mcpplibs.mwrap.opencv`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["opencv"]`. The feature depends on the package at the release that `[feature-deps.opencv]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.opencv;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.opencv` itself.
- `features = ["opencv"]` alone brings OpenCV's core, the package's default. Its modules and codecs are the package's own features, each turned on by the sub-feature of the same name: `opencv-all-modules`, `opencv-calib`, `opencv-dnn`, `opencv-features`, `opencv-flann`, `opencv-geometry`, `opencv-highgui`, `opencv-imgcodecs`, `opencv-imgcodecs-jpeg`, `opencv-imgcodecs-png`, `opencv-imgcodecs-webp`, `opencv-imgproc`, `opencv-objdetect`, `opencv-photo`, `opencv-ptcloud`, `opencv-stereo`, `opencv-stitching`, `opencv-video`, `opencv-videoio`, `opencv-videoio-ffmpeg`.
- Not mirrored, so a program that wants one depends on the package itself: the platform back ends (`videoio-v4l2`, `highgui-gtk3`, ...), `simd` and `unifont`, and `dnn-onnxruntime`, which asks for an onnxruntime other than the one the `onnxruntime` feature locks, so the two cannot be on together.

This directory holds only this file.
