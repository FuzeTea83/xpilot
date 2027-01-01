#ifndef XPILOT_SERVER_SERVER_PACKET_LISTENER_IMPL_HPP
#define XPILOT_SERVER_SERVER_PACKET_LISTENER_IMPL_HPP

#include "XPilotServer.hpp"
#include "network/protocol/serverbound/ServerPacketListener.hpp"
#include "world/ServerPlayer.hpp"

class ServerPacketListenerImpl : public ServerPacketListener
{
    constexpr static uint16_t TIMEOUT_TICKS = 30 * XPilot::TICK_RATE; // 30 seconds timeout

    XPilotServer &_server;
    Connection &_connection;
    ServerPlayer &_player;
    bool _receivedMovePacket = false;
    uint16_t _ticksSinceLastClientTickPacket = 0;

public:
    explicit ServerPacketListenerImpl(XPilotServer &server, Connection &connection, ServerPlayer &player);

    ~ServerPacketListenerImpl() override;

    void onDisconnect(const std::string &reason) override;

    void handleClientTickEndPacket(const ServerBoundClientTickEndPacket &packet) override;

    void handlePlayerMovePacket(const ServerBoundPlayerMovePacket &packet) override;

    void handlePlayerShootPacket(const ServerBoundPlayerShootPacket &packet) override;

    void handlePongPacket(const ServerBoundPongPacket &packet) override;

    void send(Packet &packet, bool flush = true) const;

    void send(Packet &packet, const std::function<void()> &callback) const;

    void tick();

    void disconnect(const std::string &reason) const;
};

#endif //XPILOT_SERVER_SERVER_PACKET_LISTENER_IMPL_HPP
