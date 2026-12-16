# acl

[Animation Compression Library](https://github.com/nfrechette/acl) 2.1.0, built in: animation clips compressed
within a stated error and decompressed at any time, with the Realtime Math library (RTM 2.2.0) it is built on;
the same bits on every platform.
The implementation is `compat.acl@2.1.0` (header-only, over `compat.rtm@2.2.0`), with no SIMD intrinsics and no
floating-point contraction; these units make it a module, the upstream names unchanged.
Upstream record: [upstreams/acl](../../upstreams/acl/upstream.toml).

| Feature | What it adds |
|---|---|
| `acl` | the module below |

Module: [`import mcpplibs.mwrap.acl;`](src/acl.cppm): every exported name of the ACL and RTM headers in the
`acl` and `rtm` namespaces. ACL's one-line upstream compatibility patch (the `[[deprecated]]` position on
`BoneBitRate`) is applied by mcpp's dependency-edge `patches` from `modules/acl/patches/`; consumers through the
feature get the patched variant of `compat.acl` automatically. The patched dependency is a separate mcpp variant:
a program cannot depend on both the unpatched `compat.acl` and this variant at once, so depend on the feature `acl`
(or declare the same patch on the dependency edge) rather than adding `compat.acl` beside it.

```cpp
import std;
import mcpplibs.mwrap.acl;

int main() {
    acl::ansi_allocator allocator;
    acl::compression_settings settings = acl::get_default_compression_settings();
    std::println("ACL default error metric: {}", settings.error_metric == nullptr ? "uniform" : "custom");
}
```

Templates: [`acl`](../../templates/acl) (`mcpp new app --template mcpplibs.mwrap@<version>:acl`).

Tests: [tests/](tests) (`python3 tools/test_module.py acl`); [tests/compat](tests/compat) is the descriptor's own header test.
Migrated from [mcpplibs/acl-m](https://github.com/mcpplibs/acl-m) at `mwrap-2.1.0`, module names and API unchanged.
