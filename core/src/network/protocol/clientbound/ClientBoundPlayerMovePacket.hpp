#ifndef XPILOT_CORE_CLIENT_BOUND_PLAYER_MOVE_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_PLAYER_MOVE_PACKET_HPP

#include "network/protocol/Packet.hpp"
#include "world/object/GameObject.hpp"

struct ClientBoundPlayerMovePacket : Packet
{
    const GameObjectId id;
    const double x;
    const double y;
    const double rotation;

    explicit ClientBoundPlayerMovePacket(GameObjectId id, double x, double y, double rotation);

    explicit ClientBoundPlayerMovePacket(ByteBuffer &buffer);

    ByteBuffer *write() override;

    void handle(const PacketListener &listener) override;

    PacketId getPacketId() override;
};

#endif //XPILOT_CORE_CLIENT_BOUND_PLAYER_MOVE_PACKET_HPP
