#ifndef XPILOT_SERVER_XPILOT_SERVER_HPP
#define XPILOT_SERVER_XPILOT_SERVER_HPP

#include "PlayerList.hpp"
#include "network/PacketProcessor.hpp"
#include "network/ServerConnectionListener.hpp"


class XPilotServer
{
    constexpr static uint8_t TICK_RATE = 20;
    constexpr static uint16_t DEFAULT_PORT = 5000;
    constexpr static uint8_t MAX_CONNECTIONS = 20;
    uint16_t _port;
    long _seed;

    std::unique_ptr<ServerWorld> _world;
    std::unique_ptr<PlayerList> _playerList;
    std::unique_ptr<PacketProcessor> _packetProcessor;
    std::unique_ptr<ServerConnectionListener> _connectionListener;
    bool _running;
    std::thread _serverThread;

public:
    explicit XPilotServer(const uint16_t port = DEFAULT_PORT, const long seed = 500);

    void runServer();

    void stop();

    PlayerList &getPlayerList() const { return *_playerList; }

    PacketProcessor &getPacketProcessor() const { return *_packetProcessor; }

    ServerWorld &getWorld() const { return *_world; }

private:
    void initServer();

    void tickServer() const;
};


#endif //XPILOT_SERVER_XPILOT_SERVER_HPP
