#ifndef SFML_STATIC
#define SFML_STATIC
#endif
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

import std;
import mcpplibs.mwrap.sfml;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw SFML headers and module name the same entities", tag{"mix"}, [] {
    expect(eq(SFML_VERSION_MAJOR, 3));
    expect(eq(SFML_VERSION_MINOR, 0));
    expect(eq(SFML_VERSION_PATCH, 2));
    sf::Image img({1u, 1u}, sf::Color::Green);
    expect(img.getPixel({0u, 0u}) == sf::Color::Green);
}};
