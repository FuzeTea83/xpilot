#include "ServerBoundClientTickEndPacket.hpp"

#include "ServerPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ServerBoundClientTickEndPacket::ServerBoundClientTickEndPacket() {}

ServerBoundClientTickEndPacket::ServerBoundClientTickEndPacket(ByteBuffer &) {}

ByteBuffer *ServerBoundClientTickEndPacket::write()
{
    const auto buffer = ByteBuffer::allocate(0);
    return buffer;
}

void ServerBoundClientTickEndPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ServerPacketListener *>(&listener);
    if (l != nullptr) { l->handleClientTickEndPacket(*this); }
}

PacketId ServerBoundClientTickEndPacket::getPacketId() { return ServerBoundClientTickEndPacketId; }
