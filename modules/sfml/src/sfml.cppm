// mcpplibs.mwrap.sfml — SFML 3.0.2 (System, Window, Network, Graphics, Audio) as a C++23 module.
// Every exported name is the upstream symbol, unchanged; the value macros are in
// mcpplibs.mwrap.sfml.macros, re-exported here.
module;
#ifndef SFML_STATIC
#define SFML_STATIC
#endif
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/GpuPreference.hpp>

export module mcpplibs.mwrap.sfml;

export import mcpplibs.mwrap.sfml.macros;

export namespace sf {
// types
using ::sf::Angle;
using ::sf::AudioResource;
using ::sf::BlendMode;
using ::sf::CircleShape;
using ::sf::Clock;
using ::sf::Color;
using ::sf::Context;
using ::sf::ContextDestroyCallback;
using ::sf::ContextSettings;
using ::sf::ConvexShape;
using ::sf::CoordinateType;
using ::sf::Cursor;
using ::sf::Drawable;
using ::sf::Event;
using ::sf::Exception;
using ::sf::FileInputStream;
using ::sf::FloatRect;
using ::sf::Font;
using ::sf::Ftp;
using ::sf::GlFunctionPointer;
using ::sf::GlResource;
using ::sf::Glyph;
using ::sf::Http;
using ::sf::Image;
using ::sf::InputSoundFile;
using ::sf::InputStream;
using ::sf::IntRect;
using ::sf::IpAddress;
using ::sf::MemoryInputStream;
using ::sf::Music;
using ::sf::OutputSoundFile;
using ::sf::Packet;
using ::sf::PrimitiveType;
using ::sf::Rect;
using ::sf::RectangleShape;
using ::sf::RenderStates;
using ::sf::RenderTarget;
using ::sf::RenderTexture;
using ::sf::RenderWindow;
using ::sf::Shader;
using ::sf::Shape;
using ::sf::Socket;
using ::sf::SocketHandle;
using ::sf::SocketSelector;
using ::sf::Sound;
using ::sf::SoundBuffer;
using ::sf::SoundBufferRecorder;
using ::sf::SoundChannel;
using ::sf::SoundFileFactory;
using ::sf::SoundFileReader;
using ::sf::SoundFileWriter;
using ::sf::SoundRecorder;
using ::sf::SoundSource;
using ::sf::SoundStream;
using ::sf::Sprite;
using ::sf::State;
using ::sf::StencilComparison;
using ::sf::StencilMode;
using ::sf::StencilUpdateOperation;
using ::sf::StencilValue;
using ::sf::String;
using ::sf::TcpListener;
using ::sf::TcpSocket;
using ::sf::Text;
using ::sf::Texture;
using ::sf::Time;
using ::sf::Transform;
using ::sf::Transformable;
using ::sf::U8String;
using ::sf::U8StringCharTraits;
using ::sf::UdpSocket;
using ::sf::Utf;
using ::sf::Utf16;
using ::sf::Utf32;
using ::sf::Utf8;
using ::sf::Vector2;
using ::sf::Vector2f;
using ::sf::Vector2i;
using ::sf::Vector2u;
using ::sf::Vector3;
using ::sf::Vector3f;
using ::sf::Vector3i;
using ::sf::Vertex;
using ::sf::VertexArray;
using ::sf::VertexBuffer;
using ::sf::VideoMode;
using ::sf::View;
using ::sf::VulkanFunctionPointer;
using ::sf::Window;
using ::sf::WindowBase;
using ::sf::WindowHandle;
// functions
using ::sf::degrees;
using ::sf::err;
using ::sf::microseconds;
using ::sf::milliseconds;
using ::sf::operator!=;
using ::sf::operator%;
using ::sf::operator%=;
using ::sf::operator*;
using ::sf::operator*=;
using ::sf::operator+;
using ::sf::operator+=;
using ::sf::operator-;
using ::sf::operator-=;
using ::sf::operator/;
using ::sf::operator/=;
using ::sf::operator<;
using ::sf::operator<<;
using ::sf::operator<=;
using ::sf::operator==;
using ::sf::operator>;
using ::sf::operator>=;
using ::sf::operator>>;
using ::sf::radians;
using ::sf::seconds;
using ::sf::sleep;
using ::sf::swap;
// variables
using ::sf::BlendAdd;
using ::sf::BlendAlpha;
using ::sf::BlendMax;
using ::sf::BlendMin;
using ::sf::BlendMultiply;
using ::sf::BlendNone;
}

