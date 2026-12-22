# lmdb

[LMDB](https://github.com/LMDB/lmdb) 1.0.2, built in: Symas Lightning Memory-Mapped Database embedded transactional
B+tree key-value store (OLDAP-2.8). Upstream record:
[upstreams/lmdb](../../upstreams/lmdb/upstream.toml).

| Feature | Modules |
|---|---|
| `lmdb` | `import mcpplibs.mwrap.lmdb;`: `<lmdb.h>`, re-exporting `mcpplibs.mwrap.lmdb.macros` |

All portable `MDB_*` constants, `MDB_VERINT`, and the legacy `mdb_open` / `mdb_close` aliases live in
`mcpplibs::mwrap::lmdb::macros` (no `macros.hpp` is needed).

```cpp
import std;
import mcpplibs.mwrap.lmdb;

int main() {
    int major = 0, minor = 0, patch = 0;
    std::println("{}", mdb_version(&major, &minor, &patch));
}
```

## What to know

- **Format and stringifier macros skipped.** `MDB_FMT_Z`, `MDB_PRIy`, `MDB_SCNy`, `MDB_VERSTR`, and `MDB_VERFOO`
  are printf/scanf token-pasting or stringifying helper macros and are skipped in [surface.toml](surface.toml).
- **Alias macros converted.** `mdb_open` and `mdb_close` (compat aliases for `mdb_dbi_open` and `mdb_dbi_close`)
  and `MDB_VERINT` are exported as inline C++ functions from `mcpplibs.mwrap.lmdb.macros`.
- **Compat header test.** `compat.lmdb` is authored in this repository (plain upstream URL, not yet in
  `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<lmdb.h>` before `import mcpplibs.mwrap.lmdb;` names
  the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py lmdb`): environment creation, put/get/del transactions,
cursors, `MDB_DUPSORT`, stats, error strings, `tests/compat/`, macros, header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/lmdb](../../templates/lmdb).
