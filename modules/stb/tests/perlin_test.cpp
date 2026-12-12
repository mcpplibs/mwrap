// stb_perlin through the module.
import std;
import mcpplibs.mwrap.stb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest lattice_points_are_zero{"the noise is zero on the integer lattice and bounded between", tag{"perlin"}, [] {
    expect(near(stb_perlin_noise3(1, 2, 3), 0.0f, 1e-6f));
    expect(near(stb_perlin_noise3(-4, 0, 9), 0.0f, 1e-6f));
    float low = 1, high = -1;
    for (int i = 0; i < 40; ++i)
        for (int j = 0; j < 40; ++j) {
            const float v = stb_perlin_noise3(i * 0.173f, j * 0.231f, 0.37f);
            low = std::min(low, v);
            high = std::max(high, v);
        }
    expect(ge(low, -1.0f));
    expect(le(high, 1.0f));
    expect(lt(low, -0.2f));  // and it does vary
    expect(gt(high, 0.2f));
}};

UTest deterministic_and_seeded{"a point has one value, and a seed changes the field", tag{"perlin"}, [] {
    expect(eq(stb_perlin_noise3(0.3f, 0.4f, 0.5f), stb_perlin_noise3(0.3f, 0.4f, 0.5f)));
    expect(near(stb_perlin_noise3_seed(0.3f, 0.4f, 0.5f, 0, 0, 0, 0), stb_perlin_noise3(0.3f, 0.4f, 0.5f), 1e-6f));
    expect(gt(std::abs(stb_perlin_noise3_seed(0.3f, 0.4f, 0.5f, 0, 0, 0, 1) - stb_perlin_noise3_seed(0.3f, 0.4f, 0.5f, 0, 0, 0, 2)), 0.1f));
}};

UTest wraps{"a wrapped field repeats with its period", tag{"perlin"}, [] {
    for (const float x : {0.3f, 1.7f, 2.9f})
        expect(near(stb_perlin_noise3(x, 0.4f, 0.5f, 4, 4, 4), stb_perlin_noise3(x + 4, 0.4f, 0.5f, 4, 4, 4), 1e-5f));
}};

UTest octaves{"fractal, ridge and turbulence noise are finite and differ from the plain noise", tag{"perlin"}, [] {
    const float plain = stb_perlin_noise3(0.31f, 0.47f, 0.59f);
    const float fbm = stb_perlin_fbm_noise3(0.31f, 0.47f, 0.59f, 2.0f, 0.5f, 6);
    const float ridge = stb_perlin_ridge_noise3(0.31f, 0.47f, 0.59f, 2.0f, 0.5f, 1.0f, 6);
    const float turbulence = stb_perlin_turbulence_noise3(0.31f, 0.47f, 0.59f, 2.0f, 0.5f, 6);
    for (const float v : {fbm, ridge, turbulence}) {
        expect(std::isfinite(v));
        expect(ne(v, plain));
    }
    expect(ge(turbulence, 0.0f));  // a sum of absolute values
}};
