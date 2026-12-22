// mcpplibs.mwrap.hiredis — hiredis 1.5.1, the minimalistic C client for Redis, as a C++23 module. Every
// exported name is the upstream global, unchanged; the macros are in the .macros module, re-exported here.
module;
#include <hiredis.h>
#include <async.h>
#include <read.h>
#include <sds.h>
#include <alloc.h>

export module mcpplibs.mwrap.hiredis;

export import mcpplibs.mwrap.hiredis.macros;

// types
export using ::hiredisAllocFuncs;
export using ::redisAsyncContext;
export using ::redisCallback;
export using ::redisCallbackList;
export using ::redisConnectionType;
export using ::redisContext;
export using ::redisContextFuncs;
export using ::redisFD;
export using ::redisOptions;
export using ::redisReadTask;
export using ::redisReader;
export using ::redisReply;
export using ::redisReplyObjectFunctions;
export using ::redisSsl;
export using ::sds;
export using ::sdshdr16;
export using ::sdshdr32;
export using ::sdshdr5;
export using ::sdshdr64;
export using ::sdshdr8;

// enumerators
export using ::REDIS_CONN_TCP;
export using ::REDIS_CONN_UNIX;
export using ::REDIS_CONN_USERFD;

// functions
export using ::freeReplyObject;
export using ::hiredisResetAllocators;
export using ::hiredisSetAllocators;
export using ::redisAppendCommand;
export using ::redisAppendCommandArgv;
export using ::redisAppendFormattedCommand;
export using ::redisAsyncCommand;
export using ::redisAsyncCommandArgv;
export using ::redisAsyncConnect;
export using ::redisAsyncConnectBind;
export using ::redisAsyncConnectBindWithReuse;
export using ::redisAsyncConnectUnix;
export using ::redisAsyncConnectWithOptions;
export using ::redisAsyncDisconnect;
export using ::redisAsyncFormattedCommand;
export using ::redisAsyncFree;
export using ::redisAsyncHandleRead;
export using ::redisAsyncHandleTimeout;
export using ::redisAsyncHandleWrite;
export using ::redisAsyncRead;
export using ::redisAsyncSetConnectCallback;
export using ::redisAsyncSetConnectCallbackNC;
export using ::redisAsyncSetDisconnectCallback;
export using ::redisAsyncSetPushCallback;
export using ::redisAsyncSetTimeout;
export using ::redisAsyncWrite;
export using ::redisBufferRead;
export using ::redisBufferWrite;
export using ::redisCommand;
export using ::redisCommandArgv;
export using ::redisConnect;
export using ::redisConnectBindNonBlock;
export using ::redisConnectBindNonBlockWithReuse;
export using ::redisConnectFd;
export using ::redisConnectNonBlock;
export using ::redisConnectUnix;
export using ::redisConnectUnixNonBlock;
export using ::redisConnectUnixWithTimeout;
export using ::redisConnectWithOptions;
export using ::redisConnectWithTimeout;
export using ::redisEnableKeepAlive;
export using ::redisEnableKeepAliveWithInterval;
export using ::redisFormatCommand;
export using ::redisFormatCommandArgv;
export using ::redisFormatSdsCommandArgv;
export using ::redisFree;
export using ::redisFreeCommand;
export using ::redisFreeKeepFd;
export using ::redisFreeSdsCommand;
export using ::redisGetReply;
export using ::redisGetReplyFromReader;
export using ::redisReaderCreate;
export using ::redisReaderCreateWithFunctions;
export using ::redisReaderFeed;
export using ::redisReaderFree;
export using ::redisReaderGetReply;
export using ::redisReconnect;
export using ::redisSetPushCallback;
export using ::redisSetTcpUserTimeout;
export using ::redisSetTimeout;
export using ::redisvAppendCommand;
export using ::redisvAsyncCommand;
export using ::redisvCommand;
export using ::redisvFormatCommand;
export using ::sdsAllocPtr;
export using ::sdsAllocSize;
export using ::sdsIncrLen;
export using ::sdsMakeRoomFor;
export using ::sdsRemoveFreeSpace;
export using ::sds_free;
export using ::sds_malloc;
export using ::sds_realloc;
export using ::sdscat;
export using ::sdscatfmt;
export using ::sdscatlen;
export using ::sdscatprintf;
export using ::sdscatrepr;
export using ::sdscatsds;
export using ::sdscatvprintf;
export using ::sdsclear;
export using ::sdscmp;
export using ::sdscpy;
export using ::sdscpylen;
export using ::sdsdup;
export using ::sdsempty;
export using ::sdsfree;
export using ::sdsfreesplitres;
export using ::sdsfromlonglong;
export using ::sdsgrowzero;
export using ::sdsjoin;
export using ::sdsjoinsds;
export using ::sdsmapchars;
export using ::sdsnew;
export using ::sdsnewlen;
export using ::sdsrange;
export using ::sdssplitargs;
export using ::sdssplitlen;
export using ::sdstolower;
export using ::sdstoupper;
export using ::sdstrim;
export using ::sdsupdatelen;

// variables
#ifndef _WIN32
export using ::hiredisAllocFns;
#endif

// The static inline API (11): internal linkage in C++ (hi_* on POSIX, sds* everywhere), so they
// cannot be exported by `export using`. Each lives in mcpplibs::mwrap::hiredis with its original
// name and signature and calls upstream's body (hiredis_inline.cpp).
export namespace mcpplibs::mwrap::hiredis {
void *hi_malloc(size_t size);
void *hi_calloc(size_t nmemb, size_t size);
void *hi_realloc(void *ptr, size_t size);
char *hi_strdup(const char *str);
void hi_free(void *ptr);

size_t sdslen(const sds s);
size_t sdsavail(const sds s);
void sdssetlen(sds s, size_t newlen);
void sdsinclen(sds s, size_t inc);
size_t sdsalloc(const sds s);
void sdssetalloc(sds s, size_t newlen);
}  // namespace mcpplibs::mwrap::hiredis
