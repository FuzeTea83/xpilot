#include "ClientBoundCorrectPlayerPositionPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundCorrectPlayerPositionPacket::ClientBoundCorrectPlayerPositionPacket(const double x, const double y)
    : x(x),
      y(y) {}

ClientBoundCorrectPlayerPositionPacket::ClientBoundCorrectPlayerPositionPacket(ByteBuffer &buffer)
    : x(*buffer.getRelative<double>()),
      y(*buffer.getRelative<double>()) {}

ByteBuffer *ClientBoundCorrectPlayerPositionPacket::write()
{
    const auto buffer = ByteBuffer::allocate(sizeof(double) * 2);
    buffer->putRelative(x);
    buffer->putRelative(y);
    return buffer;
}

void ClientBoundCorrectPlayerPositionPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleCorrectPlayerPositionPacket(*this); }
}

PacketId ClientBoundCorrectPlayerPositionPacket::getPacketId() { return ClientBoundCorrectPlayerPositionPacketId; }
