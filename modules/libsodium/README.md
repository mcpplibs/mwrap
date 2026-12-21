# libsodium

[libsodium](https://libsodium.org) 1.0.22, built in: signatures (Ed25519), key exchange (X25519), the AEADs
(ChaCha20-Poly1305, XChaCha20-Poly1305, AEGIS-128L and -256, AES-256-GCM), secret and public-key boxes, secret streams,
hashes (BLAKE2b, SHA-2, SHA-3, the SHAKE and TurboSHAKE XOFs), HKDF, password hashing (Argon2, scrypt), ML-KEM-768 and
X-Wing, Ristretto255, constant-time helpers and a CSPRNG. `compat.libsodium` builds every C source of the release
archive (ISC) with the configuration upstream's build.zig writes; these units make it a module. Upstream record:
[upstreams/libsodium](../../upstreams/libsodium/upstream.toml).

| Feature | Modules |
|---|---|
| `libsodium` | `import mcpplibs.mwrap.libsodium;`: `<sodium.h>` (and the deprecated `crypto_sign_edwards25519sha512batch.h` it leaves out), re-exporting `mcpplibs.mwrap.libsodium.macros` |

The macros are in `mcpplibs::mwrap::libsodium::macros`: every primitive's sizes, limits, names and parameters, the
version, the base64 variants, `randombytes_salsa20_implementation` (the old name of the internal generator) as a
reference, and `sodium_base64_ENCODED_LEN` as a `constexpr` function with upstream's expression.

```cpp
import mcpplibs.mwrap.libsodium;
using namespace mcpplibs::mwrap::libsodium::macros;

if (sodium_init() < 0) return;                                   // once, before anything else
std::array<unsigned char, crypto_sign_PUBLICKEYBYTES> public_key;
std::array<unsigned char, crypto_sign_SECRETKEYBYTES> secret_key;
crypto_sign_keypair(public_key.data(), secret_key.data());
std::array<unsigned char, crypto_sign_BYTES> signature;
crypto_sign_detached(signature.data(), nullptr, message, size, secret_key.data());
bool good = crypto_sign_verify_detached(signature.data(), message, size, public_key.data()) == 0;
```

## What to know

- **C code, upstream's dispatch.** The assembly is not built (curve25519's sandy2x, salsa20's xmm6): the C code
  serves. On x86_64 upstream's runtime dispatch still picks its SSE2 to AVX-512 and AES-NI code (each file turns its
  instructions on for itself, no `-m` flag reaches the rest); on aarch64 the ARMv8 crypto code.
- **The Web.** On `wasm32-emscripten` the portable code serves and randomness is the browser's `crypto.getRandomValues`
  (node's crypto under node); the tests pass there too.
- **Static.** The feature builds a static library: `SODIUM_STATIC` is defined for the package and the module, so
  nothing asks for `dllimport` on Windows.
- Call `sodium_init()` first; it is safe to call more than once.

Tests: [tests/](tests) (`python3 tools/test_module.py libsodium`): Ed25519 against RFC 8032's vectors (tests 1, 2, 3 and
SHA(abc)) with a forgery refused; X25519 against RFC 7748's; ChaCha20-Poly1305 against RFC 8439's with a changed byte
and tag refused; SHA-512 and BLAKE2b of "abc"; the CSPRNG, the constant-time helpers and base64; the macros, a header
mix, and a compat header test — under gcc 16.1, llvm 23.1.3 and on `wasm32-emscripten`. Export audit:
[surface.toml](surface.toml). Template: [templates/libsodium](../../templates/libsodium).
