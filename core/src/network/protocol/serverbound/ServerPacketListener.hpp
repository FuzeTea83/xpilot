#ifndef XPILOT_CORE_SERVER_PACKET_LISTENER_HPP
#define XPILOT_CORE_SERVER_PACKET_LISTENER_HPP

#include "ServerBoundClientTickEndPacket.hpp"
#include "../clientbound/ClientBoundDisconnectPacket.hpp"
#include "ServerBoundPlayerMovePacket.hpp"
#include "ServerBoundPlayerShootPacket.hpp"
#include "ServerBoundPongPacket.hpp"
#include "network/PacketListener.hpp"

struct ServerPacketListener : PacketListener
{
    virtual void handleClientTickEndPacket(const ServerBoundClientTickEndPacket &packet) = 0;

    virtual void handlePlayerMovePacket(const ServerBoundPlayerMovePacket &packet) = 0;

    virtual void handlePlayerShootPacket(const ServerBoundPlayerShootPacket &packet) = 0;

    virtual void handlePongPacket(const ServerBoundPongPacket &packet) = 0;


};

#endif //XPILOT_CORE_SERVER_PACKET_LISTENER_HPP
