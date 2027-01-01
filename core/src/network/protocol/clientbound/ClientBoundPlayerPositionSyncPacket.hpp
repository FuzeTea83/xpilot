#ifndef XPILOT_CORE_CLIENT_BOUND_PLAYER_POSITION_SYNC_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_PLAYER_POSITION_SYNC_PACKET_HPP

#include "network/protocol/Packet.hpp"

struct ClientBoundPlayerPositionSyncPacket : Packet
{
    const double x;
    const double y;
    const double rotation;

    explicit ClientBoundPlayerPositionSyncPacket(double x, double y, double rotation);

    explicit ClientBoundPlayerPositionSyncPacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(PacketListener &listener) override;

    PacketId getPacketId() override;

    std::string_view getPacketName() const override;
};

#endif //XPILOT_CORE_CLIENT_BOUND_PLAYER_POSITION_SYNC_PACKET_HPP
