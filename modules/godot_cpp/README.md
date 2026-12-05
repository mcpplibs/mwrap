# godot_cpp

godot-cpp 10.0.0, official: the feature `godot_cpp` depends on the package
[`mcpplibs.mwrap.godot_cpp`](https://github.com/mcpplibs/godot-cpp-m) 10.0.0.1, which provides
`import mcpplibs.mwrap.godot_cpp;`. The wrapper, its documentation and its upstream record are in that
repository; a program that wants another version of godot-cpp depends on the package itself.

The tests use godot-cpp's math types only: the types that call into the engine need a running Godot.

This directory holds only the tests of the feature: [tests/](tests) (`python3 tools/test_module.py godot_cpp`).
