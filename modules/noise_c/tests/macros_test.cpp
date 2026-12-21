// The mapped macros under mcpplibs::mwrap::noise_c::macros: identifiers as values, NOISE_ID and the buffer setters as
// functions.
#include <cstddef>
#include <cstdint>
import mcpplibs.mwrap.noise_c;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::noise_c::macros;

static_assert(macros::NOISE_CIPHER_CHACHAPOLY == macros::NOISE_ID('C', 1));
static_assert(macros::NOISE_DH_CURVE25519 == macros::NOISE_ID('D', 1));
static_assert(macros::NOISE_ERROR_NONE == 0);

UTest test_macros{"the Noise-C macros", tag{"macros"}, [] {
    std::uint8_t storage[8]{};
    NoiseBuffer buffer{};
    macros::noise_buffer_set_inout(buffer, storage, 3, sizeof storage);
    expect(buffer.data == storage && eq(buffer.size, std::size_t{3}) && eq(buffer.max_size, sizeof storage));
    macros::noise_buffer_set_output(buffer, storage, 5);
    expect(eq(buffer.size, std::size_t{0}) && eq(buffer.max_size, std::size_t{5}));
    macros::noise_buffer_init(buffer);
    expect(buffer.data == nullptr);
    auto* object = macros::noise_new<NoiseBuffer>();
    // noise_new_object writes the object's size into its first bytes (its objects begin with a size field), zero after.
    expect(object != nullptr && eq(object->size, std::size_t{0}) && eq(object->max_size, std::size_t{0}));
    noise_free(object, sizeof(NoiseBuffer));
}};
