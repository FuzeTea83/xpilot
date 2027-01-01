#ifndef XPILOT_CORE_CLIENT_BOUND_ADD_ENTITY_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_ADD_ENTITY_PACKET_HPP

#include <optional>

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
    const std::optional<EntityId> ownerId;

    ClientBoundAddEntityPacket(EntityId id, EntityType type, double x, double y, double rotation,
                               std::optional<EntityId> ownerId = std::nullopt);

    explicit ClientBoundAddEntityPacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(PacketListener &listener) override;

    PacketId getPacketId() override;

    std::string_view getPacketName() const override;
};

#endif //XPILOT_CORE_CLIENT_BOUND_ADD_ENTITY_PACKET_HPP
