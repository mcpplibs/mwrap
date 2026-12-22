#include <glad/glad.h>

import std;
import mcpplibs.mwrap.glad;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <glad/glad.h> and module name the same entities", tag{"header mix"}, [] {
    expect(eq(GL_TRUE, 1));
    expect(eq(glad_glClear, static_cast<PFNGLCLEARPROC>(nullptr)));
    expect(ne(&gladLoadGLLoader, static_cast<int (*)(GLADloadproc)>(nullptr)));
}};
