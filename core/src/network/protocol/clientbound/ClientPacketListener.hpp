#ifndef XPILOT_CORE_CLIENT_PACKET_LISTENER_HPP
#define XPILOT_CORE_CLIENT_PACKET_LISTENER_HPP

#include "ClientBoundAddEntityPacket.hpp"
#include "ClientBoundCorrectPlayerPositionPacket.hpp"
#include "ClientBoundDisconnectPacket.hpp"
#include "ClientBoundPingPacket.hpp"
#include "ClientBoundPlayerMovePacket.hpp"
#include "ClientBoundRemoveEntityPacket.hpp"
#include "ClientBoundWorldSeedPacket.hpp"
#include "network/PacketListener.hpp"

struct ClientPacketListener : PacketListener
{
    virtual void handleAddEntityPacket(const ClientBoundAddEntityPacket &packet) const = 0;

    virtual void handleCorrectPlayerPositionPacket(const ClientBoundCorrectPlayerPositionPacket &packet) const = 0;

    virtual void handleDisconnectPacket(const ClientBoundDisconnectPacket &packet) const = 0;

    virtual void handlePingPacket(const ClientBoundPingPacket &packet) const = 0;

    virtual void handlePlayerMovePacket(const ClientBoundPlayerMovePacket &packet) const = 0;

    virtual void handleRemoveEntityPacket(const ClientBoundRemoveEntityPacket &packet) const = 0;

    virtual void handleWorldSeedPacket(const ClientBoundWorldSeedPacket &packet) const = 0;
};

#endif //XPILOT_CORE_CLIENT_PACKET_LISTENER_HPP
