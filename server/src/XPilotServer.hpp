#ifndef XPILOT_SERVER_XPILOT_SERVER_HPP
#define XPILOT_SERVER_XPILOT_SERVER_HPP

#include "PlayerList.hpp"
#include "network/PacketProcessor.hpp"
#include "network/ServerConnectionListener.hpp"
#include "world/ServerWorld.hpp"

class XPilotServer
{
    constexpr static uint16_t DEFAULT_PORT = 5000;
    constexpr static uint8_t MAX_CONNECTIONS = 20;
    uint16_t _port;
    long _seed;
    std::atomic<bool> _running{false};
    std::thread::id _serverThreadId;

    std::unique_ptr<PlayerList> _playerList;
    std::unique_ptr<ServerConnectionListener> _connectionListener;
    std::unique_ptr<ServerWorld> _world;
    std::unique_ptr<PacketProcessor> _packetProcessor;

public:
    explicit XPilotServer(uint16_t port = DEFAULT_PORT, long seed = 500);

    void runServer();

    void stop();

    PlayerList &getPlayerList() const { return *_playerList; }

    PacketProcessor &getPacketProcessor() const { return *_packetProcessor; }

    ServerWorld &getWorld() const;

    bool isRunning() const;

private:
    void initServer();

    void tick() const;

    void run();
};


#endif //XPILOT_SERVER_XPILOT_SERVER_HPP
