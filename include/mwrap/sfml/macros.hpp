// mwrap/sfml/macros.hpp — SFML macros that cannot be expressed as C++ constants or functions.
// Include before `import mcpplibs.mwrap.sfml;` when using SFML_DEFINE_DISCRETE_GPU_PREFERENCE.
#pragma once

#if defined(_WIN32)
#define SFML_DEFINE_DISCRETE_GPU_PREFERENCE                                                  \
    extern "C" __declspec(dllexport) unsigned long NvOptimusEnablement                  = 1; \
    extern "C" __declspec(dllexport) unsigned long AmdPowerXpressRequestHighPerformance = 1;
#else
#define SFML_DEFINE_DISCRETE_GPU_PREFERENCE
#endif
