// mcpplibs.mwrap.libuv.macros — the portable value macros of <uv.h> and <uv/version.h>, under
// their original names in mcpplibs::mwrap::libuv::macros (a named module cannot export a macro).
module;
#include <uv.h>

namespace mwrap_libuv_capture {
inline constexpr auto value_UV_FS_COPYFILE_EXCL = (UV_FS_COPYFILE_EXCL);
inline constexpr auto value_UV_FS_COPYFILE_FICLONE = (UV_FS_COPYFILE_FICLONE);
inline constexpr auto value_UV_FS_COPYFILE_FICLONE_FORCE = (UV_FS_COPYFILE_FICLONE_FORCE);
inline constexpr auto value_UV_FS_O_APPEND = (UV_FS_O_APPEND);
inline constexpr auto value_UV_FS_O_CREAT = (UV_FS_O_CREAT);
inline constexpr auto value_UV_FS_O_DIRECT = (UV_FS_O_DIRECT);
inline constexpr auto value_UV_FS_O_DIRECTORY = (UV_FS_O_DIRECTORY);
inline constexpr auto value_UV_FS_O_DSYNC = (UV_FS_O_DSYNC);
inline constexpr auto value_UV_FS_O_EXCL = (UV_FS_O_EXCL);
inline constexpr auto value_UV_FS_O_EXLOCK = (UV_FS_O_EXLOCK);
inline constexpr auto value_UV_FS_O_FILEMAP = (UV_FS_O_FILEMAP);
inline constexpr auto value_UV_FS_O_NOATIME = (UV_FS_O_NOATIME);
inline constexpr auto value_UV_FS_O_NOCTTY = (UV_FS_O_NOCTTY);
inline constexpr auto value_UV_FS_O_NOFOLLOW = (UV_FS_O_NOFOLLOW);
inline constexpr auto value_UV_FS_O_NONBLOCK = (UV_FS_O_NONBLOCK);
inline constexpr auto value_UV_FS_O_RANDOM = (UV_FS_O_RANDOM);
inline constexpr auto value_UV_FS_O_RDONLY = (UV_FS_O_RDONLY);
inline constexpr auto value_UV_FS_O_RDWR = (UV_FS_O_RDWR);
inline constexpr auto value_UV_FS_O_SEQUENTIAL = (UV_FS_O_SEQUENTIAL);
inline constexpr auto value_UV_FS_O_SHORT_LIVED = (UV_FS_O_SHORT_LIVED);
inline constexpr auto value_UV_FS_O_SYMLINK = (UV_FS_O_SYMLINK);
inline constexpr auto value_UV_FS_O_SYNC = (UV_FS_O_SYNC);
inline constexpr auto value_UV_FS_O_TEMPORARY = (UV_FS_O_TEMPORARY);
inline constexpr auto value_UV_FS_O_TRUNC = (UV_FS_O_TRUNC);
inline constexpr auto value_UV_FS_O_WRONLY = (UV_FS_O_WRONLY);
inline constexpr auto value_UV_FS_SYMLINK_DIR = (UV_FS_SYMLINK_DIR);
inline constexpr auto value_UV_FS_SYMLINK_JUNCTION = (UV_FS_SYMLINK_JUNCTION);
inline const auto value_UV_FS_UTIME_NOW = (UV_FS_UTIME_NOW);
inline const auto value_UV_FS_UTIME_OMIT = (UV_FS_UTIME_OMIT);
#ifdef UV_HAVE_KQUEUE
inline constexpr auto value_UV_HAVE_KQUEUE = (UV_HAVE_KQUEUE);
#endif
inline constexpr auto value_UV_IF_NAMESIZE = (UV_IF_NAMESIZE);
inline constexpr auto value_UV_MAXHOSTNAMESIZE = (UV_MAXHOSTNAMESIZE);
inline constexpr auto value_UV_PRIORITY_ABOVE_NORMAL = (UV_PRIORITY_ABOVE_NORMAL);
inline constexpr auto value_UV_PRIORITY_BELOW_NORMAL = (UV_PRIORITY_BELOW_NORMAL);
inline constexpr auto value_UV_PRIORITY_HIGH = (UV_PRIORITY_HIGH);
inline constexpr auto value_UV_PRIORITY_HIGHEST = (UV_PRIORITY_HIGHEST);
inline constexpr auto value_UV_PRIORITY_LOW = (UV_PRIORITY_LOW);
inline constexpr auto value_UV_PRIORITY_NORMAL = (UV_PRIORITY_NORMAL);
inline constexpr auto value_UV_VERSION_HEX = (UV_VERSION_HEX);
inline constexpr auto value_UV_VERSION_IS_RELEASE = (UV_VERSION_IS_RELEASE);
inline constexpr auto value_UV_VERSION_MAJOR = (UV_VERSION_MAJOR);
inline constexpr auto value_UV_VERSION_MINOR = (UV_VERSION_MINOR);
inline constexpr auto value_UV_VERSION_PATCH = (UV_VERSION_PATCH);
inline constexpr auto value_UV_VERSION_SUFFIX = (UV_VERSION_SUFFIX);
}  // namespace mwrap_libuv_capture

