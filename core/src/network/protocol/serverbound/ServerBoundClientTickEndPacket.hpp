#ifndef XPILOT_SERVER_SERVER_BOUND_CLIENT_TICK_END_PACKET_HPP
#define XPILOT_SERVER_SERVER_BOUND_CLIENT_TICK_END_PACKET_HPP

#include "network/protocol/Packet.hpp"

struct ServerBoundClientTickEndPacket : Packet
{
    explicit ServerBoundClientTickEndPacket();

    explicit ServerBoundClientTickEndPacket(ByteBuffer &);

    void write(ByteBuffer &) const override;

    void handle(PacketListener &listener) override;

    PacketId getPacketId() override;

    std::string_view getPacketName() const override;
};

#endif //XPILOT_SERVER_SERVER_BOUND_CLIENT_TICK_END_PACKET_HPP
