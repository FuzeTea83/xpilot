#ifndef XPILOT_CORE_CLIENT_BOUND_ADD_ENTITY_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_ADD_ENTITY_PACKET_HPP

#include "network/protocol/Packet.hpp"
#include "world/entity/Entity.hpp"
#include "world/entity/EntityType.hpp"

struct ClientBoundAddEntityPacket : Packet
{
    const EntityId id;
    const EntityType type;
    const double x;
    const double y;
    const double rotation;

    ClientBoundAddEntityPacket(EntityId id, EntityType type, double x, double y, double rotation);

    explicit ClientBoundAddEntityPacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(const PacketListener& listener) override;

    PacketId getPacketId() override;
};

#endif //XPILOT_CORE_CLIENT_BOUND_ADD_ENTITY_PACKET_HPP
