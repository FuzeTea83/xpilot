#include "ClientBoundDisconnectPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundDisconnectPacket::ClientBoundDisconnectPacket(const char *disconnectReason) : disconnectReason(
    disconnectReason) {}

ClientBoundDisconnectPacket::ClientBoundDisconnectPacket(ByteBuffer &buffer) : disconnectReason(
    buffer.getRelative<char>(buffer.remaining())) {}

void ClientBoundDisconnectPacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative<char>(disconnectReason, strlen(disconnectReason) + 1);
}

void ClientBoundDisconnectPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleDisconnectPacket(*this); }
}

PacketId ClientBoundDisconnectPacket::getPacketId() { return ServerBoundDisconnectPacketId; }
