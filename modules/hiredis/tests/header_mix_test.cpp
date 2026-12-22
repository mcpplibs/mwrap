#include <hiredis.h>
#include <async.h>
#include <read.h>
#include <sds.h>
#include <alloc.h>
#include <mwrap/hiredis/macros.hpp>

import std;
import mcpplibs.mwrap.hiredis;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw headers and module name the same entities", tag{"header mix"}, [] {
    ::redisReader *reader = ::redisReaderCreate();
    expect(fatal(reader != nullptr));
    expect(eq(HIREDIS_MAJOR, 1));
    expect(eq(HIREDIS_MINOR, 5));
    expect(eq(HIREDIS_PATCH, 1));
    expect(redisReaderGetObject(reader) == nullptr);
    constexpr std::string_view msg = "+PONG\r\n";
    expect(fatal(eq(redisReaderFeed(reader, msg.data(), msg.size()), REDIS_OK)));
    void *reply = nullptr;
    expect(fatal(eq(redisReaderGetReply(reader, &reply), REDIS_OK)));
    expect(fatal(reply != nullptr));
    auto *r = static_cast<::redisReply *>(reply);
    expect(eq(std::string_view{r->str, r->len}, std::string_view{"PONG"}));
    expect(!redisIsPushReply(r));
    sds s = sdsnew("mix");
    expect(eq(mcpplibs::mwrap::hiredis::sdslen(s), std::size_t{3}));
    sdsfree(s);
    freeReplyObject(reply);
    redisReaderFree(reader);
}};
