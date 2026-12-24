// What a program that depends on compat.sdl3 (here through compat.sdl3-image) gets from the GL headers: on Linux the
// desktop <GL/gl.h> with its fixed-function calls, and everywhere EGL and GLES 2 behind SDL_egl.h and SDL_opengles2.h,
// with no dependency of its own. They come from compat.glx-headers, compat.opengl and compat.khrplatform.
#if defined(__linux__)
#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
static_assert(sizeof(&glBegin) > 0 && sizeof(&glVertex3f) > 0 && sizeof(&glCreateProgram) > 0);
#endif
#include <SDL3/SDL_egl.h>
#include <SDL3/SDL_opengles2.h>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest sdl3_gl_headers{"SDL3's GL headers have what they include", tag{"headers"}, [] {
    expect(eq(EGL_SUCCESS, 0x3000));
    expect(eq(GL_ARRAY_BUFFER, 0x8892));
}};
