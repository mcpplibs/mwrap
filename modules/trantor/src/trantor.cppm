// mcpplibs.mwrap.trantor — Trantor 1.5.29, the non-blocking TCP reactor, as a C++ module. Every exported
// name is the upstream's, unchanged; the constants are in the .macros module, re-exported here, and the
// logging macros in <mwrap/trantor/macros.hpp>.
module;
#include <trantor/net/EventLoop.h>
#include <trantor/net/EventLoopThread.h>
#include <trantor/net/EventLoopThreadPool.h>
#include <trantor/net/InetAddress.h>
#include <trantor/net/TcpClient.h>
#include <trantor/net/TcpConnection.h>
#include <trantor/net/TcpServer.h>
#include <trantor/net/AsyncStream.h>
#include <trantor/net/callbacks.h>
#include <trantor/net/Resolver.h>
#include <trantor/net/Channel.h>
#include <trantor/net/Certificate.h>
#include <trantor/net/TLSPolicy.h>
#include <trantor/utils/AsyncFileLogger.h>
#include <trantor/utils/ConcurrentTaskQueue.h>
#include <trantor/utils/Date.h>
#include <trantor/utils/Funcs.h>
#include <trantor/utils/LockFreeQueue.h>
#include <trantor/utils/LogStream.h>
#include <trantor/utils/Logger.h>
#include <trantor/utils/MsgBuffer.h>
#include <trantor/utils/NonCopyable.h>
#include <trantor/utils/ObjectPool.h>
#include <trantor/utils/SerialTaskQueue.h>
#include <trantor/utils/TaskQueue.h>
#include <trantor/utils/TimingWheel.h>
#include <trantor/utils/Utilities.h>

export module mcpplibs.mwrap.trantor;

export import mcpplibs.mwrap.trantor.macros;

export namespace trantor {
// types
using ::trantor::Acceptor;
using ::trantor::AsyncFileLogger;
using ::trantor::AsyncStream;
using ::trantor::AsyncStreamPtr;
using ::trantor::BucketQueue;
using ::trantor::Certificate;
using ::trantor::CertificatePtr;
using ::trantor::Channel;
using ::trantor::ChannelList;
using ::trantor::CloseCallback;
using ::trantor::ConcurrentTaskQueue;
using ::trantor::ConnectionCallback;
using ::trantor::ConnectionErrorCallback;
using ::trantor::Connector;
using ::trantor::ConnectorPtr;
using ::trantor::Date;
using ::trantor::EntryBucket;
using ::trantor::EntryPtr;
using ::trantor::EventLoop;
using ::trantor::EventLoopThread;
using ::trantor::EventLoopThreadPool;
using ::trantor::Fmt;
using ::trantor::Func;
using ::trantor::HighWaterMarkCallback;
using ::trantor::InetAddress;
using ::trantor::LogStream;
using ::trantor::Logger;
using ::trantor::MpscQueue;
using ::trantor::MsgBuffer;
using ::trantor::NonCopyable;
using ::trantor::ObjectPool;
using ::trantor::Poller;
using ::trantor::RawLogger;
using ::trantor::RecvMessageCallback;
using ::trantor::Resolver;
using ::trantor::SSLContext;
using ::trantor::SSLContextPtr;
using ::trantor::SSLError;
using ::trantor::SSLErrorCallback;
using ::trantor::SerialTaskQueue;
using ::trantor::ServerCertificate;
using ::trantor::ServerCertificateProvider;
using ::trantor::SockOptCallback;
using ::trantor::StringPtr;
using ::trantor::StringPtrQueue;
using ::trantor::TLSPolicy;
using ::trantor::TLSPolicyPtr;
using ::trantor::TaskQueue;
using ::trantor::TcpClient;
using ::trantor::TcpConnection;
using ::trantor::TcpConnectionPtr;
using ::trantor::TcpServer;
using ::trantor::TimerCallback;
using ::trantor::TimerId;
using ::trantor::TimerQueue;
using ::trantor::TimingWheel;
using ::trantor::WriteCompleteCallback;
// enumerators
using ::trantor::InvalidTimerId;
// functions
using ::trantor::hton64;
using ::trantor::newSSLContext;
using ::trantor::ntoh64;
using ::trantor::operator<<;
using ::trantor::splitString;
using ::trantor::strerror_tl;
using ::trantor::swap;
}

export namespace trantor::utils {
// types
using ::trantor::utils::Hash128;
using ::trantor::utils::Hash160;
using ::trantor::utils::Hash256;
// functions
using ::trantor::utils::blake2b;
using ::trantor::utils::fromNativePath;
using ::trantor::utils::fromUtf8;
using ::trantor::utils::fromWidePath;
using ::trantor::utils::md5;
using ::trantor::utils::secureRandomBytes;
using ::trantor::utils::sha1;
using ::trantor::utils::sha256;
using ::trantor::utils::sha3;
using ::trantor::utils::tlsBackend;
using ::trantor::utils::toHexString;
using ::trantor::utils::toNativePath;
using ::trantor::utils::toUtf8;
using ::trantor::utils::toWidePath;
}
