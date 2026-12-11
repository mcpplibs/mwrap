# imgui

[Dear ImGui](https://github.com/ocornut/imgui) 1.92.8, built in: immediate-mode GUI.
The implementation is `compat.imgui@1.92.8-docking`; these units make it modules, the upstream names unchanged.
Upstream record: [upstreams/imgui](../../upstreams/imgui/upstream.toml).

| Feature | What it adds |
|---|---|
| `imgui` | the modules below |
| `imgui-app` | `modules/imgui/src/app.cppm` |
| `imgui-docking` | `MCPP_FEATURE_IMGUI_DOCKING` in the units |
| `imgui-viewports` | `MCPP_FEATURE_IMGUI_VIEWPORTS` in the units |
| `imgui-docking-full` | `MCPP_FEATURE_IMGUI_DOCKING_FULL` in the units, with `imgui-docking`, with `imgui-viewports` |

Modules:

- [`import mcpplibs.mwrap.imgui;`](src/imgui.cppm)
- [`import mcpplibs.mwrap.imgui.app;`](src/app.cppm)
- [`import mcpplibs.mwrap.imgui.backend;`](src/backends/backend.cppm)
- [`import mcpplibs.mwrap.imgui.backend.glfw_opengl3;`](src/backends/glfw_opengl3.cppm)
- [`import mcpplibs.mwrap.imgui.backend.headless;`](src/backends/headless.cppm)
- [`import mcpplibs.mwrap.imgui.backend.platform.glfw;`](src/backends/platform_glfw.cppm)
- [`import mcpplibs.mwrap.imgui.backend.renderer.opengl3;`](src/backends/renderer_opengl3.cppm)
- [`import mcpplibs.mwrap.imgui.core;`](src/core.cppm)
- [`import mcpplibs.mwrap.imgui.macros;`](src/macros.cppm)

Templates: [`imgui`](../../templates/imgui), [`imgui-docking`](../../templates/imgui-docking), [`imgui-window`](../../templates/imgui-window) (`mcpp new app --template mcpplibs.mwrap@<version>:imgui`).

Tests: [tests/](tests) (`python3 tools/test_module.py imgui`).

Migrated from [mcpplibs/imgui-m](https://github.com/mcpplibs/imgui-m) at `mwrap-1.92.8.1`, unchanged in module names and API. That repository and its published package stay as they are; this directory is where the wrapper is maintained now.
The export audit of `tools/surface.py` is still to be written for it (`surface.toml`); the repository's own audit covered the surface it was released with.
