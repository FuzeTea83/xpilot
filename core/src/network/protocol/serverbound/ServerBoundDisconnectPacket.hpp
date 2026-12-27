#ifndef XPILOT_CORE_SERVER_BOUND_DISCONNECT_PACKET_HPP
#define XPILOT_CORE_SERVER_BOUND_DISCONNECT_PACKET_HPP

#include "network/protocol/Packet.hpp"

struct ServerBoundDisconnectPacket : Packet
{
    const char *disconnectReason;

    explicit ServerBoundDisconnectPacket(const char *disconnectReason);

    explicit ServerBoundDisconnectPacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(const PacketListener &listener) override;

    PacketId getPacketId() override;
};


#endif //XPILOT_CORE_SERVER_BOUND_DISCONNECT_PACKET_HPP
