# harfbuzz

[HarfBuzz](https://github.com/harfbuzz/harfbuzz) 14.3.0, built in: text shaping for every script.
The implementation is `compat.harfbuzz@14.3.0`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/harfbuzz](../../upstreams/harfbuzz/upstream.toml).

| Feature | What it adds |
|---|---|
| `harfbuzz` | the modules below |
| `harfbuzz-no-freetype` | HarfBuzz built without its FreeType backend (`compat.harfbuzz/no-freetype`): fonts read by HarfBuzz's own `ot` functions, no FreeType linked; `mcpplibs.mwrap.harfbuzz.ft`'s functions are then not defined. Not with `sdl3_ttf`, which needs the backend |
| `harfbuzz-no-unused-api` | without the APIs a program that shapes and draws text need not call (`compat.harfbuzz/no-unused-api`): buffer serialisation, verification and messages, the MATH and meta tables, glyph names, style queries (the functions of the first ones are not defined, the others answer empty) |
| `harfbuzz-no-aat-vertical` | also without Apple's AAT shaping and vertical layout (`compat.harfbuzz/no-aat-vertical`) |
| `harfbuzz-math` | the MATH table's API kept in a `no-unused-api` build (`compat.harfbuzz/math`): what sets formulas |

Modules:

- [`import mcpplibs.mwrap.harfbuzz;`](src/harfbuzz.cppm)
- [`import mcpplibs.mwrap.harfbuzz.ft;`](src/ft.cppm)
- [`import mcpplibs.mwrap.harfbuzz.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/harfbuzz/macros.hpp>`](../../include/mwrap/harfbuzz/macros.hpp) (include before the imports).

Templates: [`harfbuzz`](../../templates/harfbuzz) (`mcpp new app --template mcpplibs.mwrap@<version>:harfbuzz`).

Tests: [tests/](tests) (`python3 tools/test_module.py harfbuzz`).

Migrated from [mcpplibs/harfbuzz-m](https://github.com/mcpplibs/harfbuzz-m) at `mwrap-14.3.0.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
