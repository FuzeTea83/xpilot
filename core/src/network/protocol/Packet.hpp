#ifndef XPILOT_CORE_PACKET_HPP
#define XPILOT_CORE_PACKET_HPP

#include "network/ByteBuffer.hpp"
#include "network/PacketListener.hpp"

using PacketId = uint8_t;

struct Packet
{
    virtual ~Packet() = default;

    virtual void write(ByteBuffer &buffer) const = 0;

    virtual void handle(PacketListener &listener) = 0;

    virtual PacketId getPacketId() = 0;

    virtual std::string_view getPacketName() const = 0;
};

#endif //XPILOT_CORE_PACKET_HPP
