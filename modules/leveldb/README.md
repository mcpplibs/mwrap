# leveldb

[LevelDB](https://github.com/google/leveldb) 1.23, built in: fast key-value storage library
providing an ordered mapping from string keys to string values (BSD-3-Clause, without snappy or
crc32c). Upstream record: [upstreams/leveldb](../../upstreams/leveldb/upstream.toml).

| Feature | Modules |
|---|---|
| `leveldb` | `import mcpplibs.mwrap.leveldb;`: `<leveldb/db.h>` et al. (`namespace leveldb`) and `<leveldb/c.h>` (`leveldb_*`) |

No `macros.hpp` or `.macros` module is needed.

```cpp
import std;
import mcpplibs.mwrap.leveldb;

int main() {
    auto dir = std::filesystem::temp_directory_path() / "mwrap_leveldb_quickstart";
    std::filesystem::remove_all(dir);
    leveldb::Options opts;
    opts.create_if_missing = true;
    leveldb::DB* db = nullptr;
    auto st = leveldb::DB::Open(opts, dir.string(), &db);
    if (st.ok()) {
        db->Put(leveldb::WriteOptions{}, "hello", "world");
        std::string val;
        db->Get(leveldb::ReadOptions{}, "hello", &val);
        std::println("leveldb {}.{}: hello={}", leveldb::kMajorVersion, leveldb::kMinorVersion, val);
        delete db;
    }
    std::filesystem::remove_all(dir);
}
```

## What to know

- **Built-in codecs only.** `compat.leveldb` compiles with `HAVE_CRC32C=0` and `HAVE_SNAPPY=0`
  (no external snappy/crc32c dependencies), using inline `port/port_config.h` with platform guards
  for `HAVE_FDATASYNC`, `HAVE_FULLFSYNC`, and `HAVE_O_CLOEXEC`.
- **Module compatibility patch.** [patches/0001-module-fixes.patch](patches/0001-module-fixes.patch)
  converts `leveldb::kMajorVersion` and `leveldb::kMinorVersion` in `db.h` from `static const` to
  `inline constexpr`, and moves `<stdarg.h>`, `<stddef.h>`, and `<stdint.h>` outside `extern "C"`
  in `c.h` for GCC 16 compatibility.
- **Compat header test.** `compat.leveldb` is authored in this repository (plain upstream URL, not
  yet in `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<leveldb/db.h>` / `<leveldb/c.h>`
  before `import mcpplibs.mwrap.leveldb;` names the same entities
  ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py leveldb`): C++ `DB` Put/Get/`WriteBatch`/
`Iterator` round-trip, C API `leveldb_open`/`leveldb_put`/`leveldb_get`/`leveldb_close`,
`tests/compat/`, header mix, and `quickstart` template. Export audit: [surface.toml](surface.toml).
Template: [templates/leveldb](../../templates/leveldb).
