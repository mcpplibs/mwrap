# cjson

[cJSON](https://github.com/DaveGamble/cJSON) 1.7.19, built in: `compat.cjson` builds `cJSON.c`
and these units make it a module. Upstream record: [upstreams/cjson](../../upstreams/cjson/upstream.toml).

| Feature | Modules |
|---|---|
| `cjson` | `import mcpplibs.mwrap.cjson;`: every function and type of `cJSON.h`, re-exporting `mcpplibs.mwrap.cjson.macros` |
| `cjson-utils` | `import mcpplibs.mwrap.cjson.utils;`: JSON Pointer, Patch and Merge Patch of `cJSON_Utils.h` (implies `cjson`) |

The macros of `cJSON.h` are in `mcpplibs::mwrap::cjson::macros`: the type flags (`cJSON_String`, …),
the version and the limits as constants, and `cJSON_SetIntValue`, `cJSON_SetNumberValue`,
`cJSON_SetBoolValue` as functions that evaluate each argument once. The loop
`cJSON_ArrayForEach` stays a macro: include `<mwrap/cjson/macros.hpp>` before the imports.

```cpp
#include <mwrap/cjson/macros.hpp>
import mcpplibs.mwrap.cjson;

cJSON* array = cJSON_Parse("[1, 2, 3]");
cJSON* item = nullptr;
cJSON_ArrayForEach(item, array) { /* item->valuedouble */ }
```

Tests: [tests/](tests) (`python3 tools/test_module.py cjson`). Export audit: [surface.toml](surface.toml).