#undef UV_FS_COPYFILE_EXCL
#undef UV_FS_COPYFILE_FICLONE
#undef UV_FS_COPYFILE_FICLONE_FORCE
#undef UV_FS_O_APPEND
#undef UV_FS_O_CREAT
#undef UV_FS_O_DIRECT
#undef UV_FS_O_DIRECTORY
#undef UV_FS_O_DSYNC
#undef UV_FS_O_EXCL
#undef UV_FS_O_EXLOCK
#undef UV_FS_O_FILEMAP
#undef UV_FS_O_NOATIME
#undef UV_FS_O_NOCTTY
#undef UV_FS_O_NOFOLLOW
#undef UV_FS_O_NONBLOCK
#undef UV_FS_O_RANDOM
#undef UV_FS_O_RDONLY
#undef UV_FS_O_RDWR
#undef UV_FS_O_SEQUENTIAL
#undef UV_FS_O_SHORT_LIVED
#undef UV_FS_O_SYMLINK
#undef UV_FS_O_SYNC
#undef UV_FS_O_TEMPORARY
#undef UV_FS_O_TRUNC
#undef UV_FS_O_WRONLY
#undef UV_FS_SYMLINK_DIR
#undef UV_FS_SYMLINK_JUNCTION
#undef UV_FS_UTIME_NOW
#undef UV_FS_UTIME_OMIT
#undef UV_HAVE_KQUEUE
#undef UV_IF_NAMESIZE
#undef UV_MAXHOSTNAMESIZE
#undef UV_PRIORITY_ABOVE_NORMAL
#undef UV_PRIORITY_BELOW_NORMAL
#undef UV_PRIORITY_HIGH
#undef UV_PRIORITY_HIGHEST
#undef UV_PRIORITY_LOW
#undef UV_PRIORITY_NORMAL
#undef UV_VERSION_HEX
#undef UV_VERSION_IS_RELEASE
#undef UV_VERSION_MAJOR
#undef UV_VERSION_MINOR
#undef UV_VERSION_PATCH
#undef UV_VERSION_SUFFIX

export module mcpplibs.mwrap.libuv.macros;

