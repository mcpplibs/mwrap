// A unit that includes <sodium.h> and imports the module: every #include before the first import. The header's
// macros are active here.
#include <sodium.h>
import mcpplibs.mwrap.libsodium;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_header_mix{"the header and the module name the same entities", tag{"header-mix"}, [] {
    expect(sodium_init() >= 0);
    unsigned char public_key[crypto_box_PUBLICKEYBYTES];
    unsigned char secret_key[crypto_box_SECRETKEYBYTES];
    expect(eq(crypto_box_keypair(public_key, secret_key), 0));
    expect(eq(crypto_box_publickeybytes(), static_cast<size_t>(crypto_box_PUBLICKEYBYTES)));
}};
