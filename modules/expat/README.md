# expat

[Expat](https://github.com/libexpat/libexpat) 2.7.1, built in: stream-oriented XML 1.0 parser (MIT). Upstream
record: [upstreams/expat](../../upstreams/expat/upstream.toml).

| Feature | Modules |
|---|---|
| `expat` | `import mcpplibs.mwrap.expat;`: `<expat.h>`, re-exporting `mcpplibs.mwrap.expat.macros` |

Portable `XML_*` version/status/feature constants live in `mcpplibs::mwrap::expat::macros` (no `macros.hpp` is
needed).

```cpp
import std;
import mcpplibs.mwrap.expat;

int main() {
    std::println("{}", XML_ExpatVersion());
}
```

## What to know

- **Cross-platform `compat.expat`.** Adopted from `mcpp-index` and extended from Linux-only to Linux, macOS
  (`HAVE_ARC4RANDOM_BUF`), and Windows (`XML_STATIC`, no POSIX headers). Tested directly in
  [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<expat.h>` before `import mcpplibs.mwrap.expat;`
  names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py expat`): element/attribute/character-data callbacks,
namespace-aware parsing (`XML_ParserCreateNS`), malformed-XML error reporting, `XML_ExpatVersionInfo`,
`tests/compat/`, macros, header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/expat](../../templates/expat).
