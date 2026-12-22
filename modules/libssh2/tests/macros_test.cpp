import std;
import mcpplibs.mwrap.libssh2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::libssh2::macros;

static_assert(LIBSSH2_VERSION_MAJOR == 1);
static_assert(LIBSSH2_VERSION_MINOR == 11);
static_assert(LIBSSH2_VERSION_PATCH == 1);
static_assert(LIBSSH2_SFTP_S_ISREG(LIBSSH2_SFTP_S_IFREG | 0644));
static_assert(!LIBSSH2_SFTP_S_ISDIR(LIBSSH2_SFTP_S_IFREG | 0644));
static_assert(LIBSSH2_SFTP_S_ISDIR(LIBSSH2_SFTP_S_IFDIR | 0755));
static_assert(LIBSSH2_SFTP_S_ISLNK(LIBSSH2_SFTP_S_IFLNK | 0777));

UTest libssh2_macros{"LIBSSH2_* constants and inline convenience wrappers", tag{"macros"}, [] {
    expect(eq(std::string_view{LIBSSH2_VERSION}, std::string_view{"1.11.1"}));
    expect(eq(LIBSSH2_SFTP_VERSION, 3));
    expect(eq(LIBSSH2_ERROR_NONE, 0));
    expect(eq(LIBSSH2_FX_OK, 0));
    expect(ne(std::string_view{LIBSSH2_STRUCT_STAT_SIZE_FORMAT}.size(), std::size_t{0}));
}};
