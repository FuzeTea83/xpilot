#include "ClientBoundAddEntityPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundAddEntityPacket::ClientBoundAddEntityPacket(const EntityId id, const double x, const double y,
                                                               const double rotation)
    : id(id),
      x(x),
      y(y),
      rotation(rotation) {}

ClientBoundAddEntityPacket::ClientBoundAddEntityPacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<EntityId>()),
      x(*buffer.getRelative<double>()),
      y(*buffer.getRelative<double>()),
      rotation(*buffer.getRelative<double>()) {}

ByteBuffer *ClientBoundAddEntityPacket::write()
{
    const auto buffer = ByteBuffer::allocate(sizeof(EntityId) + sizeof(double) * 3);
    buffer->putRelative<EntityId>(id);
    buffer->putRelative<double>(x);
    buffer->putRelative<double>(y);
    buffer->putRelative<double>(rotation);
    return buffer;
}

void ClientBoundAddEntityPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleAddEntityPacket(*this); }
}

PacketId ClientBoundAddEntityPacket::getPacketId() { return ClientBoundAddEntityPacketId; }
