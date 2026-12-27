#include "ServerBoundDisconnectPacket.hpp"

#include "ServerPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ServerBoundDisconnectPacket::ServerBoundDisconnectPacket(const char *disconnectReason) : disconnectReason(
    disconnectReason) {}

ServerBoundDisconnectPacket::ServerBoundDisconnectPacket(ByteBuffer &buffer) : disconnectReason(
    buffer.getRelative<char>(buffer.remaining())) {}

void ServerBoundDisconnectPacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative<char>(disconnectReason, strlen(disconnectReason) + 1);
}

void ServerBoundDisconnectPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ServerPacketListener *>(&listener);
    if (l != nullptr) { l->handleDisconnectPacket(*this); }
}

PacketId ServerBoundDisconnectPacket::getPacketId() { return ServerBoundDisconnectPacketId; }
