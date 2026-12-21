// The mapped macros under mcpplibs::mwrap::libsodium::macros: sizes, names and limits, the old alias of the internal
// random implementation, and sodium_base64_ENCODED_LEN as a constexpr function.
#include <string_view>
import mcpplibs.mwrap.libsodium;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::libsodium::macros;

static_assert(macros::crypto_sign_BYTES == 64 && macros::crypto_sign_PUBLICKEYBYTES == 32 && macros::crypto_sign_SECRETKEYBYTES == 64);
static_assert(macros::crypto_aead_chacha20poly1305_ietf_ABYTES == 16 && macros::crypto_aead_chacha20poly1305_ietf_NPUBBYTES == 12);
static_assert(macros::crypto_scalarmult_BYTES == 32 && macros::crypto_generichash_BYTES_MAX == 64);
static_assert(macros::sodium_base64_ENCODED_LEN(5, macros::sodium_base64_VARIANT_ORIGINAL) == 9);
static_assert(macros::sodium_base64_ENCODED_LEN(5, macros::sodium_base64_VARIANT_ORIGINAL_NO_PADDING) == 8);
static_assert(macros::SODIUM_LIBRARY_VERSION_MAJOR == 26);

UTest test_macros{"the libsodium macros", tag{"macros"}, [] {
    expect(eq(std::string_view{macros::crypto_sign_PRIMITIVE}, std::string_view{"ed25519"}));
    expect(eq(std::string_view{macros::crypto_box_PRIMITIVE}, std::string_view{"curve25519xsalsa20poly1305"}));
    expect(&macros::randombytes_salsa20_implementation == &randombytes_internal_implementation);
    expect(macros::crypto_aead_chacha20poly1305_ietf_MESSAGEBYTES_MAX > 0);
}};
