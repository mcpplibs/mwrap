# godot_cpp

[godot-cpp](https://github.com/godotengine/godot-cpp) 10.0.0, built in: c++ bindings for Godot GDExtension.
The implementation is `compat.godot-cpp@10.0.0`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/godot_cpp](../../upstreams/godot_cpp/upstream.toml).

| Feature | What it adds |
|---|---|
| `godot_cpp` | the modules below |

Modules:

- [`import mcpplibs.mwrap.godot_cpp;`](src/godot_cpp.cppm)
- [`import mcpplibs.mwrap.godot_cpp.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/godot_cpp/macros.hpp>`](../../include/mwrap/godot_cpp/macros.hpp) (include before the imports).

With `cl.exe`, a program that includes godot-cpp's headers this way sets `/Zc:__cplusplus`, as godot-cpp's own build does.

Templates: [`godot_cpp`](../../templates/godot_cpp) (`mcpp new app --template mcpplibs.mwrap@<version>:godot_cpp`).

Tests: [tests/](tests) (`python3 tools/test_module.py godot_cpp`).

Migrated from [mcpplibs/godot-cpp-m](https://github.com/mcpplibs/godot-cpp-m) at `mwrap-10.0.0.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
