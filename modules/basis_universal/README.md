# basis_universal

[Basis Universal](https://github.com/BinomialLLC/basis_universal) 2.50, built in: its transcoder turns KTX2 and
`.basis` textures into pixels or a GPU's own compressed format.
The implementation is `compat.basis_universal@2.50`, built from the upstream release with
`-ffp-contract=off -DBASISD_SUPPORT_ASTC_HIGHER_OPAQUE_QUALITY=1` (every format and Zstandard on).
The Zstandard decoder is `compat.zstd` 1.5.7, the same version upstream bundles, so a program can link
`basis_universal` and `zstd` together without duplicate ZSTD symbols.
Upstream record: [upstreams/basis_universal](../../upstreams/basis_universal/upstream.toml).

| Feature | What it adds |
|---|---|
| `basis_universal` | the module below |

Module: [`import mcpplibs.mwrap.basis_universal;`](src/basis_universal.cppm): every name
`<transcoder/basisu_transcoder.h>` declares at namespace scope in `basist`, `basisu` and the namespaces inside them.
Upstream's internal-linkage constants are in `mcpplibs::mwrap::basis_universal` where they are constant expressions;
the header's static tables and non-constexpr constants stay reachable by including the header (as `tests/header_mix_test.cpp` shows).

```cpp
import std;
import mcpplibs.mwrap.basis_universal;

int main() {
    basist::basisu_transcoder_init();
    std::println("KTX2: {}, Zstandard: {}", basist::basisu_transcoder_supports_ktx2(),
                 basist::basisu_transcoder_supports_ktx2_zstd());
}
```

Templates: [`basis_universal`](../../templates/basis_universal) (`mcpp new app --template mcpplibs.mwrap@<version>:basis_universal`).

Tests: [tests/](tests) (`python3 tools/test_module.py basis_universal`); [tests/compat](tests/compat) is the descriptor's own header test.
Migrated from [mcpplibs/basis-universal-m](https://github.com/mcpplibs/basis-universal-m) at `mwrap-2.50.1`, module names and API unchanged.
