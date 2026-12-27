#include "ServerBoundPlayerShootPacket.hpp"

#include "ServerPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ServerBoundPlayerShootPacket::ServerBoundPlayerShootPacket() {}

ServerBoundPlayerShootPacket::ServerBoundPlayerShootPacket(ByteBuffer &) {}

void ServerBoundPlayerShootPacket::write(ByteBuffer &) const {}

void ServerBoundPlayerShootPacket::handle(const PacketListener &listener) {
    const auto l = dynamic_cast<const ServerPacketListener *>(&listener);
    if (l != nullptr) { l->handlePlayerShootPacket(*this); }
}

PacketId ServerBoundPlayerShootPacket::getPacketId() {
    return ServerBoundPlayerShootPacketId;
}
