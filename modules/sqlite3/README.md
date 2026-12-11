# sqlite3

[SQLite](https://sqlite.org/) 3.45.3, built in: the embedded SQL database engine.
The implementation is `compat.sqlite3@3.45.3`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/sqlite3](../../upstreams/sqlite3/upstream.toml).

| Feature | What it adds |
|---|---|
| `sqlite3` | the modules below |

Modules:

- [`import mcpplibs.mwrap.sqlite3;`](src/sqlite3.cppm)
- [`import mcpplibs.mwrap.sqlite3.macros;`](src/macros.cppm)

Templates: [`sqlite3`](../../templates/sqlite3) (`mcpp new app --template mcpplibs.mwrap@<version>:sqlite3`).

Tests: [tests/](tests) (`python3 tools/test_module.py sqlite3`).

Migrated from [Sunrisepeak/sqlite3-m](https://github.com/Sunrisepeak/sqlite3-m) at `5c00566`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
