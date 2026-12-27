#include "ServerBoundClientTickEndPacket.hpp"

#include "ServerPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ServerBoundClientTickEndPacket::ServerBoundClientTickEndPacket() {}

ServerBoundClientTickEndPacket::ServerBoundClientTickEndPacket(ByteBuffer &) {}

void ServerBoundClientTickEndPacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative<char>(0);
}

void ServerBoundClientTickEndPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ServerPacketListener *>(&listener);
    if (l != nullptr) { l->handleClientTickEndPacket(*this); }
}

PacketId ServerBoundClientTickEndPacket::getPacketId() { return ServerBoundClientTickEndPacketId; }
