// SDL owns the context. ThorVG loads its own GL entry points and draws into the window's back buffer.
#include <GL/glcorearb.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>

import std;
import mcpplibs.mwrap.thorvg;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {
struct Engine {
    Engine() { expect(fatal(tvg::Initializer::init(0) == tvg::Result::Success)); }
    ~Engine() { tvg::Initializer::term(); }
};

struct Video {
    ~Video() { SDL_Quit(); }
};
}  // namespace

UTest cpu{"the OpenGL build keeps the software renderer", tag{"thorvg"}, [] {
    Engine engine;
    const std::unique_ptr<tvg::SwCanvas> canvas{tvg::SwCanvas::gen()};
    expect(canvas != nullptr);
}};

UTest opengl{"a red rectangle reaches the OpenGL framebuffer", tag{"thorvg"}, [] {
    if (!SDL_Init(SDL_INIT_VIDEO)) skip("SDL could not open a display");
    Video video;
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window{
        SDL_CreateWindow("ThorVG", 64, 64, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN), SDL_DestroyWindow};
    if (!window) skip("no OpenGL window");
    std::unique_ptr<std::remove_pointer_t<SDL_GLContext>, decltype(&SDL_GL_DestroyContext)> context{
        SDL_GL_CreateContext(window.get()), SDL_GL_DestroyContext};
    if (!context) skip("no desktop OpenGL 3.3 context");
    // A context is not yet a 3.3 context: without WGL_ARB_create_context, SDL on Windows returns a 1.1 one.
    const auto text = reinterpret_cast<PFNGLGETSTRINGPROC>(SDL_GL_GetProcAddress("glGetString"));
    const auto integer = reinterpret_cast<PFNGLGETINTEGERVPROC>(SDL_GL_GetProcAddress("glGetIntegerv"));
    expect(fatal(text != nullptr && integer != nullptr));
    std::println("OpenGL {}", reinterpret_cast<const char*>(text(GL_VERSION)));
    int major = 0, minor = 0;  // before 3.0 these two names are invalid and leave 0
    integer(GL_MAJOR_VERSION, &major);
    integer(GL_MINOR_VERSION, &minor);
    if (major < 3 || (major == 3 && minor < 3)) skip("no desktop OpenGL 3.3 context");
    int width = 0, height = 0;
    expect(fatal(SDL_GetWindowSizeInPixels(window.get(), &width, &height)));
    const auto read = reinterpret_cast<PFNGLREADPIXELSPROC>(SDL_GL_GetProcAddress("glReadPixels"));
    expect(fatal(read != nullptr));

    Engine engine;
    const std::unique_ptr<tvg::GlCanvas> canvas{tvg::GlCanvas::gen()};
    expect(fatal(canvas != nullptr));
    expect(fatal(canvas->target(nullptr, nullptr, context.get(), 0, width, height,
                                tvg::ColorSpace::ABGR8888S) == tvg::Result::Success));
    auto* rectangle = tvg::Shape::gen();
    rectangle->appendRect(width * 0.25f, height * 0.25f, width * 0.5f, height * 0.5f);
    rectangle->fill(255, 0, 0);
    expect(canvas->add(rectangle) == tvg::Result::Success);
    expect(canvas->update() == tvg::Result::Success);
    expect(canvas->draw(true) == tvg::Result::Success);
    expect(canvas->sync() == tvg::Result::Success);

    std::array<unsigned char, 4> pixel{};
    read(width / 2, height / 2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel.data());
    expect(pixel[0] == 255 && pixel[1] == 0 && pixel[2] == 0);
    read(1, 1, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel.data());
    expect(pixel[0] == 0 && pixel[1] == 0 && pixel[2] == 0);
}};
