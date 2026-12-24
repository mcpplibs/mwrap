#ifndef SFML_STATIC
#define SFML_STATIC
#endif
#include <SFML/System.hpp>
#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest compat_sfml_smoke{"compat.sfml links System, Network, Graphics and Audio", tag{"compat"}, [] {
    expect(eq(SFML_VERSION_MAJOR, 3));
    expect(eq(SFML_VERSION_MINOR, 0));
    expect(eq(SFML_VERSION_PATCH, 2));
    sf::Packet p;
    p << 7;
    int v = 0;
    expect(static_cast<bool>(p >> v));
    expect(eq(v, 7));
    sf::Image img({2u, 2u}, sf::Color::White);
    expect(eq(img.getSize().x, 2u));
}};
