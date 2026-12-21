import std;
import mcpplibs.mwrap.hiredis;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::hiredis;
using namespace mcpplibs::mwrap::hiredis::macros;

UTest format_commands{"command formatting round trip", tag{"api"}, [] {
    char *cmd = nullptr;
    int n = redisFormatCommand(&cmd, "SET %s %b", "greeting", "hi\0!", std::size_t{4});
    expect(fatal(gt(n, 0)));
    expect(fatal(cmd != nullptr));
    std::string_view wire{cmd, static_cast<std::size_t>(n)};
    expect(eq(wire, std::string_view{"*3\r\n$3\r\nSET\r\n$8\r\ngreeting\r\n$4\r\nhi\0!\r\n", 37}));
    redisFreeCommand(cmd);

    const char *argv[] = {"GET", "greeting"};
    const std::size_t argvlen[] = {3, 8};
    char *argv_cmd = nullptr;
    int m = redisFormatCommandArgv(&argv_cmd, 2, argv, argvlen);
    expect(fatal(gt(m, 0)));
    expect(fatal(argv_cmd != nullptr));
    expect(eq(std::string_view{argv_cmd, static_cast<std::size_t>(m)}, std::string_view{"*2\r\n$3\r\nGET\r\n$8\r\ngreeting\r\n"}));
    redisFreeCommand(argv_cmd);

    sds sds_cmd = nullptr;
    int k = redisFormatSdsCommandArgv(&sds_cmd, 2, argv, argvlen);
    expect(fatal(gt(k, 0)));
    expect(fatal(sds_cmd != nullptr));
    expect(eq(sdslen(sds_cmd), static_cast<std::size_t>(k)));
    expect(eq(std::string_view{sds_cmd, sdslen(sds_cmd)}, std::string_view{"*2\r\n$3\r\nGET\r\n$8\r\ngreeting\r\n"}));
    redisFreeSdsCommand(sds_cmd);
}};

UTest reader_resp2_and_resp3{"RESP2 and RESP3 reply parsing", tag{"api"}, [] {
    redisReader *reader = redisReaderCreate();
    expect(fatal(reader != nullptr));

    // Chunked RESP2 array with status, integer, bulk string, nil and error.
    constexpr std::string_view part1 = "*5\r\n+OK\r\n:42\r\n$5\r\nhe";
    constexpr std::string_view part2 = "llo\r\n$-1\r\n-ERR boom\r\n";
    expect(fatal(eq(redisReaderFeed(reader, part1.data(), part1.size()), REDIS_OK)));

    void *reply = nullptr;
    expect(fatal(eq(redisReaderGetReply(reader, &reply), REDIS_OK)));
    expect(reply == nullptr);

    expect(fatal(eq(redisReaderFeed(reader, part2.data(), part2.size()), REDIS_OK)));
    expect(fatal(eq(redisReaderGetReply(reader, &reply), REDIS_OK)));
    expect(fatal(reply != nullptr));

    auto *arr = static_cast<redisReply *>(reply);
    expect(eq(arr->type, REDIS_REPLY_ARRAY));
    expect(fatal(eq(arr->elements, std::size_t{5})));
    expect(eq(arr->element[0]->type, REDIS_REPLY_STATUS));
    expect(eq(std::string_view{arr->element[0]->str, arr->element[0]->len}, std::string_view{"OK"}));
    expect(eq(arr->element[1]->type, REDIS_REPLY_INTEGER));
    expect(eq(arr->element[1]->integer, 42LL));
    expect(eq(arr->element[2]->type, REDIS_REPLY_STRING));
    expect(eq(std::string_view{arr->element[2]->str, arr->element[2]->len}, std::string_view{"hello"}));
    expect(eq(arr->element[3]->type, REDIS_REPLY_NIL));
    expect(eq(arr->element[4]->type, REDIS_REPLY_ERROR));
    expect(eq(std::string_view{arr->element[4]->str, arr->element[4]->len}, std::string_view{"ERR boom"}));
    expect(!redisIsPushReply(arr));
    freeReplyObject(reply);

    // RESP3 push reply.
    constexpr std::string_view push = ">2\r\n$7\r\nmessage\r\n$4\r\npong\r\n";
    expect(fatal(eq(redisReaderFeed(reader, push.data(), push.size()), REDIS_OK)));
    reply = nullptr;
    expect(fatal(eq(redisReaderGetReply(reader, &reply), REDIS_OK)));
    expect(fatal(reply != nullptr));
    expect(redisIsPushReply(reply));
    freeReplyObject(reply);

    // Protocol error populates reader->errstr.
    constexpr std::string_view bad = "?bogus\r\n";
    expect(fatal(eq(redisReaderFeed(reader, bad.data(), bad.size()), REDIS_OK)));
    reply = nullptr;
    expect(eq(redisReaderGetReply(reader, &reply), REDIS_ERR));
    expect(eq(reader->err, REDIS_ERR_PROTOCOL));
    expect(!std::string_view{redisReaderGetError(reader)}.empty());

    redisReaderFree(reader);
}};

