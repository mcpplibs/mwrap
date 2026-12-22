// compat.hiredis through its wrapped headers: the library is linked and called.
#include <hiredis/hiredis.h>
#include <hiredis/async.h>

#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest hiredis_compat_linked{"the library is linked via hiredis/ headers", tag{"compat"}, [] {
    expect(eq(HIREDIS_MAJOR, 1));
    expect(eq(HIREDIS_MINOR, 5));
    expect(eq(HIREDIS_PATCH, 1));

    char *cmd = nullptr;
    int len = redisFormatCommand(&cmd, "PING %s", "mcpp");
    expect(fatal(gt(len, 0)));
    expect(eq(std::string_view{cmd, static_cast<std::size_t>(len)}, std::string_view{"*2\r\n$4\r\nPING\r\n$4\r\nmcpp\r\n"}));
    redisFreeCommand(cmd);

    redisReader *reader = redisReaderCreate();
    expect(fatal(reader != nullptr));
    constexpr std::string_view resp = "+PONG\r\n";
    expect(fatal(eq(redisReaderFeed(reader, resp.data(), resp.size()), REDIS_OK)));
    void *reply = nullptr;
    expect(fatal(eq(redisReaderGetReply(reader, &reply), REDIS_OK)));
    expect(fatal(reply != nullptr));
    auto *r = static_cast<redisReply *>(reply);
    expect(eq(std::string_view{r->str, r->len}, std::string_view{"PONG"}));
    freeReplyObject(reply);
    redisReaderFree(reader);
}};
