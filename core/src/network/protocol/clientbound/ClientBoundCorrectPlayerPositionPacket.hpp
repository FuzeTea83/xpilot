#ifndef XPILOT_CORE_CLIENT_BOUND_CORRECT_PLAYER_POSITION_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_CORRECT_PLAYER_POSITION_PACKET_HPP

#include "network/protocol/Packet.hpp"

struct ClientBoundCorrectPlayerPositionPacket : Packet
{
    const double x;
    const double y;

    explicit ClientBoundCorrectPlayerPositionPacket(double x, double y);

    explicit ClientBoundCorrectPlayerPositionPacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(const PacketListener &listener) override;

    PacketId getPacketId() override;
};

#endif //XPILOT_CORE_CLIENT_BOUND_CORRECT_PLAYER_POSITION_PACKET_HPP
