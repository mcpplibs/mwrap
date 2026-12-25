#include <mwrap/trantor/macros.hpp>

import std;
import mcpplibs.mwrap.trantor;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest echo{"a TcpClient gets back what it sends through a TcpServer", tag{"api"}, [] {
    trantor::EventLoop loop;
    trantor::TcpServer server(&loop, trantor::InetAddress("127.0.0.1", 0), "echo");
    server.setConnectionCallback([](const trantor::TcpConnectionPtr&) {});
    server.setRecvMessageCallback([](const trantor::TcpConnectionPtr& connection, trantor::MsgBuffer* buffer) {
        connection->send(buffer->read(buffer->readableBytes()));
    });
    server.start();
    // Port 0 reads the address back from the socket. An IPv4 one stays IPv4, or macOS refuses the connect below.
    expect(!server.address().isIpV6());

    std::string received;
    const std::string sent = "hello trantor";
    auto client = std::make_shared<trantor::TcpClient>(&loop, server.address(), "client");
    client->setConnectionCallback([&](const trantor::TcpConnectionPtr& connection) {
        if (connection->connected()) connection->send(sent);
    });
    client->setMessageCallback([&](const trantor::TcpConnectionPtr&, trantor::MsgBuffer* buffer) {
        received += buffer->read(buffer->readableBytes());
        if (received.size() >= sent.size()) loop.quit();
    });
    client->connect();
    loop.runAfter(10.0, [&] { loop.quit(); });
    loop.loop();

    expect(received == sent) << received;
}};

UTest timers{"timers fire in the order of their delays", tag{"api"}, [] {
    trantor::EventLoop loop;
    std::vector<int> fired;
    loop.runAfter(0.05, [&] {
        fired.push_back(2);
        loop.quit();
    });
    loop.runAfter(0.01, [&] { fired.push_back(1); });
    loop.loop();
    expect(fired == std::vector<int>{1, 2});
}};

UTest logging{"the logging macros write through the module's Logger", tag{"macros"}, [] {
    static std::string written;
    written.clear();
    trantor::Logger::setOutputFunction([](const char* message, const std::uint64_t length) { written.append(message, length); },
                                       [] {});
    trantor::Logger::setLogLevel(trantor::Logger::kInfo);
    LOG_INFO << "answer " << 42;
    LOG_DEBUG << "below the level";
    LOG_WARN_IF(false) << "not this one";
    expect(written.find("answer 42") != std::string::npos) << written;
    expect(written.find("below the level") == std::string::npos);
    expect(written.find("not this one") == std::string::npos);
}};

UTest digests{"digests, buffers and the built-in TLS answer", tag{"api"}, [] {
    const auto hash = trantor::utils::sha256(std::string("abc"));
    std::string hex = trantor::utils::toHexString(hash);
    std::ranges::transform(hex, hex.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    expect(hex == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") << hex;

    trantor::MsgBuffer buffer;
    buffer.appendInt32(7);
    buffer.append(std::string("tail"));
    expect(buffer.readInt32() == 7u);
    expect(buffer.read(buffer.readableBytes()) == "tail");

    expect(trantor::utils::tlsBackend() == "None") << trantor::utils::tlsBackend();
}};
