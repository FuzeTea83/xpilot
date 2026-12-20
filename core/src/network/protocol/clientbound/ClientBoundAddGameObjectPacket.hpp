#ifndef XPILOT_CORE_CLIENT_BOUND_ADD_GAME_OBJECT_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_ADD_GAME_OBJECT_PACKET_HPP

#include "network/protocol/Packet.hpp"
#include "world/object/GameObject.hpp"

struct ClientBoundAddGameObjectPacket : Packet
{
    const GameObjectId id;
    const double x;
    const double y;
    const double rotation;

    ClientBoundAddGameObjectPacket(GameObjectId id, double x, double y, double rotation);

    explicit ClientBoundAddGameObjectPacket(ByteBuffer &buffer);

    ByteBuffer* write() override;

    void handle(const PacketListener& listener) override;

    PacketId getPacketId() override;
};

#endif //XPILOT_CORE_CLIENT_BOUND_ADD_GAME_OBJECT_PACKET_HPP
