# noise_c

[Noise-C](https://github.com/rweather/noise-c) (commit cfe25410, versioned 2023.12.06 by its commit date: upstream cuts no
releases), built in: the [Noise Protocol Framework](https://noiseprotocol.org) in C — handshake, symmetric and cipher
states for every fundamental pattern (N, K, X, NN … IX, and XXfallback), Curve25519 and Curve448, ChaChaPoly and AES-GCM,
SHA-256, SHA-512, BLAKE2s and BLAKE2b, Ed25519 signatures, names to identifiers and back. `compat.noise-c` builds its
protocol library with the libsodium back end (`compat.libsodium`, the collection's `libsodium`): Curve25519, ChaChaPoly,
AES-GCM, the SHA-2 hashes, BLAKE2b and Ed25519 are libsodium's, the rest Noise-C's own reference code. These units make it
a module. Upstream record: [upstreams/noise_c](../../upstreams/noise_c/upstream.toml).

| Feature | Modules |
|---|---|
| `noise_c` | `import mcpplibs.mwrap.noise_c;`: `<noise/protocol.h>`, re-exporting `mcpplibs.mwrap.noise_c.macros` |

The macros are in `mcpplibs::mwrap::noise_c::macros`: the algorithm, pattern, role, action and error identifiers, the
limits, and as functions `NOISE_ID`, the `NoiseBuffer` setters (`noise_buffer_set_input` and its siblings, taking the
buffer by reference) and `noise_new<T>()`.

```cpp
import mcpplibs.mwrap.noise_c;
using namespace mcpplibs::mwrap::noise_c::macros;

NoiseHandshakeState* state = nullptr;
noise_handshakestate_new_by_name(&state, "Noise_XX_25519_ChaChaPoly_BLAKE2b", NOISE_ROLE_INITIATOR);
noise_dhstate_set_keypair_private(noise_handshakestate_get_local_keypair_dh(state), key, 32);
noise_handshakestate_start(state);
NoiseBuffer out{};
noise_buffer_set_output(out, message, sizeof message);
noise_handshakestate_write_message(state, &out, nullptr);   // send out.data, out.size
```

## What to know

- **Noise revision 30.** Pre-shared keys are its `NoisePSK_` prefix, not the `psk0` … `psk3` modifiers of revision 32 and
  later, and the deferred patterns (NK1, X1X, …) are not there. The fundamental patterns are the same: cacophony's
  current vectors for them pass byte for byte.
- Call `noise_init()` once first. Every state is freed by its own `_free` function.
- The build compiles `src/protocol/internal.c` with `<sodium.h>` included first (upstream calls
  `crypto_aead_aes256gcm_is_available()` without it, which C99 compilers refuse); nothing of Noise-C is patched.

Tests: [tests/](tests) (`python3 tools/test_module.py noise_c`): cacophony's vectors for every fundamental pattern (240:
both curves, both ciphers, four hashes; [data/](tests/data)) — each handshake message, the handshake hash and the
transport messages equal byte for byte; the eight XX ones compiled in so that the Web runs them; an XX handshake between
fresh keys with a changed byte refused; the macros, a header mix, and a compat header test — under gcc 16.1, llvm 23.1.3
and on `wasm32-emscripten`. Export audit: [surface.toml](surface.toml). Template: [templates/noise_c](../../templates/noise_c).
