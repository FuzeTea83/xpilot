#include "ClientBoundPlayerMovePacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundPlayerMovePacket::ClientBoundPlayerMovePacket(const EntityId id, const double x, const double y, const double rotation)
    : id(id),
      x(x),
      y(y),
      rotation(rotation) {}

ClientBoundPlayerMovePacket::ClientBoundPlayerMovePacket(ByteBuffer &buffer)
    : id(*buffer.getRelative<EntityId>()),
      x(*buffer.getRelative<double>()),
      y(*buffer.getRelative<double>()),
      rotation(*buffer.getRelative<double>()) {}

void ClientBoundPlayerMovePacket::write(ByteBuffer &buffer) const
{
    buffer.putRelative<EntityId>(id);
    buffer.putRelative<double>(x);
    buffer.putRelative<double>(y);
    buffer.putRelative<double>(rotation);
}

void ClientBoundPlayerMovePacket::handle(PacketListener &listener)
{
    const auto l = dynamic_cast<ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handlePlayerMovePacket(*this); }
}

PacketId ClientBoundPlayerMovePacket::getPacketId() { return ClientBoundPlayerMovePacketId; }

std::string_view ClientBoundPlayerMovePacket::getPacketName() const { return "ClientBoundPlayerMovePacket"; }
