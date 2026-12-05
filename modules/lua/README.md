# lua

Lua 5.4.7, official: the feature `lua` depends on the package
[`mcpplibs.mwrap.lua`](https://github.com/mcpplibs/lua-m) 5.4.7.1, which provides
`import mcpplibs.mwrap.lua;`. The wrapper, its documentation and its upstream record are in that
repository; a program that wants another version of Lua depends on the package itself.

This directory holds only the tests of the feature: [tests/](tests) (`python3 tools/test_module.py lua`).
