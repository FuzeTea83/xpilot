#ifndef XPILOT_CLIENT_CLIENT_PACKET_LISTENER_IMPL_HPP
#define XPILOT_CLIENT_CLIENT_PACKET_LISTENER_IMPL_HPP

#include <optional>

#include "network/Connection.hpp"
#include "network/protocol/clientbound/ClientPacketListener.hpp"

class XPilotClient;
class ClientPlayer;

class ClientPacketListenerImpl : public ClientPacketListener
{
    XPilotClient &_client;
    Connection &_connection;
    ClientPlayer *_player = nullptr;
    std::optional<EntityId> _playerId;

public:
    ClientPacketListenerImpl(XPilotClient &client, Connection &connection);

    void tick() const;

    void onDisconnect(const std::string &reason) override;

    void handleAddEntityPacket(const ClientBoundAddEntityPacket &packet) override;

    void handleDisconnectPacket(const ClientBoundDisconnectPacket &packet) override;

    void handleLoginPacket(const ClientBoundLoginPacket &packet) override;

    void handlePingPacket(const ClientBoundPingPacket &packet) override;

    void handlePlayerMovePacket(const ClientBoundPlayerMovePacket &packet) override;

    void handlePlayerPositionSyncPacket(const ClientBoundPlayerPositionSyncPacket &packet) override;

    void handleRemoveEntityPacket(const ClientBoundRemoveEntityPacket &packet) override;

    void handleWorldSeedPacket(const ClientBoundWorldSeedPacket &packet) override;

    void send(Packet &packet, bool flush = true) const;

    void send(Packet &packet, const std::function<void()> &callback) const;
};

#endif //XPILOT_CLIENT_CLIENT_PACKET_LISTENER_IMPL_HPP
