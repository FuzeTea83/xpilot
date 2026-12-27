#ifndef XPILOT_CORE_SERVER_BOUND_PLAYER_SHOOT_PACKET_HPP
#define XPILOT_CORE_SERVER_BOUND_PLAYER_SHOOT_PACKET_HPP

#include "network/protocol/Packet.hpp"

struct ServerBoundPlayerShootPacket : Packet
{
    explicit ServerBoundPlayerShootPacket();

    explicit ServerBoundPlayerShootPacket(ByteBuffer &);

    void write(ByteBuffer &) const override;

    void handle(const PacketListener &listener) override;

    PacketId getPacketId() override;
};


#endif //XPILOT_CORE_SERVER_BOUND_PLAYER_SHOOT_PACKET_HPP
