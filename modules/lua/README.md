# lua

[Lua](https://www.lua.org/) 5.4.7, built in: the embeddable Lua language.
The implementation is `compat.lua@5.4.7`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/lua](../../upstreams/lua/upstream.toml).

| Feature | What it adds |
|---|---|
| `lua` | the modules below |

Modules:

- [`import mcpplibs.mwrap.lua;`](src/lua.cppm)
- [`import mcpplibs.mwrap.lua.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/lua/macros.hpp>`](../../include/mwrap/lua/macros.hpp) (include before the imports).

Templates: [`lua`](../../templates/lua) (`mcpp new app --template mcpplibs.mwrap@<version>:lua`).

Tests: [tests/](tests) (`python3 tools/test_module.py lua`).

Migrated from [mcpplibs/lua-m](https://github.com/mcpplibs/lua-m) at `mwrap-5.4.7.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
