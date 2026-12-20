#ifndef XPILOT_CORE_CONNECTION_HPP
#define XPILOT_CORE_CONNECTION_HPP

#include <algorithm>

#include "ByteBuffer.hpp"
#include "Socket.hpp"
#include "protocol/Packet.hpp"
#include "protocol/PacketFlow.hpp"

class Connection
{
    Socket &_socket;
    PacketListener &_listener;
    PacketFlow _flow;
    ByteBuffer *_buffer;

    static ByteBuffer *encode(Packet &packet);

    static Packet *decode(ByteBuffer *buffer);

public:
    explicit Connection(Socket &socket, PacketListener &listener, PacketFlow flow,
                        ByteBuffer *buffer = ByteBuffer::allocate(4096));

    ~Connection() = default;

    Connection(Connection &) = delete;

    Connection &operator=(Connection &) = delete;

    Connection(Connection &&other) noexcept;

    Connection &operator=(Connection &&other) noexcept;

    void send(Packet &packet) const;

    void receive() const;
};


#endif //XPILOT_CORE_CONNECTION_HPP
