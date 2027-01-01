#include "ClientBoundDisconnectPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundDisconnectPacket::ClientBoundDisconnectPacket(const char *disconnectReason)
    : disconnectReason(disconnectReason) {}

ClientBoundDisconnectPacket::ClientBoundDisconnectPacket(ByteBuffer &buffer)
    : disconnectReason(buffer.getRelative<char>(buffer.remaining())) {}

void ClientBoundDisconnectPacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative<char>(disconnectReason, strlen(disconnectReason) + 1);
}

void ClientBoundDisconnectPacket::handle(PacketListener &listener)
{
    const auto l = dynamic_cast<ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleDisconnectPacket(*this); }
}

PacketId ClientBoundDisconnectPacket::getPacketId() { return ClientBoundDisconnectPacketId; }

std::string_view ClientBoundDisconnectPacket::getPacketName() const { return "ClientBoundDisconnectPacket"; }
