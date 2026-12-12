
import mcpplibs.mwrap.imgui.core;
import mcpplibs.mwrap.imgui.backend;
import mcpplibs.mwrap.imgui.backend.platform.glfw;
import mcpplibs.mwrap.imgui.backend.renderer.opengl3;
import mcpplibs.mwrap.imgui.backend.glfw_opengl3;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace Backend = ImGui::Backend;

// The contract is satisfied at compile time. This also documents that any new
// backend must pass the same assertion.
static_assert(Backend::BackendApi<Backend::GlfwOpenGL3>);

UTest im_gui_backend_contract_test_provides_cross_platform_defaults{"provides cross platform defaults", tag{"im gui backend contract test"}, [] {
    Backend::GlConfig config = Backend::RecommendedGlConfig();
    expect(ge(config.major, 3));
    expect(config.coreProfile);
    expect(ne(config.glsl, nullptr));
#if defined(__APPLE__)
    expect(config.forwardCompat);
    expect(ge(config.minor, 2));
#endif
}};

UTest im_gui_glfw_platform_module_test_exposes_platform_api{"exposes platform api", tag{"im gui glfw platform module test"}, [] {
    Backend::GlfwPlatform::Window* window = nullptr;
    Backend::GlfwPlatform::Monitor* monitor = nullptr;

    auto initForOpenGL = &Backend::GlfwPlatform::InitForOpenGL;
    auto shutdown = &Backend::GlfwPlatform::Shutdown;
    auto newFrame = &Backend::GlfwPlatform::NewFrame;
    auto framebufferSize = &Backend::GlfwPlatform::FramebufferSize;
    auto applyGlConfig = &Backend::GlfwPlatform::ApplyGlConfig;
    auto lastError = &Backend::GlfwPlatform::LastError;

    expect(eq(window, nullptr));
    expect(eq(monitor, nullptr));
    expect(ne(initForOpenGL, nullptr));
    expect(ne(shutdown, nullptr));
    expect(ne(newFrame, nullptr));
    expect(ne(framebufferSize, nullptr));
    expect(ne(applyGlConfig, nullptr));
    expect(ne(lastError, nullptr));
}};

UTest im_gui_open_gl3_renderer_module_test_exposes_renderer_api{"exposes renderer api", tag{"im gui open gl3 renderer module test"}, [] {
    auto init = &Backend::OpenGL3Renderer::Init;
    auto shutdown = &Backend::OpenGL3Renderer::Shutdown;
    auto newFrame = &Backend::OpenGL3Renderer::NewFrame;
    auto viewport = &Backend::OpenGL3Renderer::Viewport;
    auto clearColor = &Backend::OpenGL3Renderer::ClearColor;
    auto clearColorBuffer = &Backend::OpenGL3Renderer::ClearColorBuffer;
    auto renderDrawData = &Backend::OpenGL3Renderer::RenderDrawData;

    expect(ne(init, nullptr));
    expect(ne(shutdown, nullptr));
    expect(ne(newFrame, nullptr));
    expect(ne(viewport, nullptr));
    expect(ne(clearColor, nullptr));
    expect(ne(clearColorBuffer, nullptr));
    expect(ne(renderDrawData, nullptr));
}};

UTest im_gui_glfw_open_gl3_backend_module_test_exposes_unified_api{"exposes unified api", tag{"im gui glfw open gl3 backend module test"}, [] {
    auto initGlfw = &Backend::GlfwOpenGL3::InitGlfw;
    auto terminateGlfw = &Backend::GlfwOpenGL3::TerminateGlfw;
    auto createWindow = &Backend::GlfwOpenGL3::CreateWindow;
    auto destroyWindow = &Backend::GlfwOpenGL3::DestroyWindow;
    auto makeContextCurrent = &Backend::GlfwOpenGL3::MakeContextCurrent;
    auto framebufferSize = &Backend::GlfwOpenGL3::FramebufferSize;
    auto init = &Backend::GlfwOpenGL3::Init;
    auto shutdown = &Backend::GlfwOpenGL3::Shutdown;
    auto newFrame = &Backend::GlfwOpenGL3::NewFrame;
    auto viewport = &Backend::GlfwOpenGL3::Viewport;
    auto clearColor = &Backend::GlfwOpenGL3::ClearColor;
    auto clearColorBuffer = &Backend::GlfwOpenGL3::ClearColorBuffer;
    auto renderDrawData = &Backend::GlfwOpenGL3::RenderDrawData;
    auto swapBuffers = &Backend::GlfwOpenGL3::SwapBuffers;
    auto lastError = &Backend::GlfwOpenGL3::LastError;

    expect(ne(initGlfw, nullptr));
    expect(ne(terminateGlfw, nullptr));
    expect(ne(createWindow, nullptr));
    expect(ne(destroyWindow, nullptr));
    expect(ne(makeContextCurrent, nullptr));
    expect(ne(framebufferSize, nullptr));
    expect(ne(init, nullptr));
    expect(ne(shutdown, nullptr));
    expect(ne(newFrame, nullptr));
    expect(ne(viewport, nullptr));
    expect(ne(clearColor, nullptr));
    expect(ne(clearColorBuffer, nullptr));
    expect(ne(renderDrawData, nullptr));
    expect(ne(swapBuffers, nullptr));
    expect(ne(lastError, nullptr));
}};
