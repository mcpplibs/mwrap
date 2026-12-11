# freetype

[FreeType](https://gitlab.freedesktop.org/freetype/freetype) 2.13.3, built in: font loading and glyph rasterization.
The implementation is `compat.freetype@2.13.3`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/freetype](../../upstreams/freetype/upstream.toml).

| Feature | What it adds |
|---|---|
| `freetype` | the modules below |

Modules:

- [`import mcpplibs.mwrap.freetype;`](src/freetype.cppm)
- [`import mcpplibs.mwrap.freetype.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/freetype/macros.hpp>`](../../include/mwrap/freetype/macros.hpp) (include before the imports).

Templates: [`freetype`](../../templates/freetype) (`mcpp new app --template mcpplibs.mwrap@<version>:freetype`).

Tests: [tests/](tests) (`python3 tools/test_module.py freetype`).

Migrated from [mcpplibs/freetype-m](https://github.com/mcpplibs/freetype-m) at `mwrap-2.13.3.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
