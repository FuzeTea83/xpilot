#include "ClientBoundPingPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundPingPacket::ClientBoundPingPacket(const uint8_t id)
    : id(id) {}

ClientBoundPingPacket::ClientBoundPingPacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<uint8_t>(buffer.remaining())) {}

ByteBuffer *ClientBoundPingPacket::write()
{
    const auto buffer = ByteBuffer::allocate(sizeof(uint8_t));
    buffer->putRelative<uint8_t>(id);
    return buffer;
}

void ClientBoundPingPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handlePingPacket(*this); }
}

PacketId ClientBoundPingPacket::getPacketId() { return ClientBoundPingPacketId; }
