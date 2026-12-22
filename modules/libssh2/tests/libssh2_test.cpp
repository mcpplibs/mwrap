import std;
import mcpplibs.mwrap.libssh2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::libssh2::macros;

UTest init_session_and_algs{"init, version, mbedTLS backend, session config and supported algorithms", tag{"api"}, [] {
    expect(fatal(eq(libssh2_init(0), 0)));
    expect(eq(std::string_view{libssh2_version(0)}, std::string_view{LIBSSH2_VERSION}));
    expect(eq(std::string_view{libssh2_version(LIBSSH2_VERSION_NUM)}, std::string_view{LIBSSH2_VERSION}));
    expect(eq(libssh2_crypto_engine(), libssh2_mbedtls));

    LIBSSH2_SESSION* session = libssh2_session_init();
    expect(fatal(ne(session, static_cast<LIBSSH2_SESSION*>(nullptr))));

    expect(eq(libssh2_session_flag(session, LIBSSH2_FLAG_COMPRESS, 1), 0));
    expect(eq(libssh2_session_banner_set(session, "SSH-2.0-mwrap_test"), 0));
    libssh2_session_set_timeout(session, 5000);
    expect(eq(libssh2_session_get_timeout(session), 5000L));
    expect(eq(libssh2_session_set_last_error(session, LIBSSH2_ERROR_INVAL, "bad arg"), LIBSSH2_ERROR_INVAL));
    expect(eq(libssh2_session_last_errno(session), LIBSSH2_ERROR_INVAL));
    char* errmsg = nullptr;
    int errlen = 0;
    expect(eq(libssh2_session_last_error(session, &errmsg, &errlen, 0), LIBSSH2_ERROR_INVAL));
    expect(eq(std::string_view{errmsg, static_cast<std::size_t>(errlen)}, std::string_view{"bad arg"}));

    const char** algs = nullptr;
    const int n = libssh2_session_supported_algs(session, LIBSSH2_METHOD_KEX, &algs);
    expect(fatal(gt(n, 0)));
    expect(ne(algs, static_cast<const char**>(nullptr)));
    libssh2_free(session, const_cast<char**>(algs));

    expect(eq(libssh2_session_disconnect(session, "bye"), 0));
    expect(eq(libssh2_session_free(session), 0));
    libssh2_exit();
}};

UTest knownhosts_and_base64{"known_hosts add/check/writeline and base64_decode", tag{"api"}, [] {
    expect(fatal(eq(libssh2_init(0), 0)));
    LIBSSH2_SESSION* session = libssh2_session_init();
    expect(fatal(ne(session, static_cast<LIBSSH2_SESSION*>(nullptr))));

    // Base64 decode sanity
    char* decoded = nullptr;
    unsigned int dlen = 0;
    expect(eq(libssh2_base64_decode(session, &decoded, &dlen, "bXdyYXA=", 8), 0));
    expect(eq(std::string_view{decoded, static_cast<std::size_t>(dlen)}, std::string_view{"mwrap"}));
    libssh2_free(session, decoded);

    // known_hosts round-trip
    LIBSSH2_KNOWNHOSTS* nh = libssh2_knownhost_init(session);
    expect(fatal(ne(nh, static_cast<LIBSSH2_KNOWNHOSTS*>(nullptr))));
    const char key[] = "fake-raw-hostkey-bytes";
    const char other[] = "different-hostkey-byte";
    struct libssh2_knownhost* store = nullptr;
    const int typemask = LIBSSH2_KNOWNHOST_TYPE_PLAIN | LIBSSH2_KNOWNHOST_KEYENC_RAW | LIBSSH2_KNOWNHOST_KEY_SSHRSA;
    expect(eq(libssh2_knownhost_addc(nh, "example.com", nullptr, key, sizeof(key) - 1,
                                     "test", 4, typemask, &store), 0));

    struct libssh2_knownhost* found = nullptr;
    expect(eq(libssh2_knownhost_check(nh, "example.com", key, sizeof(key) - 1, typemask, &found),
              LIBSSH2_KNOWNHOST_CHECK_MATCH));
    expect(eq(libssh2_knownhost_check(nh, "example.com", other, sizeof(other) - 1, typemask, &found),
              LIBSSH2_KNOWNHOST_CHECK_MISMATCH));
    expect(eq(libssh2_knownhost_check(nh, "missing.example", key, sizeof(key) - 1, typemask, &found),
              LIBSSH2_KNOWNHOST_CHECK_NOTFOUND));

    char line[256]{};
    std::size_t outlen = 0;
    expect(eq(libssh2_knownhost_writeline(nh, store, line, sizeof(line), &outlen,
                                          LIBSSH2_KNOWNHOST_FILE_OPENSSH), 0));
    expect(gt(outlen, std::size_t{0}));

    libssh2_knownhost_free(nh);
    libssh2_session_free(session);
    libssh2_exit();
}};
