// compat.noise-c through its header: the library is linked, knows its protocols and makes a handshake state.
#include <noise/protocol.h>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_compat_linked{"the library is linked", tag{"compat"}, [] {
    expect(eq(noise_init(), NOISE_ERROR_NONE));
    NoiseHandshakeState* state = nullptr;
    expect(eq(noise_handshakestate_new_by_name(&state, "Noise_XX_25519_ChaChaPoly_SHA256", NOISE_ROLE_INITIATOR), NOISE_ERROR_NONE));
    expect(state != nullptr);
    expect(eq(noise_handshakestate_free(state), NOISE_ERROR_NONE));
}};