export namespace mcpplibs::mwrap::libuv::macros {
inline constexpr auto UV_FS_COPYFILE_EXCL = mwrap_libuv_capture::value_UV_FS_COPYFILE_EXCL;
inline constexpr auto UV_FS_COPYFILE_FICLONE = mwrap_libuv_capture::value_UV_FS_COPYFILE_FICLONE;
inline constexpr auto UV_FS_COPYFILE_FICLONE_FORCE = mwrap_libuv_capture::value_UV_FS_COPYFILE_FICLONE_FORCE;
inline constexpr auto UV_FS_O_APPEND = mwrap_libuv_capture::value_UV_FS_O_APPEND;
inline constexpr auto UV_FS_O_CREAT = mwrap_libuv_capture::value_UV_FS_O_CREAT;
inline constexpr auto UV_FS_O_DIRECT = mwrap_libuv_capture::value_UV_FS_O_DIRECT;
inline constexpr auto UV_FS_O_DIRECTORY = mwrap_libuv_capture::value_UV_FS_O_DIRECTORY;
inline constexpr auto UV_FS_O_DSYNC = mwrap_libuv_capture::value_UV_FS_O_DSYNC;
inline constexpr auto UV_FS_O_EXCL = mwrap_libuv_capture::value_UV_FS_O_EXCL;
inline constexpr auto UV_FS_O_EXLOCK = mwrap_libuv_capture::value_UV_FS_O_EXLOCK;
inline constexpr auto UV_FS_O_FILEMAP = mwrap_libuv_capture::value_UV_FS_O_FILEMAP;
inline constexpr auto UV_FS_O_NOATIME = mwrap_libuv_capture::value_UV_FS_O_NOATIME;
inline constexpr auto UV_FS_O_NOCTTY = mwrap_libuv_capture::value_UV_FS_O_NOCTTY;
inline constexpr auto UV_FS_O_NOFOLLOW = mwrap_libuv_capture::value_UV_FS_O_NOFOLLOW;
inline constexpr auto UV_FS_O_NONBLOCK = mwrap_libuv_capture::value_UV_FS_O_NONBLOCK;
inline constexpr auto UV_FS_O_RANDOM = mwrap_libuv_capture::value_UV_FS_O_RANDOM;
inline constexpr auto UV_FS_O_RDONLY = mwrap_libuv_capture::value_UV_FS_O_RDONLY;
inline constexpr auto UV_FS_O_RDWR = mwrap_libuv_capture::value_UV_FS_O_RDWR;
inline constexpr auto UV_FS_O_SEQUENTIAL = mwrap_libuv_capture::value_UV_FS_O_SEQUENTIAL;
inline constexpr auto UV_FS_O_SHORT_LIVED = mwrap_libuv_capture::value_UV_FS_O_SHORT_LIVED;
inline constexpr auto UV_FS_O_SYMLINK = mwrap_libuv_capture::value_UV_FS_O_SYMLINK;
inline constexpr auto UV_FS_O_SYNC = mwrap_libuv_capture::value_UV_FS_O_SYNC;
inline constexpr auto UV_FS_O_TEMPORARY = mwrap_libuv_capture::value_UV_FS_O_TEMPORARY;
inline constexpr auto UV_FS_O_TRUNC = mwrap_libuv_capture::value_UV_FS_O_TRUNC;
inline constexpr auto UV_FS_O_WRONLY = mwrap_libuv_capture::value_UV_FS_O_WRONLY;
inline constexpr auto UV_FS_SYMLINK_DIR = mwrap_libuv_capture::value_UV_FS_SYMLINK_DIR;
inline constexpr auto UV_FS_SYMLINK_JUNCTION = mwrap_libuv_capture::value_UV_FS_SYMLINK_JUNCTION;
inline const auto UV_FS_UTIME_NOW = mwrap_libuv_capture::value_UV_FS_UTIME_NOW;
inline const auto UV_FS_UTIME_OMIT = mwrap_libuv_capture::value_UV_FS_UTIME_OMIT;
#ifdef UV_HAVE_KQUEUE
inline constexpr auto UV_HAVE_KQUEUE = mwrap_libuv_capture::value_UV_HAVE_KQUEUE;
#endif
inline constexpr auto UV_IF_NAMESIZE = mwrap_libuv_capture::value_UV_IF_NAMESIZE;
inline constexpr auto UV_MAXHOSTNAMESIZE = mwrap_libuv_capture::value_UV_MAXHOSTNAMESIZE;
inline constexpr auto UV_PRIORITY_ABOVE_NORMAL = mwrap_libuv_capture::value_UV_PRIORITY_ABOVE_NORMAL;
inline constexpr auto UV_PRIORITY_BELOW_NORMAL = mwrap_libuv_capture::value_UV_PRIORITY_BELOW_NORMAL;
inline constexpr auto UV_PRIORITY_HIGH = mwrap_libuv_capture::value_UV_PRIORITY_HIGH;
inline constexpr auto UV_PRIORITY_HIGHEST = mwrap_libuv_capture::value_UV_PRIORITY_HIGHEST;
inline constexpr auto UV_PRIORITY_LOW = mwrap_libuv_capture::value_UV_PRIORITY_LOW;
inline constexpr auto UV_PRIORITY_NORMAL = mwrap_libuv_capture::value_UV_PRIORITY_NORMAL;
inline constexpr auto UV_VERSION_HEX = mwrap_libuv_capture::value_UV_VERSION_HEX;
inline constexpr auto UV_VERSION_IS_RELEASE = mwrap_libuv_capture::value_UV_VERSION_IS_RELEASE;
inline constexpr auto UV_VERSION_MAJOR = mwrap_libuv_capture::value_UV_VERSION_MAJOR;
inline constexpr auto UV_VERSION_MINOR = mwrap_libuv_capture::value_UV_VERSION_MINOR;
inline constexpr auto UV_VERSION_PATCH = mwrap_libuv_capture::value_UV_VERSION_PATCH;
inline constexpr auto UV_VERSION_SUFFIX = mwrap_libuv_capture::value_UV_VERSION_SUFFIX;
}  // namespace mcpplibs::mwrap::libuv::macros
