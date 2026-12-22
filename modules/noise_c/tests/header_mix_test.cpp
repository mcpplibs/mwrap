// A unit that includes <noise/protocol.h> and imports the module: every #include before the first import. The header's
// macros are active here.
#include <noise/protocol.h>
import mcpplibs.mwrap.noise_c;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_header_mix{"the header and the module name the same entities", tag{"header-mix"}, [] {
    NoiseProtocolId id{};
    expect(eq(noise_protocol_name_to_id(&id, "Noise_XX_25519_ChaChaPoly_SHA256", 32), NOISE_ERROR_NONE));
    expect(eq(id.pattern_id, NOISE_PATTERN_XX) && eq(id.dh_id, NOISE_DH_CURVE25519));
}};
