// mcpplibs.mwrap.hiredis.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::hiredis::macros (a named module cannot export a macro).
// Review every line: a macro that is not a constant expression needs `inline const`, one
// that is not a value at all moves to [skip] in surface.toml with its reason.
module;
#include <hiredis.h>
#include <async.h>
#include <read.h>
#include <sds.h>
#include <alloc.h>

namespace mwrap_hiredis_capture {
inline constexpr auto value_HIREDIS_MAJOR = (HIREDIS_MAJOR);
inline constexpr auto value_HIREDIS_MINOR = (HIREDIS_MINOR);
inline constexpr auto value_HIREDIS_PATCH = (HIREDIS_PATCH);
inline constexpr auto value_REDIS_BLOCK = (REDIS_BLOCK);
inline constexpr auto value_REDIS_CONNECTED = (REDIS_CONNECTED);
inline constexpr auto value_REDIS_CONNECT_RETRIES = (REDIS_CONNECT_RETRIES);
inline constexpr auto value_REDIS_DISCONNECTING = (REDIS_DISCONNECTING);
inline constexpr auto value_REDIS_ERR = (REDIS_ERR);
inline constexpr auto value_REDIS_ERR_EOF = (REDIS_ERR_EOF);
inline constexpr auto value_REDIS_ERR_IO = (REDIS_ERR_IO);
inline constexpr auto value_REDIS_ERR_OOM = (REDIS_ERR_OOM);
inline constexpr auto value_REDIS_ERR_OTHER = (REDIS_ERR_OTHER);
inline constexpr auto value_REDIS_ERR_PROTOCOL = (REDIS_ERR_PROTOCOL);
inline constexpr auto value_REDIS_ERR_TIMEOUT = (REDIS_ERR_TIMEOUT);
inline constexpr auto value_REDIS_FREEING = (REDIS_FREEING);
inline constexpr auto value_REDIS_INVALID_FD = (REDIS_INVALID_FD);
inline constexpr auto value_REDIS_IN_CALLBACK = (REDIS_IN_CALLBACK);
inline constexpr auto value_REDIS_KEEPALIVE_INTERVAL = (REDIS_KEEPALIVE_INTERVAL);
inline constexpr auto value_REDIS_MONITORING = (REDIS_MONITORING);
inline constexpr auto value_REDIS_NO_AUTO_FREE = (REDIS_NO_AUTO_FREE);
inline constexpr auto value_REDIS_NO_AUTO_FREE_REPLIES = (REDIS_NO_AUTO_FREE_REPLIES);
inline constexpr auto value_REDIS_OK = (REDIS_OK);
inline constexpr auto value_REDIS_OPT_NOAUTOFREE = (REDIS_OPT_NOAUTOFREE);
inline constexpr auto value_REDIS_OPT_NOAUTOFREEREPLIES = (REDIS_OPT_NOAUTOFREEREPLIES);
inline constexpr auto value_REDIS_OPT_NONBLOCK = (REDIS_OPT_NONBLOCK);
inline constexpr auto value_REDIS_OPT_NO_PUSH_AUTOFREE = (REDIS_OPT_NO_PUSH_AUTOFREE);
inline constexpr auto value_REDIS_OPT_PREFER_IPV4 = (REDIS_OPT_PREFER_IPV4);
inline constexpr auto value_REDIS_OPT_PREFER_IPV6 = (REDIS_OPT_PREFER_IPV6);
inline constexpr auto value_REDIS_OPT_PREFER_IP_UNSPEC = (REDIS_OPT_PREFER_IP_UNSPEC);
inline constexpr auto value_REDIS_OPT_REUSEADDR = (REDIS_OPT_REUSEADDR);
inline constexpr auto value_REDIS_OPT_SET_SOCK_CLOEXEC = (REDIS_OPT_SET_SOCK_CLOEXEC);
inline constexpr auto value_REDIS_PREFER_IPV4 = (REDIS_PREFER_IPV4);
inline constexpr auto value_REDIS_PREFER_IPV6 = (REDIS_PREFER_IPV6);
inline constexpr auto value_REDIS_READER_MAX_ARRAY_ELEMENTS = (REDIS_READER_MAX_ARRAY_ELEMENTS);
inline constexpr auto value_REDIS_READER_MAX_BUF = (REDIS_READER_MAX_BUF);
inline constexpr auto value_REDIS_READER_MAX_REPLY_DEPTH = (REDIS_READER_MAX_REPLY_DEPTH);
inline constexpr auto value_REDIS_REPLY_ARRAY = (REDIS_REPLY_ARRAY);
inline constexpr auto value_REDIS_REPLY_ATTR = (REDIS_REPLY_ATTR);
inline constexpr auto value_REDIS_REPLY_BIGNUM = (REDIS_REPLY_BIGNUM);
inline constexpr auto value_REDIS_REPLY_BOOL = (REDIS_REPLY_BOOL);
inline constexpr auto value_REDIS_REPLY_DOUBLE = (REDIS_REPLY_DOUBLE);
inline constexpr auto value_REDIS_REPLY_ERROR = (REDIS_REPLY_ERROR);
inline constexpr auto value_REDIS_REPLY_INTEGER = (REDIS_REPLY_INTEGER);
inline constexpr auto value_REDIS_REPLY_MAP = (REDIS_REPLY_MAP);
inline constexpr auto value_REDIS_REPLY_NIL = (REDIS_REPLY_NIL);
inline constexpr auto value_REDIS_REPLY_PUSH = (REDIS_REPLY_PUSH);
inline constexpr auto value_REDIS_REPLY_SET = (REDIS_REPLY_SET);
inline constexpr auto value_REDIS_REPLY_STATUS = (REDIS_REPLY_STATUS);
inline constexpr auto value_REDIS_REPLY_STRING = (REDIS_REPLY_STRING);
inline constexpr auto value_REDIS_REPLY_VERB = (REDIS_REPLY_VERB);
inline constexpr auto value_REDIS_REUSEADDR = (REDIS_REUSEADDR);
inline constexpr auto value_REDIS_SUBSCRIBED = (REDIS_SUBSCRIBED);
inline constexpr auto value_REDIS_SUPPORTS_PUSH = (REDIS_SUPPORTS_PUSH);
inline constexpr auto value_SDS_MAX_PREALLOC = (SDS_MAX_PREALLOC);
inline constexpr auto value_SDS_TYPE_16 = (SDS_TYPE_16);
inline constexpr auto value_SDS_TYPE_32 = (SDS_TYPE_32);
inline constexpr auto value_SDS_TYPE_5 = (SDS_TYPE_5);
inline constexpr auto value_SDS_TYPE_64 = (SDS_TYPE_64);
inline constexpr auto value_SDS_TYPE_8 = (SDS_TYPE_8);
inline constexpr auto value_SDS_TYPE_BITS = (SDS_TYPE_BITS);
inline constexpr auto value_SDS_TYPE_MASK = (SDS_TYPE_MASK);
}  // namespace mwrap_hiredis_capture

