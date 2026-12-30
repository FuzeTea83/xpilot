#ifndef XPILOT_SERVER_XPILOT_SERVER_HPP
#define XPILOT_SERVER_XPILOT_SERVER_HPP

#include "PlayerList.hpp"
#include "XPilotEngine.hpp"
#include "network/PacketProcessor.hpp"
#include "network/ServerConnectionListener.hpp"

class XPilotServer : public XPilotEngine
{
    constexpr static uint16_t DEFAULT_PORT = 5000;
    constexpr static uint8_t MAX_CONNECTIONS = 20;
    uint16_t _port;
    long _seed;

    std::unique_ptr<PlayerList> _playerList;
    std::unique_ptr<ServerConnectionListener> _connectionListener;

public:
    explicit XPilotServer(uint16_t port = DEFAULT_PORT, long seed = 500);

    void runServer();

    void stop();

    PlayerList &getPlayerList() const { return *_playerList; }

    ServerWorld &getWorld() const override { return dynamic_cast<ServerWorld &>(XPilotEngine::getWorld()); }

protected:
    void tick() const override;

    std::unique_ptr<World> createWorld() override;

private:
    void initServer();
};


#endif //XPILOT_SERVER_XPILOT_SERVER_HPP
