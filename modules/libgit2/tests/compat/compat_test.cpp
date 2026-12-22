// compat.libgit2 through its header: the library is linked and called.
#include <git2.h>

#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest libgit2_compat_linked{"the library is linked and has HTTPS", tag{"compat"}, [] {
    expect(fatal(ge(git_libgit2_init(), 1)));
    int major = 0, minor = 0, revision = 0;
    git_libgit2_version(&major, &minor, &revision);
    expect(eq(major, LIBGIT2_VERSION_MAJOR));
    expect(eq(minor, LIBGIT2_VERSION_MINOR));
    expect(eq(revision, LIBGIT2_VERSION_REVISION));
    expect((git_libgit2_features() & GIT_FEATURE_HTTPS) != 0);
    // The object name git itself gives this content.
    git_oid id{};
    expect(fatal(eq(git_odb_hash(&id, "hello\n", 6, GIT_OBJECT_BLOB), 0)));
    char text[GIT_OID_SHA1_HEXSIZE + 1]{};
    git_oid_tostr(text, sizeof text, &id);
    expect(eq(std::string_view{text}, std::string_view{"ce013625030ba8dba906f756967f9e9ca394464a"}));
    git_libgit2_shutdown();
}};
