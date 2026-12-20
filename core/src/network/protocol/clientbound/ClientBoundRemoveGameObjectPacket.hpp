#ifndef XPILOT_CORE_CLIENT_BOUND_REMOVE_GAME_OBJECT_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_REMOVE_GAME_OBJECT_PACKET_HPP

#include "network/protocol/Packet.hpp"
#include "world/object/GameObject.hpp"

struct ClientBoundRemoveGameObjectPacket : Packet
{
    const GameObjectId id;

    explicit ClientBoundRemoveGameObjectPacket(GameObjectId id);

    explicit ClientBoundRemoveGameObjectPacket(ByteBuffer &buffer);

    ByteBuffer *write() override;

    void handle(const PacketListener &listener) override;

    PacketId getPacketId() override;
};


#endif //XPILOT_CORE_CLIENT_BOUND_REMOVE_GAME_OBJECT_PACKET_HPP
