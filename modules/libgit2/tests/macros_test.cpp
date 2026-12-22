import std;
import mcpplibs.mwrap.libgit2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::libgit2::macros;

static_assert(LIBGIT2_VERSION_NUMBER == 1'090'700);
static_assert(LIBGIT2_VERSION_CHECK(1, 9, 7) && !LIBGIT2_VERSION_CHECK(1, 10, 0));
static_assert(std::string_view{LIBGIT2_VERSION} == "1.9.7");
static_assert(GIT_OID_SHA1_HEXSIZE == 40 && GIT_OID_MAX_SIZE == 20);
static_assert(std::string_view{GIT_OID_SHA1_HEXZERO}.size() == 40);
static_assert(std::is_same_v<git_otype, git_object_t>);
static_assert(GIT_SUBMODULE_STATUS_IS_UNMODIFIED(GIT_SUBMODULE_STATUS_IN_HEAD | GIT_SUBMODULE_STATUS_IN_WD));
static_assert(GIT_SUBMODULE_STATUS_IS_WD_DIRTY(GIT_SUBMODULE_STATUS_WD_UNTRACKED));

// An initializer is what the library's own function of that name writes.
UTest initializers{"an initializer is the library's own", tag{"macros"}, [] {
    const git_clone_options mine = GIT_CLONE_OPTIONS_INIT;
    git_clone_options theirs{};
    expect(fatal(eq(git_clone_options_init(&theirs, GIT_CLONE_OPTIONS_VERSION), 0)));
    expect(eq(mine.version, theirs.version));
    expect(eq(mine.checkout_opts.checkout_strategy, theirs.checkout_opts.checkout_strategy));
    expect(eq(mine.fetch_opts.version, theirs.fetch_opts.version));
    expect(eq(mine.fetch_opts.update_fetchhead, theirs.fetch_opts.update_fetchhead));
    expect(eq(mine.fetch_opts.callbacks.version, static_cast<unsigned int>(GIT_REMOTE_CALLBACKS_VERSION)));
}};

UTest stages{"the stage of an index entry", tag{"macros"}, [] {
    git_index_entry entry{};
    entry.flags = GIT_INDEX_ENTRY_VALID | 7;
    GIT_INDEX_ENTRY_STAGE_SET(&entry, 2);
    expect(eq(GIT_INDEX_ENTRY_STAGE(&entry), 2));
    expect(eq(static_cast<int>(entry.flags & GIT_INDEX_ENTRY_NAMEMASK), 7));
    expect((entry.flags & GIT_INDEX_ENTRY_VALID) != 0);
}};

UTest attributes{"the state of an attribute", tag{"macros"}, [] {
    expect(GIT_ATTR_IS_UNSPECIFIED(nullptr));
    expect(!GIT_ATTR_IS_TRUE(nullptr));
    expect(GIT_ATTR_HAS_VALUE("text"));
}};
