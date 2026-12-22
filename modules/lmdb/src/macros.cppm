// mcpplibs.mwrap.lmdb.macros — the macros of <lmdb.h> that are values or computations, under
// their original names in mcpplibs::mwrap::lmdb::macros (a named module cannot export a macro).
module;
#include <lmdb.h>

namespace mwrap_lmdb_capture {
inline constexpr auto value_MDB_ADDR_BUSY = (MDB_ADDR_BUSY);
inline constexpr auto value_MDB_APPEND = (MDB_APPEND);
inline constexpr auto value_MDB_APPENDDUP = (MDB_APPENDDUP);
inline constexpr auto value_MDB_BAD_CHECKSUM = (MDB_BAD_CHECKSUM);
inline constexpr auto value_MDB_BAD_DBI = (MDB_BAD_DBI);
inline constexpr auto value_MDB_BAD_RSLOT = (MDB_BAD_RSLOT);
inline constexpr auto value_MDB_BAD_TXN = (MDB_BAD_TXN);
inline constexpr auto value_MDB_BAD_VALSIZE = (MDB_BAD_VALSIZE);
inline constexpr auto value_MDB_CANT_ROLLBACK = (MDB_CANT_ROLLBACK);
inline constexpr auto value_MDB_CORRUPTED = (MDB_CORRUPTED);
inline constexpr auto value_MDB_CP_COMPACT = (MDB_CP_COMPACT);
inline constexpr auto value_MDB_CREATE = (MDB_CREATE);
inline constexpr auto value_MDB_CRYPTO_FAIL = (MDB_CRYPTO_FAIL);
inline constexpr auto value_MDB_CURRENT = (MDB_CURRENT);
inline constexpr auto value_MDB_CURSOR_FULL = (MDB_CURSOR_FULL);
inline constexpr auto value_MDB_DBIS_BUSY = (MDB_DBIS_BUSY);
inline constexpr auto value_MDB_DBS_FULL = (MDB_DBS_FULL);
inline constexpr auto value_MDB_DUPFIXED = (MDB_DUPFIXED);
inline constexpr auto value_MDB_DUPSORT = (MDB_DUPSORT);
inline constexpr auto value_MDB_ENCRYPT = (MDB_ENCRYPT);
inline constexpr auto value_MDB_ENV_BUSY = (MDB_ENV_BUSY);
inline constexpr auto value_MDB_ENV_ENCRYPTION = (MDB_ENV_ENCRYPTION);
inline constexpr auto value_MDB_FIXEDMAP = (MDB_FIXEDMAP);
inline constexpr auto value_MDB_INCOMPATIBLE = (MDB_INCOMPATIBLE);
inline constexpr auto value_MDB_INTEGERDUP = (MDB_INTEGERDUP);
inline constexpr auto value_MDB_INTEGERKEY = (MDB_INTEGERKEY);
inline constexpr auto value_MDB_INVALID = (MDB_INVALID);
inline constexpr auto value_MDB_IS_READONLY = (MDB_IS_READONLY);
inline constexpr auto value_MDB_KEYEXIST = (MDB_KEYEXIST);
inline constexpr auto value_MDB_LAST_ERRCODE = (MDB_LAST_ERRCODE);
inline constexpr auto value_MDB_MAPASYNC = (MDB_MAPASYNC);
inline constexpr auto value_MDB_MAP_FULL = (MDB_MAP_FULL);
inline constexpr auto value_MDB_MAP_RESIZED = (MDB_MAP_RESIZED);
inline constexpr auto value_MDB_MULTIPLE = (MDB_MULTIPLE);
inline constexpr auto value_MDB_NODUPDATA = (MDB_NODUPDATA);
inline constexpr auto value_MDB_NOLOCK = (MDB_NOLOCK);
inline constexpr auto value_MDB_NOMEMINIT = (MDB_NOMEMINIT);
inline constexpr auto value_MDB_NOMETASYNC = (MDB_NOMETASYNC);
inline constexpr auto value_MDB_NOOVERWRITE = (MDB_NOOVERWRITE);
inline constexpr auto value_MDB_NORDAHEAD = (MDB_NORDAHEAD);
inline constexpr auto value_MDB_NOSUBDIR = (MDB_NOSUBDIR);
inline constexpr auto value_MDB_NOSYNC = (MDB_NOSYNC);
inline constexpr auto value_MDB_NOTFOUND = (MDB_NOTFOUND);
inline constexpr auto value_MDB_NOTLS = (MDB_NOTLS);
inline constexpr auto value_MDB_PAGE_FULL = (MDB_PAGE_FULL);
inline constexpr auto value_MDB_PAGE_NOTFOUND = (MDB_PAGE_NOTFOUND);
inline constexpr auto value_MDB_PANIC = (MDB_PANIC);
inline constexpr auto value_MDB_PREVSNAPSHOT = (MDB_PREVSNAPSHOT);
inline constexpr auto value_MDB_PROBLEM = (MDB_PROBLEM);
inline constexpr auto value_MDB_RDONLY = (MDB_RDONLY);
inline constexpr auto value_MDB_READERS_FULL = (MDB_READERS_FULL);
inline constexpr auto value_MDB_REMAP_CHUNKS = (MDB_REMAP_CHUNKS);
inline constexpr auto value_MDB_RESERVE = (MDB_RESERVE);
inline constexpr auto value_MDB_REVERSEDUP = (MDB_REVERSEDUP);
inline constexpr auto value_MDB_REVERSEKEY = (MDB_REVERSEKEY);
inline constexpr auto value_MDB_RPAGE_CACHE = (MDB_RPAGE_CACHE);
inline constexpr auto value_MDB_SHORT_WRITE = (MDB_SHORT_WRITE);
inline constexpr auto value_MDB_SIZE_MAX = (MDB_SIZE_MAX);
inline constexpr auto value_MDB_SUCCESS = (MDB_SUCCESS);
inline constexpr auto value_MDB_TLS_FULL = (MDB_TLS_FULL);
inline constexpr auto value_MDB_TXN_FULL = (MDB_TXN_FULL);
inline constexpr auto value_MDB_TXN_PENDING = (MDB_TXN_PENDING);
inline constexpr auto value_MDB_VERSION_DATE = (MDB_VERSION_DATE);
inline constexpr auto value_MDB_VERSION_FULL = (MDB_VERSION_FULL);
inline constexpr auto value_MDB_VERSION_MAJOR = (MDB_VERSION_MAJOR);
inline constexpr auto value_MDB_VERSION_MINOR = (MDB_VERSION_MINOR);
inline constexpr auto value_MDB_VERSION_MISMATCH = (MDB_VERSION_MISMATCH);
inline constexpr auto value_MDB_VERSION_PATCH = (MDB_VERSION_PATCH);
inline constexpr auto value_MDB_VERSION_STRING = (MDB_VERSION_STRING);
inline constexpr auto value_MDB_WRITEMAP = (MDB_WRITEMAP);
}  // namespace mwrap_lmdb_capture

