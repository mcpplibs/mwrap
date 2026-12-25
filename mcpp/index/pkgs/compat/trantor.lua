-- SPDX-License-Identifier: CC0-1.0
-- Maintained in mcpplibs/mwrap (mcpp/index) and mirrored into mcpp-index at each mwrap release;
-- report problems and send changes there. No extensions.autoupdate: the version moves with mwrap's pins.
--
-- Trantor, the non-blocking TCP reactor under Drogon, built as upstream's CMakeLists builds it: the static
-- library with the system resolver (no c-ares, no spdlog). Without a feature it has no TLS provider; the feature
-- `openssl` builds upstream's OpenSSL provider and hashes over compat.openssl.
package = {
    spec = "1",
    namespace = "compat",
    name = "trantor",
    description = "Trantor non-blocking TCP reactor (static; TLS with the openssl feature)",
    licenses = { "BSD-3-Clause" },
    repo = "https://github.com/an-tao/trantor",
    type = "package",

    xpm = {
        linux = {
            ["1.5.29"] = {
                url = {
                    GLOBAL = "https://github.com/an-tao/trantor/archive/refs/tags/v1.5.29.tar.gz",
                    CN     = "https://gitcode.com/mcpp-res/trantor/releases/download/1.5.29/trantor-1.5.29.tar.gz",
                },
                sha256 = "0e6b9cc32720cbca61ac2e04d4d9b8e1afac3f4007b5978a91461d3eb21d653b",
            },
        },
        macosx = { ref = "linux" },
        windows = { ref = "linux" },
    },

    mcpp = {
        language = "c++23",
        import_std = false,
        c_standard = "c11",
        license_files = { "*/License", "*/third_party/wepoll/LICENSE" },
        -- private_include_dirs: the directories of the package's own build, which its consumers do not search.
        include_dirs         = {
            "*",
            "*/trantor/utils",
            "*/trantor/net",
            "*/trantor/net/inner",
            "mcpp_generated/include",
        },
        private_include_dirs = { "*/trantor/utils", "*/trantor/net", "*/trantor/net/inner" },
        sources = {
            "*/trantor/utils/AsyncFileLogger.cc",
            "*/trantor/utils/ConcurrentTaskQueue.cc",
            "*/trantor/utils/Date.cc",
            "*/trantor/utils/LogStream.cc",
            "*/trantor/utils/MsgBuffer.cc",
            "*/trantor/utils/SerialTaskQueue.cc",
            "*/trantor/utils/TimingWheel.cc",
            "*/trantor/utils/Utilities.cc",
            "*/trantor/net/EventLoop.cc",
            "*/trantor/net/EventLoopThread.cc",
            "*/trantor/net/EventLoopThreadPool.cc",
            "*/trantor/net/TcpClient.cc",
            "*/trantor/net/TcpServer.cc",
            "*/trantor/net/Channel.cc",
            "*/trantor/net/inner/Acceptor.cc",
            "*/trantor/net/inner/Connector.cc",
            "*/trantor/net/inner/Poller.cc",
            "*/trantor/net/inner/Socket.cc",
            "*/trantor/net/inner/MemBufferNode.cc",
            "*/trantor/net/inner/StreamBufferNode.cc",
            "*/trantor/net/inner/AsyncStreamBufferNode.cc",
            "*/trantor/net/inner/TcpConnectionImpl.cc",
            "*/trantor/net/inner/Timer.cc",
            "*/trantor/net/inner/TimerQueue.cc",
            "*/trantor/net/inner/poller/EpollPoller.cc",
            "*/trantor/net/inner/poller/PollPoller.cc",
            "mcpp_generated/trantor_hashes.cc",  -- sha3 and blake2, when OpenSSL's file does not bring them
            "*/trantor/utils/crypto/md5.cc",
            "*/trantor/utils/crypto/sha1.cc",
            "*/trantor/utils/crypto/sha256.cc",
            "*/trantor/net/inner/NormalResolver.cc",
        },
        -- With OpenSSL the builtin md5, sha1 and sha256 stay in the list: their trantor_* names are then unused.
        features = {
            ["openssl"] = {
                defines = { "USE_OPENSSL" },
                sources = {
                    "mcpp_generated/trantor_openssl_provider.cc",
                    "*/trantor/utils/crypto/openssl.cc",
                },
                deps = { ["compat.openssl"] = "~3.5.9" },
            },
        },
        targets = { trantor = { kind = "lib" } },
        deps = {},
        linux = {
            sources  = {
                "*/trantor/utils/Logger.cc",
                "*/trantor/net/InetAddress.cc",
                "*/trantor/net/inner/FileBufferNodeUnix.cc",
            },
            cxxflags = { "-pthread" },
            ldflags  = { "-pthread" },
        },
        openkal = {
            -- openkal-musl provides <poll.h> (PollPoller), <time.h> timegm (under _GNU_SOURCE),
            -- and in6_addr.s6_addr32 (__in6_union.__s6_addr32), but neither <sys/event.h>
            -- (KQueue.cc) nor macOS pthread_threadid_np (Logger.cc).
            sources  = {
                "mcpp_generated/trantor_logger.cc",
                "mcpp_generated/trantor_inet_address.cc",
                "*/trantor/net/inner/FileBufferNodeUnix.cc",
            },
            cxxflags = { "-pthread", "-D_GNU_SOURCE" },
        },
        macosx = {
            -- KQueue is only selected by Poller.cc on macOS/BSD; KQueue.h wrongly enables USE_KQUEUE
            -- on non-Linux __unix__ targets such as openkal-musl, which has <poll.h> (PollPoller)
            -- rather than <sys/event.h>.
            sources = {
                "*/trantor/utils/Logger.cc",
                "*/trantor/net/InetAddress.cc",
                "*/trantor/net/inner/poller/KQueue.cc",
                "*/trantor/net/inner/FileBufferNodeUnix.cc",
            },
        },
        windows = {
            sources = {
                "*/trantor/utils/Logger.cc",
                "*/trantor/net/InetAddress.cc",
                "*/third_party/wepoll/Wepoll.c",
                "*/trantor/utils/WindowsSupport.cc",
                "*/trantor/net/inner/FileBufferNodeWin.cc",
            },
            include_dirs = { "*/third_party/wepoll" },
            cxxflags = { "-DNOMINMAX", "-DWIN32_LEAN_AND_MEAN", "-D_CRT_SECURE_NO_WARNINGS" },
            runtime = { libraries = { "ws2_32", "rpcrt4", "advapi32", "crypt32", "secur32" } },
        },
        target_cfg = {
            ['cfg(compiler = "msvc")'] = { cxxflags = { "/Zc:__cplusplus" } },
        },
        generated_files = {
            -- openkal-musl lacks macOS pthread_threadid_np and Linux SYS_gettid; fall back to pthread_self().
            ["mcpp_generated/trantor_logger.cc"] = [==[
#include <cstddef>
#include <cstdint>
#include <pthread.h>
static inline int pthread_threadid_np(std::nullptr_t, std::uint64_t* id)
{
    *id = static_cast<std::uint64_t>(pthread_self());
    return 0;
}
#include <trantor/utils/Logger.cc>
]==],
            -- openkal-musl exposes in6_addr.__in6_union.__s6_addr32 (s6_addr32) rather than BSD __u6_addr.
            ["mcpp_generated/trantor_inet_address.cc"] = [==[
#include <netinet/in.h>
#define __u6_addr __in6_union
#define __u6_addr32 __s6_addr32
#include <trantor/net/InetAddress.cc>
]==],
            -- Upstream's crypto/openssl.cc includes these two itself, so its CMakeLists compiles them only without TLS.
            ["mcpp_generated/trantor_hashes.cc"] = [==[
#ifndef USE_OPENSSL
#include <trantor/utils/crypto/blake2.cc>
#include <trantor/utils/crypto/sha3.cc>
#endif
]==],
            -- Upstream's OpenSSLProvider.cc takes <wincrypt.h> from <windows.h>, which WIN32_LEAN_AND_MEAN (set below)
            -- leaves out: this file includes it first.
            ["mcpp_generated/trantor_openssl_provider.cc"] = [==[
#ifdef _WIN32
#include <winsock2.h>
#include <windows.h>
#include <wincrypt.h>
#endif
#include <trantor/net/inner/tlsprovider/OpenSSLProvider.cc>
]==],
            ["mcpp_generated/include/trantor/exports.h"] = [==[
#pragma once
#define TRANTOR_EXPORT
#define TRANTOR_NO_EXPORT
#if defined(_MSC_VER) && !defined(__clang__)
#define TRANTOR_DEPRECATED __declspec(deprecated)
#else
#define TRANTOR_DEPRECATED __attribute__((__deprecated__))
#endif
#define TRANTOR_DEPRECATED_EXPORT TRANTOR_DEPRECATED
#define TRANTOR_DEPRECATED_NO_EXPORT TRANTOR_DEPRECATED
// What utils::tlsBackend() answers; upstream's CMakeLists passes it as a definition.
#ifndef TRANTOR_TLS_PROVIDER
#ifdef USE_OPENSSL
#define TRANTOR_TLS_PROVIDER OpenSSL
#else
#define TRANTOR_TLS_PROVIDER None
#endif
#endif
]==],
        },
    },
}
