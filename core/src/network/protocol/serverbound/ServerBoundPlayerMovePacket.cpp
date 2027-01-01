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

void ServerBoundPlayerMovePacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative<double>(x);
    buffer.putRelative<double>(y);
    buffer.putRelative<double>(rotation);
}

void ServerBoundPlayerMovePacket::handle(PacketListener &listener)
{
    const auto l = dynamic_cast<ServerPacketListener *>(&listener);
    if (l != nullptr) { l->handlePlayerMovePacket(*this); }
}

PacketId ServerBoundPlayerMovePacket::getPacketId() { return ServerBoundPlayerMovePacketId; }

std::string_view ServerBoundPlayerMovePacket::getPacketName() const { return "ServerBoundPlayerMovePacket"; }
