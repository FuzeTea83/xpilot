#ifndef XPILOT_CORE_CLIENT_BOUND_WORLD_GENERATOR_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_WORLD_GENERATOR_PACKET_HPP

#include "network/protocol/Packet.hpp"

struct ClientBoundWorldSeedPacket : Packet
{
    const long seed;

    explicit ClientBoundWorldSeedPacket(long seed);

    explicit ClientBoundWorldSeedPacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(PacketListener &listener) override;

    PacketId getPacketId() override;

    std::string_view getPacketName() const override;
};

#endif //XPILOT_CORE_CLIENT_BOUND_WORLD_GENERATOR_PACKET_HPP
