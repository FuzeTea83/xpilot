#include "ClientBoundPlayerPositionSyncPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundPlayerPositionSyncPacket::ClientBoundPlayerPositionSyncPacket(const double x, const double y, const double rotation)
    : x(x),
      y(y),
      rotation(rotation) {}

ClientBoundPlayerPositionSyncPacket::ClientBoundPlayerPositionSyncPacket(ByteBuffer &buffer)
    : x(*buffer.getRelative<double>()),
      y(*buffer.getRelative<double>()),
      rotation(*buffer.getRelative<double>()) {}

void ClientBoundPlayerPositionSyncPacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative(x);
    buffer.putRelative(y);
    buffer.putRelative(rotation);
}

void ClientBoundPlayerPositionSyncPacket::handle(PacketListener &listener)
{
    const auto l = dynamic_cast<ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handlePlayerPositionSyncPacket(*this); }
}

PacketId ClientBoundPlayerPositionSyncPacket::getPacketId() { return ClientBoundPlayerPositionSyncPacketId; }

std::string_view ClientBoundPlayerPositionSyncPacket::getPacketName() const { return "ClientBoundPlayerPositionSyncPacket"; }
