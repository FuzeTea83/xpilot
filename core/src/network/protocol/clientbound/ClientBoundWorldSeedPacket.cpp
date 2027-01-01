#include "ClientBoundWorldSeedPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundWorldSeedPacket::ClientBoundWorldSeedPacket(const long seed)
    : seed(seed) {}

ClientBoundWorldSeedPacket::ClientBoundWorldSeedPacket(ByteBuffer &buffer)
    : seed(*buffer.getRelative<long>()) {}

void ClientBoundWorldSeedPacket::write(ByteBuffer &buffer) const { buffer.putRelative<long>(seed); }

void ClientBoundWorldSeedPacket::handle(PacketListener &listener)
{
    const auto l = dynamic_cast<ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleWorldSeedPacket(*this); }
}

PacketId ClientBoundWorldSeedPacket::getPacketId() { return ClientBoundWorldSeedPacketId; }

std::string_view ClientBoundWorldSeedPacket::getPacketName() const { return "ClientBoundWorldSeedPacket"; }
