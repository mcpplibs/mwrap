import std;
import mcpplibs.mwrap.glad;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::glad::macros;

namespace {
int g_clear_mask = 0;
int g_vp_w = 0;
int g_vp_h = 0;

const GLubyte* mock_glGetString(GLenum name) {
    if (name == GL_VERSION) {
        return reinterpret_cast<const GLubyte*>("4.1.0 Mock");
    }
    return reinterpret_cast<const GLubyte*>("");
}

void mock_glGetIntegerv(GLenum pname, GLint* data) {
    if (pname == GL_MAJOR_VERSION) *data = 4;
    else if (pname == GL_MINOR_VERSION) *data = 1;
    else if (pname == GL_NUM_EXTENSIONS) *data = 1;
}

const GLubyte* mock_glGetStringi(GLenum, GLuint) {
    return reinterpret_cast<const GLubyte*>("GL_EXT_mock");
}

void mock_glClear(GLbitfield mask) {
    g_clear_mask = static_cast<int>(mask);
}

void mock_glViewport(GLint, GLint, GLsizei w, GLsizei h) {
    g_vp_w = w;
    g_vp_h = h;
}

void* mock_loader(const char* name) {
    const std::string_view sv{name};
    if (sv == "glGetString") return reinterpret_cast<void*>(&mock_glGetString);
    if (sv == "glGetIntegerv") return reinterpret_cast<void*>(&mock_glGetIntegerv);
    if (sv == "glGetStringi") return reinterpret_cast<void*>(&mock_glGetStringi);
    if (sv == "glClear") return reinterpret_cast<void*>(&mock_glClear);
    if (sv == "glViewport") return reinterpret_cast<void*>(&mock_glViewport);
    return nullptr;
}
}  // namespace

UTest load_and_call_mock_gl{"gladLoadGLLoader populates GLVersion, glad_gl* and live macros::gl* references", tag{"api"}, [] {
    expect(fatal(ne(gladLoadGLLoader(&mock_loader), 0)));
    expect(eq(GLVersion.major, 4));
    expect(eq(GLVersion.minor, 1));
    expect(ne(GLAD_GL_VERSION_1_0, 0));
    expect(ne(GLAD_GL_VERSION_4_1, 0));

    expect(fatal(ne(glad_glGetString, static_cast<PFNGLGETSTRINGPROC>(nullptr))));
    expect(eq(glGetString, glad_glGetString));
    const char* ver = reinterpret_cast<const char*>(glGetString(GL_VERSION));
    expect(eq(std::string_view{ver}, std::string_view{"4.1.0 Mock"}));

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    expect(eq(g_clear_mask, static_cast<int>(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT)));

    glViewport(0, 0, 1280, 720);
    expect(eq(g_vp_w, 1280));
    expect(eq(g_vp_h, 720));
}};
