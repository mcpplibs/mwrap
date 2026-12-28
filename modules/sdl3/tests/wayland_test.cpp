#include <SDL3/SDL.h>

#include <cstdlib>
#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

int place_of(std::string_view driver) {
    for (int i = 0; i < SDL_GetNumVideoDrivers(); ++i)
        if (driver == SDL_GetVideoDriver(i)) return i;
    return -1;
}

}  // namespace

UTest drivers{"the Wayland driver is there on Linux, before X11's, which stays", tag{"compat"}, [] {
#ifdef __linux__
    expect(ge(place_of("wayland"), 0));
    expect(gt(place_of("x11"), place_of("wayland")));
#else
    expect(eq(place_of("wayland"), -1));
#endif
}};

UTest nobody{"where no compositor answers, the driver says so and the program goes on", tag{"compat"}, [] {
#ifdef __linux__
    SDL_setenv_unsafe("WAYLAND_DISPLAY", "no-such-compositor", 1);
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "wayland");
    expect(!SDL_Init(SDL_INIT_VIDEO));
    expect(!std::string_view{SDL_GetError()}.empty());
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    expect(fatal(SDL_Init(SDL_INIT_VIDEO))) << SDL_GetError();
    expect(eq(std::string_view{SDL_GetCurrentVideoDriver()}, "dummy"));
    SDL_Quit();
#else
    skip("Wayland is Linux's");
#endif
}};

UTest window{"a window on the compositor that is there", tag{"compat"}, [] {
#ifdef __linux__
    // A machine of CI has none; `mutter --headless --wayland --no-x11 --virtual-monitor 1280x720 --wayland-display <name>` is one.
    const char* compositor = std::getenv("SDL3_TEST_WAYLAND");
    if (!compositor || !*compositor) skip("SDL3_TEST_WAYLAND does not name a compositor");
    SDL_setenv_unsafe("WAYLAND_DISPLAY", compositor, 1);
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "wayland");
    expect(fatal(SDL_Init(SDL_INIT_VIDEO))) << SDL_GetError();
    SDL_Window* window = SDL_CreateWindow("a window", 320, 200, 0);
    expect(fatal(window != nullptr)) << SDL_GetError();
    SDL_Surface* picture = SDL_GetWindowSurface(window);
    expect(fatal(picture != nullptr)) << SDL_GetError();
    expect(SDL_FillSurfaceRect(picture, nullptr, 0xff3366cc));
    expect(SDL_UpdateWindowSurface(window)) << SDL_GetError();
    expect(SDL_SyncWindow(window)) << SDL_GetError();
    expect((SDL_GetWindowFlags(window) & SDL_WINDOW_HIDDEN) == 0);
    SDL_DestroyWindow(window);
    SDL_Quit();
#else
    skip("Wayland is Linux's");
#endif
}};