#undef HIREDIS_MAJOR
#undef HIREDIS_MINOR
#undef HIREDIS_PATCH
#undef REDIS_BLOCK
#undef REDIS_CONNECTED
#undef REDIS_CONNECT_RETRIES
#undef REDIS_DISCONNECTING
#undef REDIS_ERR
#undef REDIS_ERR_EOF
#undef REDIS_ERR_IO
#undef REDIS_ERR_OOM
#undef REDIS_ERR_OTHER
#undef REDIS_ERR_PROTOCOL
#undef REDIS_ERR_TIMEOUT
#undef REDIS_FREEING
#undef REDIS_INVALID_FD
#undef REDIS_IN_CALLBACK
#undef REDIS_KEEPALIVE_INTERVAL
#undef REDIS_MONITORING
#undef REDIS_NO_AUTO_FREE
#undef REDIS_NO_AUTO_FREE_REPLIES
#undef REDIS_OK
#undef REDIS_OPT_NOAUTOFREE
#undef REDIS_OPT_NOAUTOFREEREPLIES
#undef REDIS_OPT_NONBLOCK
#undef REDIS_OPT_NO_PUSH_AUTOFREE
#undef REDIS_OPT_PREFER_IPV4
#undef REDIS_OPT_PREFER_IPV6
#undef REDIS_OPT_PREFER_IP_UNSPEC
#undef REDIS_OPT_REUSEADDR
#undef REDIS_OPT_SET_SOCK_CLOEXEC
#undef REDIS_PREFER_IPV4
#undef REDIS_PREFER_IPV6
#undef REDIS_READER_MAX_ARRAY_ELEMENTS
#undef REDIS_READER_MAX_BUF
#undef REDIS_READER_MAX_REPLY_DEPTH
#undef REDIS_REPLY_ARRAY
#undef REDIS_REPLY_ATTR
#undef REDIS_REPLY_BIGNUM
#undef REDIS_REPLY_BOOL
#undef REDIS_REPLY_DOUBLE
#undef REDIS_REPLY_ERROR
#undef REDIS_REPLY_INTEGER
#undef REDIS_REPLY_MAP
#undef REDIS_REPLY_NIL
#undef REDIS_REPLY_PUSH
#undef REDIS_REPLY_SET
#undef REDIS_REPLY_STATUS
#undef REDIS_REPLY_STRING
#undef REDIS_REPLY_VERB
#undef REDIS_REUSEADDR
#undef REDIS_SUBSCRIBED
#undef REDIS_SUPPORTS_PUSH
#undef SDS_MAX_PREALLOC
#undef SDS_TYPE_16
#undef SDS_TYPE_32
#undef SDS_TYPE_5
#undef SDS_TYPE_64
#undef SDS_TYPE_8
#undef SDS_TYPE_BITS
#undef SDS_TYPE_MASK
#undef REDIS_OPTIONS_SET_PRIVDATA
#undef REDIS_OPTIONS_SET_TCP
#undef REDIS_OPTIONS_SET_UNIX
#undef SDS_TYPE_5_LEN
#undef redisIsPushReply
#undef redisReaderGetError
#undef redisReaderGetObject
#undef redisReaderSetPrivdata

