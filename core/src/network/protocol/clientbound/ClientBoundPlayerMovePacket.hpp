#ifndef XPILOT_CORE_CLIENT_BOUND_PLAYER_MOVE_PACKET_HPP
#define XPILOT_CORE_CLIENT_BOUND_PLAYER_MOVE_PACKET_HPP

#include "network/protocol/Packet.hpp"
#include "world/entity/Entity.hpp"

struct ClientBoundPlayerMovePacket : Packet
{
    const EntityId id;
    const double x;
    const double y;
    const double rotation;

    explicit ClientBoundPlayerMovePacket(EntityId id, double x, double y, double rotation);

    explicit ClientBoundPlayerMovePacket(ByteBuffer &buffer);

    void write(ByteBuffer &buffer) const override;

    void handle(PacketListener &listener) override;

    PacketId getPacketId() override;

    std::string_view getPacketName() const override;
};

#endif //XPILOT_CORE_CLIENT_BOUND_PLAYER_MOVE_PACKET_HPP
