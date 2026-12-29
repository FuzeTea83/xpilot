#include "ClientBoundCorrectPlayerPositionPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundCorrectPlayerPositionPacket::ClientBoundCorrectPlayerPositionPacket(const double x, const double y)
    : x(x),
      y(y) {}

ClientBoundCorrectPlayerPositionPacket::ClientBoundCorrectPlayerPositionPacket(ByteBuffer &buffer)
    : x(*buffer.getRelative<double>()),
      y(*buffer.getRelative<double>()) {}

void ClientBoundCorrectPlayerPositionPacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative(x);
    buffer.putRelative(y);
}

void ClientBoundCorrectPlayerPositionPacket::handle(PacketListener &listener)
{
    const auto l = dynamic_cast<ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleCorrectPlayerPositionPacket(*this); }
}

PacketId ClientBoundCorrectPlayerPositionPacket::getPacketId() { return ClientBoundCorrectPlayerPositionPacketId; }
