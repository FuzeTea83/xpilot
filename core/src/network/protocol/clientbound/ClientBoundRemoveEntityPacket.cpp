#include "ClientBoundRemoveEntityPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundRemoveEntityPacket::ClientBoundRemoveEntityPacket(const EntityId id)
    : id(id) {}

ClientBoundRemoveEntityPacket::ClientBoundRemoveEntityPacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<EntityId>()) {}

void ClientBoundRemoveEntityPacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative<EntityId>(id);
}

void ClientBoundRemoveEntityPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleRemoveEntityPacket(*this); }
}

PacketId ClientBoundRemoveEntityPacket::getPacketId() { return ClientBoundRemoveGameObjectPacketId; }