#undef MDB_ADDR_BUSY
#undef MDB_APPEND
#undef MDB_APPENDDUP
#undef MDB_BAD_CHECKSUM
#undef MDB_BAD_DBI
#undef MDB_BAD_RSLOT
#undef MDB_BAD_TXN
#undef MDB_BAD_VALSIZE
#undef MDB_CANT_ROLLBACK
#undef MDB_CORRUPTED
#undef MDB_CP_COMPACT
#undef MDB_CREATE
#undef MDB_CRYPTO_FAIL
#undef MDB_CURRENT
#undef MDB_CURSOR_FULL
#undef MDB_DBIS_BUSY
#undef MDB_DBS_FULL
#undef MDB_DUPFIXED
#undef MDB_DUPSORT
#undef MDB_ENCRYPT
#undef MDB_ENV_BUSY
#undef MDB_ENV_ENCRYPTION
#undef MDB_FIXEDMAP
#undef MDB_INCOMPATIBLE
#undef MDB_INTEGERDUP
#undef MDB_INTEGERKEY
#undef MDB_INVALID
#undef MDB_IS_READONLY
#undef MDB_KEYEXIST
#undef MDB_LAST_ERRCODE
#undef MDB_MAPASYNC
#undef MDB_MAP_FULL
#undef MDB_MAP_RESIZED
#undef MDB_MULTIPLE
#undef MDB_NODUPDATA
#undef MDB_NOLOCK
#undef MDB_NOMEMINIT
#undef MDB_NOMETASYNC
#undef MDB_NOOVERWRITE
#undef MDB_NORDAHEAD
#undef MDB_NOSUBDIR
#undef MDB_NOSYNC
#undef MDB_NOTFOUND
#undef MDB_NOTLS
#undef MDB_PAGE_FULL
#undef MDB_PAGE_NOTFOUND
#undef MDB_PANIC
#undef MDB_PREVSNAPSHOT
#undef MDB_PROBLEM
#undef MDB_RDONLY
#undef MDB_READERS_FULL
#undef MDB_REMAP_CHUNKS
#undef MDB_RESERVE
#undef MDB_REVERSEDUP
#undef MDB_REVERSEKEY
#undef MDB_RPAGE_CACHE
#undef MDB_SHORT_WRITE
#undef MDB_SIZE_MAX
#undef MDB_SUCCESS
#undef MDB_TLS_FULL
#undef MDB_TXN_FULL
#undef MDB_TXN_PENDING
#undef MDB_VERSION_DATE
#undef MDB_VERSION_FULL
#undef MDB_VERSION_MAJOR
#undef MDB_VERSION_MINOR
#undef MDB_VERSION_MISMATCH
#undef MDB_VERSION_PATCH
#undef MDB_VERSION_STRING
#undef MDB_WRITEMAP
#undef MDB_VERINT
#undef mdb_close
#undef mdb_open

