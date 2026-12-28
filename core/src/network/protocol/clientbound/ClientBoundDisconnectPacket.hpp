#ifndef XPILOT_CORE_CLIENT_BOUND_DISCONNECT_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_DISCONNECT_PACKET_HPP

#include "network/protocol/Packet.hpp"

struct ClientBoundDisconnectPacket : Packet
{
    const char *disconnectReason;

    explicit ClientBoundDisconnectPacket(const char *disconnectReason);

    explicit ClientBoundDisconnectPacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(const PacketListener &listener) override;

    PacketId getPacketId() override;
};


#endif //XPILOT_CORE_CLIENT_BOUND_DISCONNECT_PACKET_HPP
