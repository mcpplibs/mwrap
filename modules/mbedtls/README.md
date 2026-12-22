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
- [`import mcpplibs.mwrap.mbedtls.ssl;`](src/ssl.cppm): TLS and DTLS — configurations, contexts, the handshake, reading and writing
- [`import mcpplibs.mwrap.mbedtls.x509_crt;`](src/x509_crt.cppm): X.509 certificates — parsing, verification and writing (`mbedtls_x509write_crt_*`)
- [`import mcpplibs.mwrap.mbedtls.pk;`](src/pk.cppm): public-key contexts — parsing and writing keys
- [`import mcpplibs.mwrap.mbedtls.ecp;`](src/ecp.cppm): elliptic curves, key generation
- [`import mcpplibs.mwrap.mbedtls.ctr_drbg;`](src/ctr_drbg.cppm), [`entropy`](src/entropy.cppm): the random generator and its entropy
- [`import mcpplibs.mwrap.mbedtls.error;`](src/error.cppm): error codes as text
- [`import mcpplibs.mwrap.mbedtls.psa;`](src/psa.cppm): `psa_crypto_init`, which TLS 1.3 needs before a handshake

The macros these headers define are in each module's `.macros` module (`mcpplibs::mwrap::mbedtls::ssl::macros` and so on): the error codes and the constants a TLS client and server, and a certificate writer, pass (`MBEDTLS_SSL_IS_SERVER`, `MBEDTLS_SSL_VERIFY_REQUIRED`, `MBEDTLS_X509_CRT_VERSION_3`…); the rest are not exported yet. The headers' `static inline` functions (internal linkage: not exportable) are adapted in namespace `mcpplibs::mwrap::mbedtls` under the same names and signatures, each calling upstream's body (`src/*_inline.cpp`), as `mcpplibs::mwrap::mbedtls::mbedtls_pk_ec(key)`.

Templates: [`mbedtls`](../../templates/mbedtls) (`mcpp new app --template mcpplibs.mwrap@<version>:mbedtls`).

Tests: [tests/](tests) (`python3 tools/test_module.py mbedtls`).

Migrated from [mcpplibs/mbedtls-m](https://github.com/mcpplibs/mbedtls-m) at `mwrap-3.6.8.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
