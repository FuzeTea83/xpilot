#include "ServerBoundPongPacket.hpp"

#include "ServerPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ServerBoundPongPacket::ServerBoundPongPacket(const uint8_t id)
    : id(id) {}

ServerBoundPongPacket::ServerBoundPongPacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<uint8_t>(buffer.remaining())) {}

ByteBuffer *ServerBoundPongPacket::write()
{
    const auto buffer = ByteBuffer::allocate(sizeof(uint8_t));
    buffer->putRelative<uint8_t>(id);
    return buffer;
}

void ServerBoundPongPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ServerPacketListener *>(&listener);
    if (l != nullptr) { l->handlePongPacket(*this); }
}

PacketId ServerBoundPongPacket::getPacketId() { return ServerBoundPongPacketId; }
