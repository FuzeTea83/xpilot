#include "ServerBoundPlayerMovePacket.hpp"

#include "ServerPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ServerBoundPlayerMovePacket::ServerBoundPlayerMovePacket(const double x, const double y, const double rotation)
    : x(x),
      y(y),
      rotation(rotation) {}

ServerBoundPlayerMovePacket::ServerBoundPlayerMovePacket(ByteBuffer &buffer)
    : x(*buffer.getRelative<double>()),
      y(*buffer.getRelative<double>()),
      rotation(*buffer.getRelative<double>()) {}

ByteBuffer *ServerBoundPlayerMovePacket::write()
{
    const auto buffer = ByteBuffer::allocate(sizeof(double) * 3);
    buffer->putRelative<double>(x);
    buffer->putRelative<double>(y);
    buffer->putRelative<double>(rotation);
    return buffer;
}

void ServerBoundPlayerMovePacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ServerPacketListener *>(&listener);
    if (l != nullptr) { l->handlePlayerMovePacket(*this); }
}

PacketId ServerBoundPlayerMovePacket::getPacketId() { return ServerBoundPlayerMovePacketId; }
