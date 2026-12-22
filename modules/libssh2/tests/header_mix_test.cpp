#include <libssh2.h>
#include <libssh2_sftp.h>
#include <libssh2_publickey.h>

import std;
import mcpplibs.mwrap.libssh2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw libssh2 headers and module name the same entities", tag{"header mix"}, [] {
    expect(eq(std::string_view{libssh2_version(0)}, std::string_view{LIBSSH2_VERSION}));
    expect(eq(libssh2_crypto_engine(), libssh2_mbedtls));
    expect(LIBSSH2_SFTP_S_ISREG(LIBSSH2_SFTP_S_IFREG));
}};
