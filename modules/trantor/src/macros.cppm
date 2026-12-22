// mcpplibs.mwrap.trantor.macros — the constants of trantor's headers, under their original names in
// mcpplibs::mwrap::trantor::macros (a named module cannot export a macro).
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

namespace mwrap_trantor_capture {
inline constexpr auto value_TIMING_BUCKET_NUM_PER_WHEEL = (TIMING_BUCKET_NUM_PER_WHEEL);
inline constexpr auto value_TIMING_TICK_INTERVAL = (TIMING_TICK_INTERVAL);
inline constexpr auto value_TRANTOR_BUFFER_DEFAULT_LENGTH = (TRANTOR_BUFFER_DEFAULT_LENGTH);
}  // namespace mwrap_trantor_capture

#undef TIMING_BUCKET_NUM_PER_WHEEL
#undef TIMING_TICK_INTERVAL
#undef TRANTOR_BUFFER_DEFAULT_LENGTH

export module mcpplibs.mwrap.trantor.macros;

export namespace mcpplibs::mwrap::trantor::macros {
inline constexpr auto TIMING_BUCKET_NUM_PER_WHEEL = mwrap_trantor_capture::value_TIMING_BUCKET_NUM_PER_WHEEL;
inline constexpr auto TIMING_TICK_INTERVAL = mwrap_trantor_capture::value_TIMING_TICK_INTERVAL;
inline constexpr auto TRANTOR_BUFFER_DEFAULT_LENGTH = mwrap_trantor_capture::value_TRANTOR_BUFFER_DEFAULT_LENGTH;
}  // namespace mcpplibs::mwrap::trantor::macros
