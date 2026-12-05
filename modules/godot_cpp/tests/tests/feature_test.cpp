// The godot_cpp feature brings mcpplibs.mwrap.godot_cpp, version 10.0.0: godot-cpp's math types,
// which need no running Godot (the variant types that call into the engine are out of scope).
#include <cmath>

import mcpplibs.mwrap.godot_cpp;

static bool close(double a, double b) { return std::fabs(a - b) < 1e-5; }

int main() {
    using namespace godot;
    int failures = 0;
    failures += !close(Vector2(3, 4).length(), 5.0);
    failures += !(Vector3(1, 0, 0).cross(Vector3(0, 1, 0)) == Vector3(0, 0, 1));
    failures += !close(AABB(Vector3(0, 0, 0), Vector3(2, 3, 4)).get_volume(), 24.0);
    failures += Color(1.0f, 0.0f, 0.0f, 1.0f).to_rgba32() != 0xff0000ffu;
    return failures;
}