export module mcpplibs.mwrap.hiredis.macros;

export namespace mcpplibs::mwrap::hiredis::macros {
inline constexpr auto HIREDIS_MAJOR = mwrap_hiredis_capture::value_HIREDIS_MAJOR;
inline constexpr auto HIREDIS_MINOR = mwrap_hiredis_capture::value_HIREDIS_MINOR;
inline constexpr auto HIREDIS_PATCH = mwrap_hiredis_capture::value_HIREDIS_PATCH;
inline constexpr auto REDIS_BLOCK = mwrap_hiredis_capture::value_REDIS_BLOCK;
inline constexpr auto REDIS_CONNECTED = mwrap_hiredis_capture::value_REDIS_CONNECTED;
inline constexpr auto REDIS_CONNECT_RETRIES = mwrap_hiredis_capture::value_REDIS_CONNECT_RETRIES;
inline constexpr auto REDIS_DISCONNECTING = mwrap_hiredis_capture::value_REDIS_DISCONNECTING;
inline constexpr auto REDIS_ERR = mwrap_hiredis_capture::value_REDIS_ERR;
inline constexpr auto REDIS_ERR_EOF = mwrap_hiredis_capture::value_REDIS_ERR_EOF;
inline constexpr auto REDIS_ERR_IO = mwrap_hiredis_capture::value_REDIS_ERR_IO;
inline constexpr auto REDIS_ERR_OOM = mwrap_hiredis_capture::value_REDIS_ERR_OOM;
inline constexpr auto REDIS_ERR_OTHER = mwrap_hiredis_capture::value_REDIS_ERR_OTHER;
inline constexpr auto REDIS_ERR_PROTOCOL = mwrap_hiredis_capture::value_REDIS_ERR_PROTOCOL;
inline constexpr auto REDIS_ERR_TIMEOUT = mwrap_hiredis_capture::value_REDIS_ERR_TIMEOUT;
inline constexpr auto REDIS_FREEING = mwrap_hiredis_capture::value_REDIS_FREEING;
inline constexpr auto REDIS_INVALID_FD = mwrap_hiredis_capture::value_REDIS_INVALID_FD;
inline constexpr auto REDIS_IN_CALLBACK = mwrap_hiredis_capture::value_REDIS_IN_CALLBACK;
inline constexpr auto REDIS_KEEPALIVE_INTERVAL = mwrap_hiredis_capture::value_REDIS_KEEPALIVE_INTERVAL;
inline constexpr auto REDIS_MONITORING = mwrap_hiredis_capture::value_REDIS_MONITORING;
inline constexpr auto REDIS_NO_AUTO_FREE = mwrap_hiredis_capture::value_REDIS_NO_AUTO_FREE;
inline constexpr auto REDIS_NO_AUTO_FREE_REPLIES = mwrap_hiredis_capture::value_REDIS_NO_AUTO_FREE_REPLIES;
inline constexpr auto REDIS_OK = mwrap_hiredis_capture::value_REDIS_OK;
inline constexpr auto REDIS_OPT_NOAUTOFREE = mwrap_hiredis_capture::value_REDIS_OPT_NOAUTOFREE;
inline constexpr auto REDIS_OPT_NOAUTOFREEREPLIES = mwrap_hiredis_capture::value_REDIS_OPT_NOAUTOFREEREPLIES;
inline constexpr auto REDIS_OPT_NONBLOCK = mwrap_hiredis_capture::value_REDIS_OPT_NONBLOCK;
inline constexpr auto REDIS_OPT_NO_PUSH_AUTOFREE = mwrap_hiredis_capture::value_REDIS_OPT_NO_PUSH_AUTOFREE;
inline constexpr auto REDIS_OPT_PREFER_IPV4 = mwrap_hiredis_capture::value_REDIS_OPT_PREFER_IPV4;
inline constexpr auto REDIS_OPT_PREFER_IPV6 = mwrap_hiredis_capture::value_REDIS_OPT_PREFER_IPV6;
inline constexpr auto REDIS_OPT_PREFER_IP_UNSPEC = mwrap_hiredis_capture::value_REDIS_OPT_PREFER_IP_UNSPEC;
inline constexpr auto REDIS_OPT_REUSEADDR = mwrap_hiredis_capture::value_REDIS_OPT_REUSEADDR;
inline constexpr auto REDIS_OPT_SET_SOCK_CLOEXEC = mwrap_hiredis_capture::value_REDIS_OPT_SET_SOCK_CLOEXEC;
inline constexpr auto REDIS_PREFER_IPV4 = mwrap_hiredis_capture::value_REDIS_PREFER_IPV4;
inline constexpr auto REDIS_PREFER_IPV6 = mwrap_hiredis_capture::value_REDIS_PREFER_IPV6;
inline constexpr auto REDIS_READER_MAX_ARRAY_ELEMENTS = mwrap_hiredis_capture::value_REDIS_READER_MAX_ARRAY_ELEMENTS;
inline constexpr auto REDIS_READER_MAX_BUF = mwrap_hiredis_capture::value_REDIS_READER_MAX_BUF;
inline constexpr auto REDIS_READER_MAX_REPLY_DEPTH = mwrap_hiredis_capture::value_REDIS_READER_MAX_REPLY_DEPTH;
inline constexpr auto REDIS_REPLY_ARRAY = mwrap_hiredis_capture::value_REDIS_REPLY_ARRAY;
inline constexpr auto REDIS_REPLY_ATTR = mwrap_hiredis_capture::value_REDIS_REPLY_ATTR;
inline constexpr auto REDIS_REPLY_BIGNUM = mwrap_hiredis_capture::value_REDIS_REPLY_BIGNUM;
inline constexpr auto REDIS_REPLY_BOOL = mwrap_hiredis_capture::value_REDIS_REPLY_BOOL;
inline constexpr auto REDIS_REPLY_DOUBLE = mwrap_hiredis_capture::value_REDIS_REPLY_DOUBLE;
inline constexpr auto REDIS_REPLY_ERROR = mwrap_hiredis_capture::value_REDIS_REPLY_ERROR;
inline constexpr auto REDIS_REPLY_INTEGER = mwrap_hiredis_capture::value_REDIS_REPLY_INTEGER;
inline constexpr auto REDIS_REPLY_MAP = mwrap_hiredis_capture::value_REDIS_REPLY_MAP;
inline constexpr auto REDIS_REPLY_NIL = mwrap_hiredis_capture::value_REDIS_REPLY_NIL;
inline constexpr auto REDIS_REPLY_PUSH = mwrap_hiredis_capture::value_REDIS_REPLY_PUSH;
inline constexpr auto REDIS_REPLY_SET = mwrap_hiredis_capture::value_REDIS_REPLY_SET;
inline constexpr auto REDIS_REPLY_STATUS = mwrap_hiredis_capture::value_REDIS_REPLY_STATUS;
inline constexpr auto REDIS_REPLY_STRING = mwrap_hiredis_capture::value_REDIS_REPLY_STRING;
inline constexpr auto REDIS_REPLY_VERB = mwrap_hiredis_capture::value_REDIS_REPLY_VERB;
inline constexpr auto REDIS_REUSEADDR = mwrap_hiredis_capture::value_REDIS_REUSEADDR;
inline constexpr auto REDIS_SUBSCRIBED = mwrap_hiredis_capture::value_REDIS_SUBSCRIBED;
inline constexpr auto REDIS_SUPPORTS_PUSH = mwrap_hiredis_capture::value_REDIS_SUPPORTS_PUSH;
inline constexpr auto SDS_MAX_PREALLOC = mwrap_hiredis_capture::value_SDS_MAX_PREALLOC;
inline constexpr auto SDS_TYPE_16 = mwrap_hiredis_capture::value_SDS_TYPE_16;
inline constexpr auto SDS_TYPE_32 = mwrap_hiredis_capture::value_SDS_TYPE_32;
inline constexpr auto SDS_TYPE_5 = mwrap_hiredis_capture::value_SDS_TYPE_5;
inline constexpr auto SDS_TYPE_64 = mwrap_hiredis_capture::value_SDS_TYPE_64;
inline constexpr auto SDS_TYPE_8 = mwrap_hiredis_capture::value_SDS_TYPE_8;
inline constexpr auto SDS_TYPE_BITS = mwrap_hiredis_capture::value_SDS_TYPE_BITS;
inline constexpr auto SDS_TYPE_MASK = mwrap_hiredis_capture::value_SDS_TYPE_MASK;

// Function-like macros that are pure computations, field accessors or statement helpers: each
// argument is evaluated once.
inline void REDIS_OPTIONS_SET_TCP(::redisOptions *opts, const char *ip, int port) noexcept {
    opts->type = ::REDIS_CONN_TCP;
    opts->endpoint.tcp.ip = ip;
    opts->endpoint.tcp.port = port;
}

inline void REDIS_OPTIONS_SET_UNIX(::redisOptions *opts, const char *path) noexcept {
    opts->type = ::REDIS_CONN_UNIX;
    opts->endpoint.unix_socket = path;
}

inline void REDIS_OPTIONS_SET_PRIVDATA(::redisOptions *opts, void *data, void (*dtor)(void *)) noexcept {
    opts->privdata = data;
    opts->free_privdata = dtor;
}

constexpr auto SDS_TYPE_5_LEN(auto f) noexcept {
    return f >> SDS_TYPE_BITS;
}

inline bool redisIsPushReply(const void *r) noexcept {
    return static_cast<const ::redisReply *>(r)->type == REDIS_REPLY_PUSH;
}

inline void *redisReaderGetObject(const ::redisReader *r) noexcept {
    return r->reply;
}

inline char *redisReaderGetError(::redisReader *r) noexcept {
    return r->errstr;
}

inline const char *redisReaderGetError(const ::redisReader *r) noexcept {
    return r->errstr;
}

inline void redisReaderSetPrivdata(::redisReader *r, void *p) noexcept {
    r->privdata = p;
}
}  // namespace mcpplibs::mwrap::hiredis::macros
