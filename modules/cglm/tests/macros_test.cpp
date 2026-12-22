import std;
import mcpplibs.mwrap.cglm;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::cglm::macros;

static_assert(CGLM_VERSION_MAJOR == 0);
static_assert(CGLM_VERSION_MINOR == 9);
static_assert(CGLM_VERSION_PATCH == 7);

UTest cglm_macros{"GLM_* constants and alias functions are exported by mcpplibs.mwrap.cglm.macros", tag{"macros"}, [] {
    expect(near(GLM_PI, 3.14159265358979323846, 1e-12));
    expect(eq(GLM_SHUFFLE4(3, 2, 1, 0), ((3 << 6) | (2 << 4) | (1 << 2) | 0)));
    expect(eq(CGLM_CLIP_CONTROL_RH_NO, CGLM_CLIP_CONTROL_RH_BIT | CGLM_CLIP_CONTROL_NO_BIT));
    vec3 a = {1.0f, -2.0f, 3.0f};
    vec3 b{};
    glmc_vec3_inv_to(a, b);
    expect(near(b[0], -1.0f, 1e-5f));
    expect(near(b[1], 2.0f, 1e-5f));
}};
