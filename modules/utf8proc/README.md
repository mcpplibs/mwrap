# utf8proc

[utf8proc](https://github.com/JuliaStrings/utf8proc) 2.10.0, built in: `compat.utf8proc` builds
the library (static, `UTF8PROC_STATIC`) and these units make it a module. Upstream record:
[upstreams/utf8proc](../../upstreams/utf8proc/upstream.toml).

| Feature | Modules |
|---|---|
| `utf8proc` | `import mcpplibs.mwrap.utf8proc;`: normalization, case folding, properties, width and grapheme breaks of `utf8proc.h`, re-exporting `mcpplibs.mwrap.utf8proc.macros` |

The option flags (`UTF8PROC_NULLTERM`, …) and property values (`UTF8PROC_CATEGORY_LU`, …) are
enumerators and are exported as they are. The version and error-code macros are constants in
`mcpplibs::mwrap::utf8proc::macros`.

```cpp
import mcpplibs.mwrap.utf8proc;

utf8proc_uint8_t* nfc = utf8proc_NFC(reinterpret_cast<const utf8proc_uint8_t*>("e\xCC\x81"));
std::free(nfc);  // "\xC3\xA9"
```

Tests: [tests/](tests) (`python3 tools/test_module.py utf8proc`). Export audit: [surface.toml](surface.toml).
