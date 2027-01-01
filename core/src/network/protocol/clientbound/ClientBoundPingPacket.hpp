#ifndef XPILOT_CORE_CLIENT_BOUND_PING_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_PING_PACKET_HPP

#include "network/protocol/Packet.hpp"

struct ClientBoundPingPacket : Packet
{
    const uint8_t id;

    explicit ClientBoundPingPacket(uint8_t id);

    explicit ClientBoundPingPacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(PacketListener& listener) override;

    PacketId getPacketId() override;

    std::string_view getPacketName() const override;
};

#endif //XPILOT_CORE_CLIENT_BOUND_PING_PACKET_HPP
