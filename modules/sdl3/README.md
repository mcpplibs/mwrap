# sdl3

SDL 3: Windows, input, audio and graphics across platforms. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/sdl3-m](https://github.com/mcpplibs/sdl3-m), as the package `mcpplibs.mwrap.sdl3`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["sdl3"]`. The feature depends on the package at the release that `[feature-deps.sdl3]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.sdl3;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.sdl3` itself.
- The library it links is the `compat.sdl3` package that the wrapper depends on.

[tests/](tests) checks the switch `wayland` of that package (`python3 tools/test_module.py sdl3`): windows on a Wayland compositor
without Xwayland. A program asks for it with `compat.sdl3 = { version = "=3.4.18", features = ["wayland"] }` beside the feature.
