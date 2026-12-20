#include "ClientBoundRemoveGameObjectPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundRemoveGameObjectPacket::ClientBoundRemoveGameObjectPacket(const GameObjectId id)
    : id(id) {}

ClientBoundRemoveGameObjectPacket::ClientBoundRemoveGameObjectPacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<GameObjectId>()) {}

ByteBuffer *ClientBoundRemoveGameObjectPacket::write()
{
    const auto buffer = ByteBuffer::allocate(sizeof(GameObjectId));
    buffer->putRelative<GameObjectId>(id);
    return buffer;
}

void ClientBoundRemoveGameObjectPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleRemoveGameObjectPacket(*this); }
}

PacketId ClientBoundRemoveGameObjectPacket::getPacketId() { return ClientBoundRemoveGameObjectPacketId; }