export module mcpplibs.mwrap.lmdb.macros;

export namespace mcpplibs::mwrap::lmdb::macros {
inline constexpr auto MDB_ADDR_BUSY = mwrap_lmdb_capture::value_MDB_ADDR_BUSY;
inline constexpr auto MDB_APPEND = mwrap_lmdb_capture::value_MDB_APPEND;
inline constexpr auto MDB_APPENDDUP = mwrap_lmdb_capture::value_MDB_APPENDDUP;
inline constexpr auto MDB_BAD_CHECKSUM = mwrap_lmdb_capture::value_MDB_BAD_CHECKSUM;
inline constexpr auto MDB_BAD_DBI = mwrap_lmdb_capture::value_MDB_BAD_DBI;
inline constexpr auto MDB_BAD_RSLOT = mwrap_lmdb_capture::value_MDB_BAD_RSLOT;
inline constexpr auto MDB_BAD_TXN = mwrap_lmdb_capture::value_MDB_BAD_TXN;
inline constexpr auto MDB_BAD_VALSIZE = mwrap_lmdb_capture::value_MDB_BAD_VALSIZE;
inline constexpr auto MDB_CANT_ROLLBACK = mwrap_lmdb_capture::value_MDB_CANT_ROLLBACK;
inline constexpr auto MDB_CORRUPTED = mwrap_lmdb_capture::value_MDB_CORRUPTED;
inline constexpr auto MDB_CP_COMPACT = mwrap_lmdb_capture::value_MDB_CP_COMPACT;
inline constexpr auto MDB_CREATE = mwrap_lmdb_capture::value_MDB_CREATE;
inline constexpr auto MDB_CRYPTO_FAIL = mwrap_lmdb_capture::value_MDB_CRYPTO_FAIL;
inline constexpr auto MDB_CURRENT = mwrap_lmdb_capture::value_MDB_CURRENT;
inline constexpr auto MDB_CURSOR_FULL = mwrap_lmdb_capture::value_MDB_CURSOR_FULL;
inline constexpr auto MDB_DBIS_BUSY = mwrap_lmdb_capture::value_MDB_DBIS_BUSY;
inline constexpr auto MDB_DBS_FULL = mwrap_lmdb_capture::value_MDB_DBS_FULL;
inline constexpr auto MDB_DUPFIXED = mwrap_lmdb_capture::value_MDB_DUPFIXED;
inline constexpr auto MDB_DUPSORT = mwrap_lmdb_capture::value_MDB_DUPSORT;
inline constexpr auto MDB_ENCRYPT = mwrap_lmdb_capture::value_MDB_ENCRYPT;
inline constexpr auto MDB_ENV_BUSY = mwrap_lmdb_capture::value_MDB_ENV_BUSY;
inline constexpr auto MDB_ENV_ENCRYPTION = mwrap_lmdb_capture::value_MDB_ENV_ENCRYPTION;
inline constexpr auto MDB_FIXEDMAP = mwrap_lmdb_capture::value_MDB_FIXEDMAP;
inline constexpr auto MDB_INCOMPATIBLE = mwrap_lmdb_capture::value_MDB_INCOMPATIBLE;
inline constexpr auto MDB_INTEGERDUP = mwrap_lmdb_capture::value_MDB_INTEGERDUP;
inline constexpr auto MDB_INTEGERKEY = mwrap_lmdb_capture::value_MDB_INTEGERKEY;
inline constexpr auto MDB_INVALID = mwrap_lmdb_capture::value_MDB_INVALID;
inline constexpr auto MDB_IS_READONLY = mwrap_lmdb_capture::value_MDB_IS_READONLY;
inline constexpr auto MDB_KEYEXIST = mwrap_lmdb_capture::value_MDB_KEYEXIST;
inline constexpr auto MDB_LAST_ERRCODE = mwrap_lmdb_capture::value_MDB_LAST_ERRCODE;
inline constexpr auto MDB_MAPASYNC = mwrap_lmdb_capture::value_MDB_MAPASYNC;
inline constexpr auto MDB_MAP_FULL = mwrap_lmdb_capture::value_MDB_MAP_FULL;
inline constexpr auto MDB_MAP_RESIZED = mwrap_lmdb_capture::value_MDB_MAP_RESIZED;
inline constexpr auto MDB_MULTIPLE = mwrap_lmdb_capture::value_MDB_MULTIPLE;
inline constexpr auto MDB_NODUPDATA = mwrap_lmdb_capture::value_MDB_NODUPDATA;
inline constexpr auto MDB_NOLOCK = mwrap_lmdb_capture::value_MDB_NOLOCK;
inline constexpr auto MDB_NOMEMINIT = mwrap_lmdb_capture::value_MDB_NOMEMINIT;
inline constexpr auto MDB_NOMETASYNC = mwrap_lmdb_capture::value_MDB_NOMETASYNC;
inline constexpr auto MDB_NOOVERWRITE = mwrap_lmdb_capture::value_MDB_NOOVERWRITE;
inline constexpr auto MDB_NORDAHEAD = mwrap_lmdb_capture::value_MDB_NORDAHEAD;
inline constexpr auto MDB_NOSUBDIR = mwrap_lmdb_capture::value_MDB_NOSUBDIR;
inline constexpr auto MDB_NOSYNC = mwrap_lmdb_capture::value_MDB_NOSYNC;
inline constexpr auto MDB_NOTFOUND = mwrap_lmdb_capture::value_MDB_NOTFOUND;
inline constexpr auto MDB_NOTLS = mwrap_lmdb_capture::value_MDB_NOTLS;
inline constexpr auto MDB_PAGE_FULL = mwrap_lmdb_capture::value_MDB_PAGE_FULL;
inline constexpr auto MDB_PAGE_NOTFOUND = mwrap_lmdb_capture::value_MDB_PAGE_NOTFOUND;
inline constexpr auto MDB_PANIC = mwrap_lmdb_capture::value_MDB_PANIC;
inline constexpr auto MDB_PREVSNAPSHOT = mwrap_lmdb_capture::value_MDB_PREVSNAPSHOT;
inline constexpr auto MDB_PROBLEM = mwrap_lmdb_capture::value_MDB_PROBLEM;
inline constexpr auto MDB_RDONLY = mwrap_lmdb_capture::value_MDB_RDONLY;
inline constexpr auto MDB_READERS_FULL = mwrap_lmdb_capture::value_MDB_READERS_FULL;
inline constexpr auto MDB_REMAP_CHUNKS = mwrap_lmdb_capture::value_MDB_REMAP_CHUNKS;
inline constexpr auto MDB_RESERVE = mwrap_lmdb_capture::value_MDB_RESERVE;
inline constexpr auto MDB_REVERSEDUP = mwrap_lmdb_capture::value_MDB_REVERSEDUP;
inline constexpr auto MDB_REVERSEKEY = mwrap_lmdb_capture::value_MDB_REVERSEKEY;
inline constexpr auto MDB_RPAGE_CACHE = mwrap_lmdb_capture::value_MDB_RPAGE_CACHE;
inline constexpr auto MDB_SHORT_WRITE = mwrap_lmdb_capture::value_MDB_SHORT_WRITE;
inline constexpr auto MDB_SIZE_MAX = mwrap_lmdb_capture::value_MDB_SIZE_MAX;
inline constexpr auto MDB_SUCCESS = mwrap_lmdb_capture::value_MDB_SUCCESS;
inline constexpr auto MDB_TLS_FULL = mwrap_lmdb_capture::value_MDB_TLS_FULL;
inline constexpr auto MDB_TXN_FULL = mwrap_lmdb_capture::value_MDB_TXN_FULL;
inline constexpr auto MDB_TXN_PENDING = mwrap_lmdb_capture::value_MDB_TXN_PENDING;
inline constexpr auto MDB_VERSION_DATE = mwrap_lmdb_capture::value_MDB_VERSION_DATE;
inline constexpr auto MDB_VERSION_FULL = mwrap_lmdb_capture::value_MDB_VERSION_FULL;
inline constexpr auto MDB_VERSION_MAJOR = mwrap_lmdb_capture::value_MDB_VERSION_MAJOR;
inline constexpr auto MDB_VERSION_MINOR = mwrap_lmdb_capture::value_MDB_VERSION_MINOR;
inline constexpr auto MDB_VERSION_MISMATCH = mwrap_lmdb_capture::value_MDB_VERSION_MISMATCH;
inline constexpr auto MDB_VERSION_PATCH = mwrap_lmdb_capture::value_MDB_VERSION_PATCH;
inline constexpr auto MDB_VERSION_STRING = mwrap_lmdb_capture::value_MDB_VERSION_STRING;
inline constexpr auto MDB_WRITEMAP = mwrap_lmdb_capture::value_MDB_WRITEMAP;

inline constexpr int MDB_VERINT(int a, int b, int c) noexcept {
    return (a << 24) | (b << 16) | c;
}

inline void mdb_close(MDB_env *env, MDB_dbi dbi) {
    ::mdb_dbi_close(env, dbi);
}

inline int mdb_open(MDB_txn *txn, const char *name, unsigned int flags, MDB_dbi *dbi) {
    return ::mdb_dbi_open(txn, name, flags, dbi);
}
}  // namespace mcpplibs::mwrap::lmdb::macros
