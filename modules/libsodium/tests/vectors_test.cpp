// libsodium through the module, held to the published test vectors: Ed25519 (RFC 8032 §7.1: tests 1, 2, 3 and
// SHA(abc)), X25519 (RFC 7748 §6.1), ChaCha20-Poly1305 (RFC 8439 §2.8.2), SHA-512 and BLAKE2b of "abc" (FIPS 180-2,
// RFC 7693 Appendix A); a forged signature, a changed ciphertext and a changed tag refused; keys from the CSPRNG.
import std;
import mcpplibs.mwrap.libsodium;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::libsodium::macros;

namespace {

std::vector<unsigned char> bytes(std::string_view hex) {
    std::vector<unsigned char> out;
    for (std::size_t at = 0; at + 1 < hex.size(); at += 2) {
        if (hex[at] == ' ' || hex[at] == ':') {
            --at;
            continue;
        }
        out.push_back(static_cast<unsigned char>(std::stoi(std::string(hex.substr(at, 2)), nullptr, 16)));
    }
    return out;
}

std::string hex_of(std::span<const unsigned char> data) {
    std::string out;
    for (const unsigned char byte : data) out += std::format("{:02x}", byte);
    return out;
}

struct Ed25519Vector {
    std::string_view secret, public_key, message, signature;
};

// RFC 8032 §7.1.
constexpr std::array ed25519_vectors{
    Ed25519Vector{"9d61b19deffd5a60ba844af492ec2cc44449c5697b326919703bac031cae7f60",
                  "d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a", "",
                  "e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b"},
    Ed25519Vector{"4ccd089b28ff96da9db6c346ec114e0f5b8a319f35aba624da8cf6ed4fb8a6fb",
                  "3d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c", "72",
                  "92a009a9f0d4cab8720e820b5f642540a2b27b5416503f8fb3762223ebdb69da085ac1e43e15996e458f3613d0f11d8c387b2eaeb4302aeeb00d291612bb0c00"},
    Ed25519Vector{"c5aa8df43f9f837bedb7442f31dcb7b166d38535076f094b85ce3a2e0b4458f7",
                  "fc51cd8e6218a1a38da47ed00230f0580816ed13ba3303ac5deb911548908025", "af82",
                  "6291d657deec24024827e69c3abe01a30ce548a284743a445e3680d7db5ac3ac18ff9b538d16f290ae67f760984dc6594a7c15e9716ed28dc027beceea1ec40a"},
    Ed25519Vector{"833fe62409237b9d62ec77587520911e9a759cec1d19755b7da901b96dca3d42",
                  "ec172b93ad5e563bf4932c70e1245034c35467ef2efd4d64ebf819683467e2bf",
                  "ddaf35a193617abacc417349ae20413112e6fa4e89a97ea20a9eeee64b55d39a2192992a274fc1a836ba3c23a3feebbd454d4423643ce80e2a9ac94fa54ca49f",
                  "dc2a4459e7369633a52b1bf277839a00201009a3efbf3ecb69bea2186c26b58909351fc9ac90b3ecfdfbc7c66431e0303dca179c138ac17ad9bef1177331a704"},
};

}  // namespace

UTest test_init{"the library starts", tag{"init"}, [] {
    expect(sodium_init() >= 0);
    expect(eq(std::string_view{sodium_version_string()}, std::string_view{"1.0.22"}));
    expect(eq(std::string_view{SODIUM_VERSION_STRING}, std::string_view{"1.0.22"}));
}};

UTest test_ed25519{"Ed25519: RFC 8032's vectors, signed and verified; a forgery refused", tag{"sign"}, [] {
    expect(sodium_init() >= 0);
    for (const auto& vector : ed25519_vectors) {
        const auto seed = bytes(vector.secret);
        std::array<unsigned char, crypto_sign_PUBLICKEYBYTES> public_key{};
        std::array<unsigned char, crypto_sign_SECRETKEYBYTES> secret_key{};
        expect(eq(crypto_sign_seed_keypair(public_key.data(), secret_key.data(), seed.data()), 0));
        expect(eq(hex_of(public_key), std::string(vector.public_key)));
        const auto message = bytes(vector.message);
        std::array<unsigned char, crypto_sign_BYTES> signature{};
        crypto_sign_detached(signature.data(), nullptr, message.data(), message.size(), secret_key.data());
        expect(eq(hex_of(signature), std::string(vector.signature)));
        expect(eq(crypto_sign_verify_detached(signature.data(), message.data(), message.size(), public_key.data()), 0));
        signature[5] ^= 1;
        expect(eq(crypto_sign_verify_detached(signature.data(), message.data(), message.size(), public_key.data()), -1))
            << "a signature changed in one bit";
    }
}};

