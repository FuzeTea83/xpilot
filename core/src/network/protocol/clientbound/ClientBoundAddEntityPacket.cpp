#include "ClientBoundAddEntityPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundAddEntityPacket::ClientBoundAddEntityPacket(const EntityId id, const EntityType type, const double x,
                                                       const double y, const double rotation,
                                                       const std::optional<EntityId> ownerId)
    : id(id),
      type(type),
      x(x),
      y(y),
      rotation(rotation),
      ownerId(ownerId) {}

ClientBoundAddEntityPacket::ClientBoundAddEntityPacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<EntityId>()),
      type(*buffer.getRelative<EntityType>()),
      x(*buffer.getRelative<double>()),
      y(*buffer.getRelative<double>()),
      rotation(*buffer.getRelative<double>()),
      ownerId(buffer.hasRemaining<EntityId>() ? std::optional(*buffer.getRelative<EntityId>()) : std::nullopt) {}

void ClientBoundAddEntityPacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative<EntityId>(id);
    buffer.putRelative<EntityType>(type);
    buffer.putRelative<double>(x);
    buffer.putRelative<double>(y);
    buffer.putRelative<double>(rotation);
    if (ownerId.has_value()) { buffer.putRelative<EntityId>(ownerId.value()); }
}

void ClientBoundAddEntityPacket::handle(PacketListener &listener)
{
    const auto l = dynamic_cast<ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleAddEntityPacket(*this); }
}

PacketId ClientBoundAddEntityPacket::getPacketId() { return ClientBoundAddEntityPacketId; }

std::string_view ClientBoundAddEntityPacket::getPacketName() const { return "ClientBoundAddEntityPacket"; }
