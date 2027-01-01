#include "ServerBoundClientTickEndPacket.hpp"

#include "ServerPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ServerBoundClientTickEndPacket::ServerBoundClientTickEndPacket() {}

ServerBoundClientTickEndPacket::ServerBoundClientTickEndPacket(ByteBuffer &) {}

void ServerBoundClientTickEndPacket::write(ByteBuffer &) const {}

void ServerBoundClientTickEndPacket::handle(PacketListener &listener)
{
    const auto l = dynamic_cast<ServerPacketListener *>(&listener);
    if (l != nullptr) { l->handleClientTickEndPacket(*this); }
}

PacketId ServerBoundClientTickEndPacket::getPacketId() { return ServerBoundClientTickEndPacketId; }

std::string_view ServerBoundClientTickEndPacket::getPacketName() const { return "ServerBoundClientTickEndPacket"; }
