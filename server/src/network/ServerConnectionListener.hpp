#ifndef XPILOT_SERVER_CONNECTION_MANAGER_HPP
#define XPILOT_SERVER_CONNECTION_MANAGER_HPP

#include <atomic>
#include <thread>
#include <vector>

#include "network/Connection.hpp"
#include "network/Socket.hpp"

class XPilotServer;

class ServerConnectionListener
{
    XPilotServer &_server;
    Socket _socket;
    std::thread _listenerThread;
    uint16_t _port;
    std::atomic<bool> _running;
    std::vector<Connection *> _connections;
    std::queue<Connection *> _pendingConnections;
    std::mutex _connectionsMutex;

public:
    explicit ServerConnectionListener(XPilotServer &server);

    ~ServerConnectionListener();

    ServerConnectionListener(const ServerConnectionListener &) = delete;

    ServerConnectionListener &operator=(const ServerConnectionListener &) = delete;

    ServerConnectionListener(ServerConnectionListener &&) = delete;

    ServerConnectionListener &operator=(ServerConnectionListener &&) = delete;

    bool startTcpServer(uint16_t port);

    void tick();

    void stopAccepting();

    void stopTcpServer();

private:
    void acceptConnection();

    void addPendingConnections();
};


#endif //XPILOT_SERVER_CONNECTION_MANAGER_HPP
