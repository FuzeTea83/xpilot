#include "ClientBoundPingPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundPingPacket::ClientBoundPingPacket(const uint8_t id)
    : id(id) {}

ClientBoundPingPacket::ClientBoundPingPacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<uint8_t>(buffer.remaining())) {}

void ClientBoundPingPacket::write(ByteBuffer &buffer) const { buffer.putRelative<uint8_t>(id); }

void ClientBoundPingPacket::handle(PacketListener &listener)
{
    const auto l = dynamic_cast<ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handlePingPacket(*this); }
}

PacketId ClientBoundPingPacket::getPacketId() { return ClientBoundPingPacketId; }

std::string_view ClientBoundPingPacket::getPacketName() const { return "ClientBoundPingPacket"; }
