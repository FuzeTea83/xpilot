#include "ClientBoundAddEntityPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundAddEntityPacket::ClientBoundAddEntityPacket(const EntityId id, const EntityType type, const double x,
                                                       const double y, const double rotation)
    : id(id),
      type(type),
      x(x),
      y(y),
      rotation(rotation) {}

ClientBoundAddEntityPacket::ClientBoundAddEntityPacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<EntityId>()),
      type(*buffer.getRelative<EntityType>()),
      x(*buffer.getRelative<double>()),
      y(*buffer.getRelative<double>()),
      rotation(*buffer.getRelative<double>()) {}

void ClientBoundAddEntityPacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative<EntityId>(id);
    buffer.putRelative<EntityType>(type);
    buffer.putRelative<double>(x);
    buffer.putRelative<double>(y);
    buffer.putRelative<double>(rotation);
}

void ClientBoundAddEntityPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleAddEntityPacket(*this); }
}

PacketId ClientBoundAddEntityPacket::getPacketId() { return ClientBoundAddEntityPacketId; }
