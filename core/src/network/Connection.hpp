#ifndef XPILOT_CORE_CONNECTION_HPP
#define XPILOT_CORE_CONNECTION_HPP

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>

#include "ByteBuffer.hpp"
#include "Socket.hpp"
#include "protocol/Packet.hpp"
#include "protocol/PacketFlow.hpp"

class Connection
{
    Socket &_socket;
    PacketListener &_listener;
    PacketFlow _flow;
    ByteBuffer *_inBuffer;
    ByteBuffer *_outBuffer;
    std::thread _connectionThread;
    std::atomic<bool> _running;
    std::queue<Packet *> _packetQueue;
    mutable std::mutex _mutex;
    mutable std::condition_variable _cv;

    void encodePacket(Packet &packet) const;

    Packet *decodePacket() const;

    Packet *receive();

    void receiveLoop();

public:
    explicit Connection(Socket &socket, PacketListener &listener, PacketFlow flow,
                        ByteBuffer *inBuffer = ByteBuffer::allocate(4096),
                        ByteBuffer *outBuffer = ByteBuffer::allocate(4096));

    ~Connection();

    Connection(Connection &) = delete;

    Connection &operator=(Connection &) = delete;

    Connection(Connection &&other) noexcept;

    Connection &operator=(Connection &&other) noexcept;

    void send(Packet &packet) const;

    bool hasPacket() const;

    void handlePacket();

    bool isDisconnected() const;
};

#endif //XPILOT_CORE_CONNECTION_HPP
