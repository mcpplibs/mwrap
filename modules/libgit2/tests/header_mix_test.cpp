#include <git2.h>

import std;
import mcpplibs.mwrap.libgit2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw header and module name the same entities", tag{"header mix"}, [] {
    expect(fatal(ge(::git_libgit2_init(), 1)));
    git_oid parsed{};
    expect(fatal(eq(git_oid_fromstr(&parsed, "0123456789012345678901234567890123456789"), 0)));
    char text[GIT_OID_SHA1_HEXSIZE + 1]{};
    ::git_oid_tostr(text, sizeof text, &parsed);
    expect(eq(std::string_view{text}, std::string_view{"0123456789012345678901234567890123456789"}));
    expect(LIBGIT2_VERSION_CHECK(1, 9, 7));
    git_libgit2_shutdown();
}};
