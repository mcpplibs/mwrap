# slint

Slint: Declarative native GUI toolkit. A standalone library: a complex wrapper that is kept, built and tested in its own repository,
[mcpplibs/slint-m](https://github.com/mcpplibs/slint-m), as the package `mcpplibs.mwrap.slint`. This collection holds none of its source: the feature
only forwards the dependency.

- Turn it on: `features = ["slint"]`. The feature depends on the package at the release that `[feature-deps.slint]`
  of [mcpp.toml](../../mcpp.toml) pins, so each version of the collection locks one release of it.
- Use it: `import mcpplibs.mwrap.slint;` (`import mcpplibs.mwrap;` re-exports it while the feature is on).
- Its documentation, tests, upstream record, other releases and the features of its own that the collection does not mirror are
  in the repository; a program that wants one of those depends on `mcpplibs.mwrap.slint` itself.
- Slint is under its own three-way license (GPL-3.0-only, royalty-free or commercial); the package deploys its license texts.

This directory holds this file and the tests of the feature: [tests/](tests) (`python3 tools/test_module.py slint`).
