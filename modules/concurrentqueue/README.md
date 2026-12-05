# concurrentqueue

[moodycamel::ConcurrentQueue](https://github.com/cameron314/concurrentqueue) 1.0.5, built in: a fast lock-free multi-producer multi-consumer queue.
The implementation is `compat.concurrentqueue@1.0.5`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/concurrentqueue](../../upstreams/concurrentqueue/upstream.toml).

| Feature | What it adds |
|---|---|
| `concurrentqueue` | the modules below |
| `concurrentqueue-c-api` | `modules/concurrentqueue/src/c_api/*.cppm` |
| `concurrentqueue-no-thread-local` | `MOODYCAMEL_NO_THREAD_LOCAL` |

Modules:

- [`import mcpplibs.mwrap.concurrentqueue;`](src/concurrentqueue.cppm)
- [`import mcpplibs.mwrap.concurrentqueue.c_api;`](src/c_api/c_api.cppm)
- [`import mcpplibs.mwrap.concurrentqueue.macros;`](src/macros.cppm)

The macros that have to stay macros: [`<mwrap/concurrentqueue/config.hpp>`](../../include/mwrap/concurrentqueue/config.hpp), [`<mwrap/concurrentqueue/macros.hpp>`](../../include/mwrap/concurrentqueue/macros.hpp) (include before the imports).

Templates: [`concurrentqueue`](../../templates/concurrentqueue) (`mcpp new app --template mcpplibs.mwrap@<version>:concurrentqueue`).

Tests: [tests/](tests) (`python3 tools/test_module.py concurrentqueue`).

Migrated from [mcpplibs/concurrentqueue-m](https://github.com/mcpplibs/concurrentqueue-m) at `mwrap-1.0.5.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
