#include "ServerConnectionListener.hpp"

#include <iostream>

#include "XPilotServer.hpp"

ServerConnectionListener::ServerConnectionListener(XPilotServer &server)
    : _server(server), _port(0), _running(false) {}

ServerConnectionListener::~ServerConnectionListener() { stopTcpServer(); }

bool ServerConnectionListener::startTcpServer(const uint16_t port)
{
    _port = port;

    if (_socket.bind(port) == -1)
    {
        std::cerr << "Failed to bind server socket" << std::endl;
        perror("bind");
        return false;
    }

    if (_socket.listen() == -1)
    {
        std::cerr << "Failed to listen on server socket" << std::endl;
        perror("listen");
        return false;
    }

    _running = true;
    _listenerThread = std::thread([this] { acceptConnection(); });
    return true;
}


void ServerConnectionListener::tick()
{
    addPendingConnections();

    for (auto it = _connections.begin(); it != _connections.end();)
    {
        const Connection *connection = *it;
        if (connection->isDisconnected())
        {
            delete connection;
            it = _connections.erase(it);
        }
        else { ++it; }
    }
}

void ServerConnectionListener::stopAccepting()
{
    _running = false;
    _socket.shutdownAndClose();
    if (_listenerThread.joinable()) { _listenerThread.join(); }
}

void ServerConnectionListener::stopTcpServer()
{
    stopAccepting();
    for (const auto connection: _connections) { delete connection; }
    _connections.clear();
    std::lock_guard lock(_connectionsMutex);
    while (!_pendingConnections.empty())
    {
        delete _pendingConnections.front();
        _pendingConnections.pop();
    }
}

void ServerConnectionListener::acceptConnection()
{
    while (_running.load())
    {
        Socket *clientSocket = _socket.accept();

        if (!_running.load())
        {
            delete clientSocket;
            break;
        }

        if (clientSocket == nullptr)
        {
            std::cerr << "Failed to accept connection" << std::endl;
            const int error = _socket.lastError();
            std::cerr << "Error: " << strerror(error) << std::endl;
            continue;
        }

        auto connection = new Connection(std::move(*clientSocket), _server.getPacketProcessor());
        delete clientSocket;
        std::lock_guard lock(_connectionsMutex);
        _pendingConnections.push(connection);
    }
}

void ServerConnectionListener::addPendingConnections()
{
    std::lock_guard lock(_connectionsMutex);
    while (!_pendingConnections.empty())
    {
        Connection *connection = _pendingConnections.front();
        _connections.push_back(connection);
        _server.getPlayerList().addPlayer(*connection);
        _pendingConnections.pop();
    }
}
