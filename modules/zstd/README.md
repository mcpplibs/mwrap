# zstd

Zstandard 1.5.7, official: the feature `zstd` depends on the package
[`mcpplibs.mwrap.zstd`](https://github.com/mcpplibs/zstd-m) 1.5.7.1, which provides
`import mcpplibs.mwrap.zstd;`. The wrapper, its documentation and its upstream record are in that
repository; a program that wants another version of Zstandard depends on the package itself.

This directory holds only the tests of the feature: [tests/](tests) (`python3 tools/test_module.py zstd`).
