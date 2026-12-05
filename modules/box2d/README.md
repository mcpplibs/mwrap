# box2d

[Box2D](https://github.com/erincatto/box2d) 3.2.0, built in: 2D rigid-body physics.
The implementation is `compat.box2d@3.2.0`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/box2d](../../upstreams/box2d/upstream.toml).

| Feature | What it adds |
|---|---|
| `box2d` | the modules below |

Modules:

- [`import mcpplibs.mwrap.box2d;`](src/box2d.cppm)
- [`import mcpplibs.mwrap.box2d.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/box2d/macros.hpp>`](../../include/mwrap/box2d/macros.hpp) (include before the imports).

Templates: [`box2d`](../../templates/box2d) (`mcpp new app --template mcpplibs.mwrap@<version>:box2d`).

Tests: [tests/](tests) (`python3 tools/test_module.py box2d`).

Migrated from [mcpplibs/box2d-m](https://github.com/mcpplibs/box2d-m) at `mwrap-3.2.0.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
