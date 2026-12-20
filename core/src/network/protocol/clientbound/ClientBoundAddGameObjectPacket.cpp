#include "ClientBoundAddGameObjectPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundAddGameObjectPacket::ClientBoundAddGameObjectPacket(const GameObjectId id, const double x, const double y,
                                                               const double rotation)
    : id(id),
      x(x),
      y(y),
      rotation(rotation) {}

ClientBoundAddGameObjectPacket::ClientBoundAddGameObjectPacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<GameObjectId>()),
      x(*buffer.getRelative<double>()),
      y(*buffer.getRelative<double>()),
      rotation(*buffer.getRelative<double>()) {}

ByteBuffer *ClientBoundAddGameObjectPacket::write()
{
    const auto buffer = ByteBuffer::allocate(sizeof(GameObjectId) + sizeof(double) * 3);
    buffer->putRelative<GameObjectId>(id);
    buffer->putRelative<double>(x);
    buffer->putRelative<double>(y);
    buffer->putRelative<double>(rotation);
    return buffer;
}

void ClientBoundAddGameObjectPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleAddGameObjectPacket(*this); }
}

PacketId ClientBoundAddGameObjectPacket::getPacketId() { return ClientBoundAddGameObjectPacketId; }
