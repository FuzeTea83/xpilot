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

    void handle(PacketListener &listener) override;

    PacketId getPacketId() override;

    std::string_view getPacketName() const override;
};

#endif //XPILOT_CORE_SERVER_BOUND_PLAYER_MOVE_PACKET_HPP
