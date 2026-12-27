#ifndef XPILOT_CORE_SERVER_BOUND_PONG_PACKET_HPP
#define XPILOT_CORE_SERVER_BOUND_PONG_PACKET_HPP

#include "network/protocol/Packet.hpp"

struct ServerBoundPongPacket : Packet
{
    const uint8_t id;

    explicit ServerBoundPongPacket(uint8_t id);

    explicit ServerBoundPongPacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(const PacketListener &listener) override;;

    PacketId getPacketId() override;
};

#endif //XPILOT_CORE_SERVER_BOUND_PONG_PACKET_HPP
