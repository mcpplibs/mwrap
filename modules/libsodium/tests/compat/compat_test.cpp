// compat.libsodium through its header: the library is linked, starts and signs.
#include <sodium.h>

#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_compat_linked{"the library is linked", tag{"compat"}, [] {
    expect(sodium_init() >= 0);
    expect(eq(std::string_view{sodium_version_string()}, std::string_view{SODIUM_VERSION_STRING}));
    unsigned char public_key[crypto_sign_PUBLICKEYBYTES];
    unsigned char secret_key[crypto_sign_SECRETKEYBYTES];
    expect(eq(crypto_sign_keypair(public_key, secret_key), 0));
    const unsigned char message[3] = {'a', 'b', 'c'};
    unsigned char signature[crypto_sign_BYTES];
    crypto_sign_detached(signature, nullptr, message, sizeof message, secret_key);
    expect(eq(crypto_sign_verify_detached(signature, message, sizeof message, public_key), 0));
}};
