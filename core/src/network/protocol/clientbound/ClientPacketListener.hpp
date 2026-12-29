#ifndef XPILOT_CORE_CLIENT_PACKET_LISTENER_HPP
#define XPILOT_CORE_CLIENT_PACKET_LISTENER_HPP

#include "ClientBoundAddEntityPacket.hpp"
#include "ClientBoundCorrectPlayerPositionPacket.hpp"
#include "ClientBoundDisconnectPacket.hpp"
#include "ClientBoundLoginPacket.hpp"
#include "ClientBoundPingPacket.hpp"
#include "ClientBoundPlayerMovePacket.hpp"
#include "ClientBoundRemoveEntityPacket.hpp"
#include "ClientBoundWorldSeedPacket.hpp"
#include "network/PacketListener.hpp"

struct ClientPacketListener : PacketListener
{
    virtual void handleAddEntityPacket(const ClientBoundAddEntityPacket &packet) = 0;

    virtual void handleCorrectPlayerPositionPacket(const ClientBoundCorrectPlayerPositionPacket &packet) = 0;

    virtual void handleDisconnectPacket(const ClientBoundDisconnectPacket &packet) = 0;

    virtual void handleLoginPacket(const ClientBoundLoginPacket &packet) = 0;

    virtual void handlePingPacket(const ClientBoundPingPacket &packet) = 0;

    virtual void handlePlayerMovePacket(const ClientBoundPlayerMovePacket &packet) = 0;

    virtual void handleRemoveEntityPacket(const ClientBoundRemoveEntityPacket &packet) = 0;

    virtual void handleWorldSeedPacket(const ClientBoundWorldSeedPacket &packet) = 0;
};

#endif //XPILOT_CORE_CLIENT_PACKET_LISTENER_HPP
