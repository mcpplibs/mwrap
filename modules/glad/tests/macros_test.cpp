import std;
import mcpplibs.mwrap.glad;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::glad::macros;

static_assert(GL_FALSE == 0);
static_assert(GL_TRUE == 1);
static_assert(GL_TRIANGLES == 0x0004);
static_assert(GL_COLOR_BUFFER_BIT == 0x00004000);
static_assert(GL_DEPTH_BUFFER_BIT == 0x00000100);

UTest glad_macros_constants{"GL_* constants and gl* alias references match glad_gl*", tag{"macros"}, [] {
    expect(eq(GL_VERSION, 0x1F02));
    expect(eq(GL_RGBA8, 0x8058));
    expect(eq(&glClear, &glad_glClear));
    expect(eq(&glDrawArrays, &glad_glDrawArrays));
}};