UTest reader_custom_callbacks{"reader privdata and object helpers", tag{"api"}, [] {
    int marker = 123;
    redisReader *reader = redisReaderCreate();
    expect(fatal(reader != nullptr));

    redisReaderSetPrivdata(reader, &marker);
    expect(reader->privdata == &marker);
    expect(redisReaderGetObject(reader) == nullptr);

    redisReaderFree(reader);
}};

UTest sds_operations{"sds string manipulation", tag{"api"}, [] {
    sds s = sdsnew("redis");
    expect(fatal(s != nullptr));
    expect(eq(sdslen(s), std::size_t{5}));
    s = sdscatfmt(s, "-%i.%i", 1, 5);
    expect(eq(std::string_view{s, sdslen(s)}, std::string_view{"redis-1.5"}));

    sds copy = sdsdup(s);
    expect(eq(sdscmp(s, copy), 0));
    sdstoupper(copy);
    expect(eq(std::string_view{copy, sdslen(copy)}, std::string_view{"REDIS-1.5"}));
    sdsrange(copy, 0, 4);
    expect(eq(std::string_view{copy, sdslen(copy)}, std::string_view{"REDIS"}));

    int count = 0;
    sds *parts = sdssplitlen(s, static_cast<int>(sdslen(s)), "-", 1, &count);
    expect(fatal(eq(count, 2)));
    expect(eq(std::string_view{parts[0], sdslen(parts[0])}, std::string_view{"redis"}));
    expect(eq(std::string_view{parts[1], sdslen(parts[1])}, std::string_view{"1.5"}));
    sdsfreesplitres(parts, count);

    sdsfree(copy);
    sdsfree(s);
}};

UTest allocator_hooks{"custom allocator hooks", tag{"api"}, [] {
    static int alloc_calls = 0;
    hiredisAllocFuncs custom{
        .mallocFn = [](std::size_t size) -> void * {
            ++alloc_calls;
            return std::malloc(size);
        },
        .callocFn = std::calloc,
        .reallocFn = std::realloc,
        .strdupFn = [](const char *str) -> char * {
            auto n = std::strlen(str) + 1;
            auto *p = static_cast<char *>(std::malloc(n));
            if (p != nullptr) {
                std::memcpy(p, str, n);
            }
            return p;
        },
        .freeFn = std::free,
    };

    hiredisAllocFuncs prev = hiredisSetAllocators(&custom);
    void *p = hi_malloc(32);
    expect(fatal(p != nullptr));
    expect(gt(alloc_calls, 0));
    hi_free(p);
    hiredisSetAllocators(&prev);
    hiredisResetAllocators();
}};

UTest options_helpers{"REDIS_OPTIONS_SET_* module functions", tag{"api"}, [] {
    int marker = 7;
    redisOptions opts{};
    REDIS_OPTIONS_SET_TCP(&opts, "127.0.0.1", 6379);
    expect(eq(opts.type, REDIS_CONN_TCP));
    expect(eq(std::string_view{opts.endpoint.tcp.ip}, std::string_view{"127.0.0.1"}));
    expect(eq(opts.endpoint.tcp.port, 6379));

    REDIS_OPTIONS_SET_PRIVDATA(&opts, &marker, nullptr);
    expect(opts.privdata == &marker);
    expect(opts.free_privdata == nullptr);

    REDIS_OPTIONS_SET_UNIX(&opts, "/tmp/redis.sock");
    expect(eq(opts.type, REDIS_CONN_UNIX));
    expect(eq(std::string_view{opts.endpoint.unix_socket}, std::string_view{"/tmp/redis.sock"}));
}};
