#include "ServerBoundPongPacket.hpp"

#include "ServerPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ServerBoundPongPacket::ServerBoundPongPacket(const uint8_t id)
    : id(id) {}

ServerBoundPongPacket::ServerBoundPongPacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<uint8_t>(buffer.remaining())) {}

void ServerBoundPongPacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative<uint8_t>(id);
}

void ServerBoundPongPacket::handle(PacketListener &listener)
{
    const auto l = dynamic_cast<ServerPacketListener *>(&listener);
    if (l != nullptr) { l->handlePongPacket(*this); }
}

PacketId ServerBoundPongPacket::getPacketId() { return ServerBoundPongPacketId; }

std::string_view ServerBoundPongPacket::getPacketName() const { return "ServerBoundPongPacket"; }
