# slint

Slint 1.19.0, standalone (a complex wrapper of its own repository): the feature `slint` depends on the package
[`mcpplibs.mwrap.slint`](https://github.com/mcpplibs/slint-m) 1.19.0.3, which provides
`import mcpplibs.mwrap.slint;`. The wrapper, its documentation and its upstream record are in that
repository; a program that wants another version of Slint depends on the package itself.

Slint is under its own three-way license (GPL-3.0-only, royalty-free or commercial); the package deploys its license texts.

This directory holds only the tests of the feature: [tests/](tests) (`python3 tools/test_module.py slint`).
