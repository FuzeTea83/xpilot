#ifndef XPILOT_CORE_CLIENT_BOUND_REMOVE_ENTITY_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_REMOVE_ENTITY_PACKET_HPP

#include "network/protocol/Packet.hpp"
#include "world/entity/Entity.hpp"

struct ClientBoundRemoveEntityPacket : Packet
{
    const EntityId id;

    explicit ClientBoundRemoveEntityPacket(EntityId id);

    explicit ClientBoundRemoveEntityPacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(PacketListener &listener) override;

    PacketId getPacketId() override;

    std::string_view getPacketName() const override;
};

#endif //XPILOT_CORE_CLIENT_BOUND_REMOVE_ENTITY_PACKET_HPP
