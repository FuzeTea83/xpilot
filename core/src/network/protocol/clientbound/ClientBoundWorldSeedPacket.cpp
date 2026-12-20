#include "ClientBoundWorldSeedPacket.hpp"

#include "ClientPacketListener.hpp"
#include "network/protocol/PacketRegistry.h"

ClientBoundWorldSeedPacket::ClientBoundWorldSeedPacket(const long seed)
    : seed(seed) {}

ClientBoundWorldSeedPacket::ClientBoundWorldSeedPacket(ByteBuffer &buffer)
    : seed(*buffer.getRelative<long>()) {}

ByteBuffer *ClientBoundWorldSeedPacket::write()
{
    const auto buffer = ByteBuffer::allocate(sizeof(long));
    buffer->putRelative<long>(seed);
    return buffer;
}

void ClientBoundWorldSeedPacket::handle(const PacketListener &listener)
{
    const auto l = dynamic_cast<const ClientPacketListener *>(&listener);
    if (l != nullptr) { l->handleWorldSeedPacket(*this); }
}

PacketId ClientBoundWorldSeedPacket::getPacketId() { return ClientBoundWorldSeedPacketId; }
