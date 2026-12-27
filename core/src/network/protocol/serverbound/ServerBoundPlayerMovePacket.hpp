#ifndef XPILOT_CORE_SERVER_BOUND_PLAYER_MOVE_PACKET_HPP
#define XPILOT_CORE_SERVER_BOUND_PLAYER_MOVE_PACKET_HPP

#include "network/protocol/Packet.hpp"


struct ServerBoundPlayerMovePacket : Packet
{
    const double x;
    const double y;
    const double rotation;

    explicit ServerBoundPlayerMovePacket(double x, double y, double rotation);

    explicit ServerBoundPlayerMovePacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(const PacketListener &listener) override;

    PacketId getPacketId() override;
};

#endif //XPILOT_CORE_SERVER_BOUND_PLAYER_MOVE_PACKET_HPP
