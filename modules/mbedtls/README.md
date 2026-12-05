# mbedtls

[Mbed TLS](https://github.com/Mbed-TLS/mbedtls) 3.6.8, built in: compact TLS and cryptography for embedded use.
The implementation is `compat.mbedtls@3.6.8`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/mbedtls](../../upstreams/mbedtls/upstream.toml).

| Feature | What it adds |
|---|---|
| `mbedtls` | the modules below |

Modules:

- [`import mcpplibs.mwrap.mbedtls;`](src/mbedtls.cppm)
- [`import mcpplibs.mwrap.mbedtls.md;`](src/md.cppm)
- [`import mcpplibs.mwrap.mbedtls.md5;`](src/md5.cppm)
- [`import mcpplibs.mwrap.mbedtls.sha1;`](src/sha1.cppm)
- [`import mcpplibs.mwrap.mbedtls.sha256;`](src/sha256.cppm)
- [`import mcpplibs.mwrap.mbedtls.sha3;`](src/sha3.cppm)
- [`import mcpplibs.mwrap.mbedtls.sha512;`](src/sha512.cppm)

Templates: [`mbedtls`](../../templates/mbedtls) (`mcpp new app --template mcpplibs.mwrap@<version>:mbedtls`).

Tests: [tests/](tests) (`python3 tools/test_module.py mbedtls`).

Migrated from [mcpplibs/mbedtls-m](https://github.com/mcpplibs/mbedtls-m) at `mwrap-3.6.8.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