UTest test_x25519{"X25519: RFC 7748's keys and shared secret", tag{"kx"}, [] {
    const auto alice = bytes("77076d0a7318a57d3c16c17251b26645df4c2f87ebc0992ab177fba51db92c2a");
    const auto bob = bytes("5dab087e624a8a4b79e17f8b83800ee66f3bb1292618b6fd1c2f8b27ff88e0eb");
    std::array<unsigned char, crypto_scalarmult_BYTES> alice_public{}, bob_public{}, shared{}, shared_back{};
    expect(eq(crypto_scalarmult_base(alice_public.data(), alice.data()), 0));
    expect(eq(crypto_scalarmult_base(bob_public.data(), bob.data()), 0));
    expect(eq(hex_of(alice_public), std::string("8520f0098930a754748b7ddcb43ef75a0dbf3a0d26381af4eba4a98eaa9b4e6a")));
    expect(eq(hex_of(bob_public), std::string("de9edb7d7b7dc1b4d35b61c2ece435373f8343c85b78674dadfc7e146f882b4f")));
    expect(eq(crypto_scalarmult(shared.data(), alice.data(), bob_public.data()), 0));
    expect(eq(crypto_scalarmult(shared_back.data(), bob.data(), alice_public.data()), 0));
    expect(eq(hex_of(shared), std::string("4a5d9d5ba4ce2de1728e3bf480350f25e07e21c947d19e3376f09b3c1e161742")));
    expect(shared == shared_back);
}};

UTest test_aead{"ChaCha20-Poly1305: RFC 8439's vector; a changed byte or tag refused", tag{"aead"}, [] {
    const std::string_view text =
        "Ladies and Gentlemen of the class of '99: If I could offer you only one tip for the future, sunscreen would be it.";
    const auto key = bytes("808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9f");
    const auto nonce = bytes("070000004041424344454647");
    const auto aad = bytes("50515253c0c1c2c3c4c5c6c7");
    std::vector<unsigned char> sealed(text.size() + crypto_aead_chacha20poly1305_ietf_ABYTES);
    unsigned long long sealed_size = 0;
    crypto_aead_chacha20poly1305_ietf_encrypt(sealed.data(), &sealed_size, reinterpret_cast<const unsigned char*>(text.data()),
                                              text.size(), aad.data(), aad.size(), nullptr, nonce.data(), key.data());
    expect(eq(sealed_size, static_cast<unsigned long long>(sealed.size())));
    const std::string want =
        "d31a8d34648e60db7b86afbc53ef7ec2a4aded51296e08fea9e2b5a736ee62d63dbea45e8ca9671282fafb69da92728b1a71de0a9e060b2905d6a5"
        "b67ecd3b3692ddbd7f2d778b8c9803aee328091b58fab324e4fad675945585808b4831d7bc3ff4def08e4b7a9de576d26586cec64b6116"
        "1ae10b594f09e26a7e902ecbd0600691";
    expect(eq(hex_of(sealed), want));
    std::vector<unsigned char> opened(text.size());
    unsigned long long opened_size = 0;
    expect(eq(crypto_aead_chacha20poly1305_ietf_decrypt(opened.data(), &opened_size, nullptr, sealed.data(), sealed.size(), aad.data(),
                                                        aad.size(), nonce.data(), key.data()),
              0));
    expect(eq(std::string(opened.begin(), opened.end()), std::string(text)));
    for (const std::size_t at : {std::size_t{0}, sealed.size() - 1}) {
        auto changed = sealed;
        changed[at] ^= 0x80;
        expect(eq(crypto_aead_chacha20poly1305_ietf_decrypt(opened.data(), &opened_size, nullptr, changed.data(), changed.size(),
                                                            aad.data(), aad.size(), nonce.data(), key.data()),
                  -1))
            << "byte " << at << " changed";
    }
}};

UTest test_hashes{"SHA-512 and BLAKE2b of \"abc\"; the CSPRNG; constant-time helpers; base64", tag{"hash"}, [] {
    expect(sodium_init() >= 0);
    const std::string_view abc = "abc";
    std::array<unsigned char, crypto_hash_sha512_BYTES> sha{};
    crypto_hash_sha512(sha.data(), reinterpret_cast<const unsigned char*>(abc.data()), abc.size());
    expect(eq(hex_of(sha), std::string("ddaf35a193617abacc417349ae20413112e6fa4e89a97ea20a9eeee64b55d39a2192992a274fc1a836ba3c23a3feebbd"
                                       "454d4423643ce80e2a9ac94fa54ca49f")));
    std::array<unsigned char, crypto_generichash_BYTES_MAX> blake{};
    crypto_generichash(blake.data(), blake.size(), reinterpret_cast<const unsigned char*>(abc.data()), abc.size(), nullptr, 0);
    expect(eq(hex_of(blake), std::string("ba80a53f981c4d0d6a2797b69f12f6e94c212f14685ac4b74b12bb6fdbffa2d17d87c5392aab792dc252d5de4533cc95"
                                         "18d38aa8dbf1925ab92386edd4009923")));
    std::array<unsigned char, 32> first{}, second{};
    randombytes_buf(first.data(), first.size());
    randombytes_buf(second.data(), second.size());
    expect(first != second && sodium_is_zero(first.data(), first.size()) == 0);
    expect(eq(sodium_memcmp(first.data(), first.data(), first.size()), 0) && sodium_memcmp(first.data(), second.data(), first.size()) != 0);
    const std::array<unsigned char, 5> data{'h', 'e', 'l', 'l', 'o'};
    std::array<char, sodium_base64_ENCODED_LEN(5, sodium_base64_VARIANT_ORIGINAL)> text{};
    sodium_bin2base64(text.data(), text.size(), data.data(), data.size(), sodium_base64_VARIANT_ORIGINAL);
    expect(eq(std::string_view{text.data()}, std::string_view{"aGVsbG8="}));
}};
