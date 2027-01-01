#include "ClientBoundLoginPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundLoginPacket::ClientBoundLoginPacket(const EntityId id)
    : id(id) {}

ClientBoundLoginPacket::ClientBoundLoginPacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<EntityId>()) {}

void ClientBoundLoginPacket::write(ByteBuffer &buffer) const { buffer.putRelative<EntityId>(id); }

void ClientBoundLoginPacket::handle(PacketListener &listener)
{
    const auto l = dynamic_cast<ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleLoginPacket(*this); }
}

PacketId ClientBoundLoginPacket::getPacketId() { return ClientBoundLoginPacketId; }

std::string_view ClientBoundLoginPacket::getPacketName() const { return "ClientBoundLoginPacket"; }
