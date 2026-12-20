#ifndef XPILOT_CORE_CLIENT_PACKET_LISTENER_HPP
#define XPILOT_CORE_CLIENT_PACKET_LISTENER_HPP

#include "ClientBoundAddGameObjectPacket.hpp"
#include "ClientBoundCorrectPlayerPositionPacket.hpp"
#include "ClientBoundPingPacket.hpp"
#include "ClientBoundPlayerMovePacket.hpp"
#include "ClientBoundRemoveGameObjectPacket.hpp"
#include "ClientBoundWorldSeedPacket.hpp"
#include "network/PacketListener.hpp"

struct ClientPacketListener : PacketListener
{
    virtual void handleAddGameObjectPacket(const ClientBoundAddGameObjectPacket &packet) const = 0;

    virtual void handleCorrectPlayerPositionPacket(const ClientBoundCorrectPlayerPositionPacket &packet) const = 0;

    virtual void handlePingPacket(const ClientBoundPingPacket &packet) const = 0;

    virtual void handlePlayerMovePacket(const ClientBoundPlayerMovePacket &packet) const = 0;

    virtual void handleRemoveGameObjectPacket(const ClientBoundRemoveGameObjectPacket &packet) const = 0;

    virtual void handleWorldSeedPacket(const ClientBoundWorldSeedPacket &packet) const = 0;
};

#endif //XPILOT_CORE_CLIENT_PACKET_LISTENER_HPP
