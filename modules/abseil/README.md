# abseil

[Abseil](https://github.com/abseil/abseil-cpp) 20250512.1, built in: google's C++ common libraries.
The implementation is `compat.abseil@20250512.1`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/abseil](../../upstreams/abseil/upstream.toml).

| Feature | What it adds |
|---|---|
| `abseil` | the modules below |

Modules:

- [`import mcpplibs.mwrap.abseil;`](src/abseil.cppm)
- [`import mcpplibs.mwrap.abseil.algorithm;`](src/algorithm.cppm)
- [`import mcpplibs.mwrap.abseil.base;`](src/base.cppm)
- [`import mcpplibs.mwrap.abseil.cleanup;`](src/cleanup.cppm)
- [`import mcpplibs.mwrap.abseil.container;`](src/container.cppm)
- [`import mcpplibs.mwrap.abseil.crc;`](src/crc.cppm)
- [`import mcpplibs.mwrap.abseil.debugging;`](src/debugging.cppm)
- [`import mcpplibs.mwrap.abseil.flags;`](src/flags.cppm)
- [`import mcpplibs.mwrap.abseil.functional;`](src/functional.cppm)
- [`import mcpplibs.mwrap.abseil.hash;`](src/hash.cppm)
- [`import mcpplibs.mwrap.abseil.log;`](src/log.cppm)
- [`import mcpplibs.mwrap.abseil.macros;`](src/macros.cppm)
- [`import mcpplibs.mwrap.abseil.memory;`](src/memory.cppm)
- [`import mcpplibs.mwrap.abseil.meta;`](src/meta.cppm)
- [`import mcpplibs.mwrap.abseil.numeric;`](src/numeric.cppm)
- [`import mcpplibs.mwrap.abseil.random;`](src/random.cppm)
- [`import mcpplibs.mwrap.abseil.status;`](src/status.cppm)
- [`import mcpplibs.mwrap.abseil.strings;`](src/strings.cppm)
- [`import mcpplibs.mwrap.abseil.synchronization;`](src/synchronization.cppm)
- [`import mcpplibs.mwrap.abseil.time;`](src/time.cppm)
- [`import mcpplibs.mwrap.abseil.types;`](src/types.cppm)
- [`import mcpplibs.mwrap.abseil.utility;`](src/utility.cppm)

The macros that have to stay macros: [`<mwrap/abseil/macros.hpp>`](../../include/mwrap/abseil/macros.hpp) (include before the imports).

Templates: [`abseil`](../../templates/abseil) (`mcpp new app --template mcpplibs.mwrap@<version>:abseil`).

Tests: [tests/](tests) (`python3 tools/test_module.py abseil`).

Migrated from [mcpplibs/abseil-m](https://github.com/mcpplibs/abseil-m) at `mwrap-20250512.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
