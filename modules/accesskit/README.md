# accesskit

[AccessKit](https://github.com/AccessKit/accesskit-c) 0.23.1, built in: cross-platform UI accessibility.
The implementation is `compat.accesskit@0.23.1`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/accesskit](../../upstreams/accesskit/upstream.toml).

| Feature | What it adds |
|---|---|
| `accesskit` | the modules below |

Modules:

- [`import mcpplibs.mwrap.accesskit;`](src/accesskit.cppm)

Templates: [`accesskit`](../../templates/accesskit) (`mcpp new app --template mcpplibs.mwrap@<version>:accesskit`).

Tests: [tests/](tests) (`python3 tools/test_module.py accesskit`).

Migrated from [mcpplibs/accesskit-m](https://github.com/mcpplibs/accesskit-m) at `mwrap-0.23.1.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
