#ifndef XPILOT_CORE_CLIENT_BOUND_LOGIN_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_LOGIN_PACKET_HPP

#include "network/protocol/Packet.hpp"
#include "world/entity/Entity.hpp"

struct ClientBoundLoginPacket : Packet
{
    const EntityId id;

    explicit ClientBoundLoginPacket(EntityId id);

    explicit ClientBoundLoginPacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(PacketListener &listener) override;

    PacketId getPacketId() override;

    std::string_view getPacketName() const override;
};


#endif //XPILOT_CORE_CLIENT_BOUND_LOGIN_PACKET_HPP
