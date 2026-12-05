# zlib

zlib 1.3.2, official: the feature `zlib` depends on the package
[`mcpplibs.mwrap.zlib`](https://github.com/mcpplibs/zlib-m) 1.3.2.1, which provides
`import mcpplibs.mwrap.zlib;`. The wrapper, its documentation and its upstream record are in that
repository; a program that wants another version of zlib depends on the package itself.

This directory holds only the tests of the feature: [tests/](tests) (`python3 tools/test_module.py zlib`).
