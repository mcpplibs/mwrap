import std;
import mcpplibs.mwrap.sfml;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace sf::Literals;

static_assert(mcpplibs::mwrap::sfml::macros::SFML_VERSION_MAJOR == 3);
static_assert(mcpplibs::mwrap::sfml::macros::SFML_VERSION_MINOR == 0);
static_assert(mcpplibs::mwrap::sfml::macros::SFML_VERSION_PATCH == 2);
static_assert(mcpplibs::mwrap::sfml::macros::SFML_VERSION_IS_RELEASE == true);

UTest sfml_system_math_and_string{"Vector2, Angle, Time, Literals and String", tag{"system"}, [] {
    const sf::Vector2f v{3.0f, 4.0f};
    expect(near(v.length(), 5.0f, 1e-5f));
    const sf::Angle a = 90.0_deg;
    expect(near(a.asRadians(), 3.14159265f / 2.0f, 1e-5f));
    const sf::Time t = sf::milliseconds(250);
    expect(eq(t.asMicroseconds(), std::int64_t{250000}));
    const std::string_view utf8{"hello"};
    const sf::String s = sf::String::fromUtf8(utf8.begin(), utf8.end());
    expect(eq(s.getSize(), std::size_t{5}));
}};

UTest sfml_network_packet{"Packet serialization round trip and IpAddress", tag{"network"}, [] {
    sf::Packet out;
    out << std::int32_t{2026} << std::string{"mwrap"};
    sf::Packet in;
    in.append(out.getData(), out.getDataSize());
    std::int32_t n = 0;
    std::string label;
    expect(static_cast<bool>(in >> n >> label));
    expect(eq(n, std::int32_t{2026}));
    expect(eq(label, std::string{"mwrap"}));
    expect(eq(sf::IpAddress::LocalHost.toString(), std::string{"127.0.0.1"}));
}};

UTest sfml_graphics_image_png_roundtrip{"Image create and PNG save/load round trip via compat.stb", tag{"graphics"}, [] {
    sf::Image img({2u, 2u}, sf::Color::Red);
    img.setPixel({1u, 1u}, sf::Color::Blue);
    const auto png = img.saveToMemory("png");
    expect(png.has_value());
    sf::Image decoded;
    expect(decoded.loadFromMemory(png->data(), png->size()));
    expect(eq(decoded.getSize().x, 2u));
    expect(eq(decoded.getSize().y, 2u));
    expect(decoded.getPixel({0u, 0u}) == sf::Color::Red);
    expect(decoded.getPixel({1u, 1u}) == sf::Color::Blue);
    expect(sf::BlendAlpha.colorSrcFactor == sf::BlendMode::Factor::SrcAlpha);
    sf::Transform tr = sf::Transform::Identity;
    tr.translate({2.0f, 3.0f});
    const sf::Vector2f p = tr.transformPoint({1.0f, 1.0f});
    expect(near(p.x, 3.0f, 1e-5f));
    expect(near(p.y, 4.0f, 1e-5f));
}};

UTest sfml_audio_buffer_and_listener{"SoundBuffer PCM load and Listener volume", tag{"audio"}, [] {
    const std::vector<std::int16_t> samples(100, 0);
    sf::SoundBuffer buf;
    expect(buf.loadFromSamples(samples.data(), samples.size(), 1, 44100, {sf::SoundChannel::Mono}));
    expect(eq(buf.getSampleRate(), 44100u));
    expect(eq(buf.getChannelCount(), 1u));
    expect(eq(buf.getSampleCount(), std::uint64_t{100}));
    expect(sf::Listener::getGlobalVolume() >= 0.0f);
}};

UTest sfml_window_closed{"A default WindowBase has no native window", tag{"window"}, [] {
    sf::WindowBase window;
    expect(!window.isOpen());
    expect(window.getNativeHandle() == sf::WindowHandle{});
    window.close();
    expect(!window.pollEvent().has_value());
}};

UTest sfml_wav_seek{"Read and seek mono PCM in memory", tag{"audio"}, [] {
    // 8 kHz, 16-bit little-endian PCM, two samples (1 and -2).
    constexpr unsigned char wav[] = {
        'R','I','F','F', 40,0,0,0, 'W','A','V','E',
        'f','m','t',' ', 16,0,0,0, 1,0, 1,0, 0x40,0x1f,0,0, 0x80,0x3e,0,0, 2,0, 16,0,
        'd','a','t','a', 4,0,0,0, 1,0, 0xfe,0xff
    };
    sf::InputSoundFile file;
    const bool opened = file.openFromMemory(wav, sizeof(wav));
    expect(opened);
    if (!opened)
        return;
    expect(eq(file.getSampleCount(), std::uint64_t{2}));
    std::int16_t sample{};
    file.seek(std::uint64_t{1});
    expect(eq(file.read(&sample, 1), std::uint64_t{1}));
    expect(eq(sample, std::int16_t{-2}));
    file.seek(std::uint64_t{0});
    expect(eq(file.read(&sample, 1), std::uint64_t{1}));
    expect(eq(sample, std::int16_t{1}));
}};
