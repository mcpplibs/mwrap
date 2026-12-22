# quickjs_ng

[QuickJS-ng](https://github.com/quickjs-ng/quickjs) 0.17.0, built in: a small embeddable JavaScript engine.
The implementation is `compat.quickjs-ng@0.17.0`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/quickjs_ng](../../upstreams/quickjs_ng/upstream.toml).

| Feature | What it adds |
|---|---|
| `quickjs_ng` | the modules below |

Modules:

- [`import mcpplibs.mwrap.quickjs_ng;`](src/quickjs_ng.cppm)
- [`import mcpplibs.mwrap.quickjs_ng.macros;`](src/macros.cppm)

Both of `quickjs.h`'s representations of `JSValue`: the struct of 64-bit targets, and the NaN-boxed integer it uses where a pointer is 32 bits (`wasm32-emscripten`). `macros::JS_NAN_BOXING` says which; a value is taken apart by the `JS_VALUE_GET_*` functions, which are both's. `JSValueUnion` is there with the struct alone.

The macros that have to stay macros: [`<mwrap/quickjs_ng/macros.hpp>`](../../include/mwrap/quickjs_ng/macros.hpp) (include before the imports).

Templates: [`quickjs_ng`](../../templates/quickjs_ng) (`mcpp new app --template mcpplibs.mwrap@<version>:quickjs_ng`).

Tests: [tests/](tests) (`python3 tools/test_module.py quickjs_ng`).

Migrated from [mcpplibs/quickjs-ng-m](https://github.com/mcpplibs/quickjs-ng-m) at `mwrap-0.17.0.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
