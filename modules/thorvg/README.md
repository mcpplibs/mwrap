# thorvg

[ThorVG](https://github.com/thorvg/thorvg) 1.1.3, built in: vector graphics and Lottie animations.
The CPU renderer is always available. Desktop OpenGL is optional. MIT.
`compat.thorvg` builds the library and these units make it a module. Upstream record: [upstreams/thorvg](../../upstreams/thorvg/upstream.toml).

| Feature | Modules |
|---|---|
| `thorvg` | `import mcpplibs.mwrap.thorvg;`: namespace `tvg` (with `tvg::LottieAnimation`), re-exporting `mcpplibs.mwrap.thorvg.macros` |
| `thorvg-opengl` | Implies `thorvg` and enables `tvg::GlCanvas` in the same module. |

```cpp
import std;
import mcpplibs.mwrap.thorvg;

tvg::Initializer::init(2);
std::vector<std::uint32_t> pixels(64 * 64);
auto* canvas = tvg::SwCanvas::gen();
canvas->target(pixels.data(), 64, 64, 64, tvg::ColorSpace::ARGB8888);
auto* shape = tvg::Shape::gen();
shape->appendCircle(32, 32, 24, 24);
shape->fill(255, 128, 0);
canvas->add(shape);
canvas->update();
canvas->draw(true);
canvas->sync();
delete canvas;
tvg::Initializer::term();
```

## Desktop OpenGL

Request `features = ["thorvg-opengl"]` on `mcpplibs.mwrap`, or `features = ["opengl"]` on
`compat.thorvg` when using the headers directly. The default build returns null from `tvg::GlCanvas::gen()`.

Make a desktop OpenGL 3.3 or newer context current before calling `tvg::GlCanvas::gen()`.
ThorVG loads the GL entry points at run time. The application owns the context and framebuffer
and must keep them alive until the canvas is destroyed. Pass `tvg::ColorSpace::ABGR8888S` to
`target()`. See the [framebuffer test](tests/opengl/opengl_test.cpp) for an example with SDL3.
SDL3 is only a test dependency.

## What to know

- **Default build** (`compat.thorvg`) includes the CPU engine, raw pixel images and the Lottie loader. There is no file
  loading (`Picture::load(filename)` fails: pass the bytes and `"lot"`), no SVG, PNG, JPEG or WebP loader, no font
  loader (so `tvg::Text` draws nothing), no saver, no WebGPU canvas, no Lottie
  expressions and no SIMD paths. The declarations are all there; these calls report it at run time.
- **Lottie** provides `tvg::LottieAnimation` in the module and in `<thorvg_lottie.h>`. The loader parses JSON
  with the copy of RapidJSON that upstream bundles.
- The C interface (`thorvg_capi.h`) is not built.

Tests: [tests/](tests) (`python3 tools/test_module.py thorvg`): pixel values of shapes, paths, transforms,
gradients, clipping, masks, blending and a blur, a raw picture, a Lottie animation's frames and markers, what is
not built, and a header mix. The OpenGL project tests the software canvas too. Its pixel check
skips when no display or suitable context is available. Export audit is in [surface.toml](surface.toml).
Template: [templates/thorvg](../../templates/thorvg).
