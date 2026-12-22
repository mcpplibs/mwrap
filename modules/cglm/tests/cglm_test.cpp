import std;
import mcpplibs.mwrap.cglm;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::cglm;
using namespace mcpplibs::mwrap::cglm::macros;

UTest vec_api{"vec3/vec4 dot, cross, normalize, lerp and mix helpers", tag{"vec"}, [] {
    vec3 a = {1.0f, 0.0f, 0.0f};
    vec3 b = {0.0f, 1.0f, 0.0f};
    vec3 c{};
    expect(near(glmc_vec3_dot(a, b), 0.0f, 1e-5f));
    glmc_vec3_cross(a, b, c);
    expect(near(c[0], 0.0f, 1e-5f));
    expect(near(c[1], 0.0f, 1e-5f));
    expect(near(c[2], 1.0f, 1e-5f));

    vec3 d{};
    glmc_vec3_mix(a, b, 0.5f, d);
    expect(near(d[0], 0.5f, 1e-5f));
    expect(near(d[1], 0.5f, 1e-5f));
    glmc_vec_dup(d, c);
    expect(near(c[0], 0.5f, 1e-5f));

    vec4 v4a = {1.0f, 2.0f, 3.0f, 4.0f};
    vec4 v4b = {5.0f, 6.0f, 7.0f, 8.0f};
    vec4 v4o{};
    glmc_vec4_mix(v4a, v4b, 0.25f, v4o);
    expect(near(v4o[0], 2.0f, 1e-5f));
    expect(near(v4o[3], 5.0f, 1e-5f));
}};

UTest mat_quat_cam_api{"mat4 transform, quaternion rotation and perspective projection", tag{"mat"}, [] {
    mat4 m{};
    glmc_mat4_identity(m);
    vec3 t = {2.0f, 3.0f, 4.0f};
    glmc_translate(m, t);

    vec4 p = {1.0f, 1.0f, 1.0f, 1.0f};
    vec4 out{};
    glmc_mat4_mulv(m, p, out);
    expect(near(out[0], 3.0f, 1e-5f));
    expect(near(out[1], 4.0f, 1e-5f));
    expect(near(out[2], 5.0f, 1e-5f));
    expect(near(out[3], 1.0f, 1e-5f));

    mat4 inv{};
    glmc_mat4_inv(m, inv);
    mat4 prod{};
    glmc_mat4_mul(m, inv, prod);
    expect(near(prod[0][0], 1.0f, 1e-5f));
    expect(near(prod[3][0], 0.0f, 1e-5f));

    versor q{};
    vec3 axis = {0.0f, 0.0f, 1.0f};
    glmc_quatv(q, static_cast<float>(GLM_PI_2), axis);
    vec3 rv{};
    vec3 x = {1.0f, 0.0f, 0.0f};
    glmc_quat_rotatev(q, x, rv);
    expect(near(rv[0], 0.0f, 1e-4f));
    expect(near(rv[1], 1.0f, 1e-4f));

    mat4 proj{};
    glmc_perspective(static_cast<float>(GLM_PI_4), 16.0f / 9.0f, 0.1f, 100.0f, proj);
    expect(proj[0][0] > 0.0f);
    expect(near(proj[2][3], -1.0f, 1e-5f));
}};

// A vec4 one float past a 16-byte boundary, which is where an importer may put one: GCC 16's modules drop the alignment
// attribute of the typedef, so the library is built to take any alignment (CGLM_ALL_UNALIGNED).
UTest unaligned_vectors{"the compiled functions take vectors at any float boundary", tag{"vec"}, [] {
    struct alignas(16) Block {
        float pad;
        vec4 a, b, out;
    } block{0.0f, {1.0f, 2.0f, 3.0f, 4.0f}, {5.0f, 6.0f, 7.0f, 8.0f}, {}};
    glmc_vec4_add(block.a, block.b, block.out);
    expect(eq(block.out[0], 6.0f));
    expect(eq(block.out[3], 12.0f));
}};