export namespace sf::Clipboard {
// functions
using ::sf::Clipboard::getString;
using ::sf::Clipboard::setString;
}

export namespace sf::Glsl {
// types
using ::sf::Glsl::Bvec2;
using ::sf::Glsl::Bvec3;
using ::sf::Glsl::Bvec4;
using ::sf::Glsl::Ivec2;
using ::sf::Glsl::Ivec3;
using ::sf::Glsl::Ivec4;
using ::sf::Glsl::Mat3;
using ::sf::Glsl::Mat4;
using ::sf::Glsl::Vec2;
using ::sf::Glsl::Vec3;
using ::sf::Glsl::Vec4;
}

export namespace sf::Joystick {
// types
using ::sf::Joystick::Axis;
using ::sf::Joystick::Identification;
// functions
using ::sf::Joystick::getAxisPosition;
using ::sf::Joystick::getButtonCount;
using ::sf::Joystick::getIdentification;
using ::sf::Joystick::hasAxis;
using ::sf::Joystick::isButtonPressed;
using ::sf::Joystick::isConnected;
using ::sf::Joystick::update;
}

export namespace sf::Keyboard {
// types
using ::sf::Keyboard::Key;
using ::sf::Keyboard::Scan;
using ::sf::Keyboard::Scancode;
// functions
using ::sf::Keyboard::delocalize;
using ::sf::Keyboard::getDescription;
using ::sf::Keyboard::isKeyPressed;
using ::sf::Keyboard::localize;
using ::sf::Keyboard::setVirtualKeyboardVisible;
}

export namespace sf::Listener {
// types
using ::sf::Listener::Cone;
// functions
using ::sf::Listener::getCone;
using ::sf::Listener::getDirection;
using ::sf::Listener::getGlobalVolume;
using ::sf::Listener::getPosition;
using ::sf::Listener::getUpVector;
using ::sf::Listener::getVelocity;
using ::sf::Listener::setCone;
using ::sf::Listener::setDirection;
using ::sf::Listener::setGlobalVolume;
using ::sf::Listener::setPosition;
using ::sf::Listener::setUpVector;
using ::sf::Listener::setVelocity;
}

export namespace sf::Literals {
// functions
using ::sf::Literals::operator""_deg;
using ::sf::Literals::operator""_rad;
}

export namespace sf::Mouse {
// types
using ::sf::Mouse::Button;
using ::sf::Mouse::Wheel;
// functions
using ::sf::Mouse::getPosition;
using ::sf::Mouse::isButtonPressed;
using ::sf::Mouse::setPosition;
}

export namespace sf::PlaybackDevice {
// functions
using ::sf::PlaybackDevice::getAvailableDevices;
using ::sf::PlaybackDevice::getDefaultDevice;
using ::sf::PlaybackDevice::getDevice;
using ::sf::PlaybackDevice::setDevice;
}

export namespace sf::Sensor {
// types
using ::sf::Sensor::Type;
// functions
using ::sf::Sensor::getValue;
using ::sf::Sensor::isAvailable;
using ::sf::Sensor::setEnabled;
}

export namespace sf::Style {
// enumerators
using ::sf::Style::Close;
using ::sf::Style::Default;
using ::sf::Style::None;
using ::sf::Style::Resize;
using ::sf::Style::Titlebar;
}

export namespace sf::Touch {
// functions
using ::sf::Touch::getPosition;
using ::sf::Touch::isDown;
}

export namespace sf::Vulkan {
// functions
using ::sf::Vulkan::getFunction;
using ::sf::Vulkan::getGraphicsRequiredInstanceExtensions;
using ::sf::Vulkan::isAvailable;
}
