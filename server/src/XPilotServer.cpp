#include "XPilotServer.hpp"

#include <iostream>
#include <ostream>

XPilotServer::XPilotServer(const uint16_t port, const long seed) : _port(port), _seed(seed) {}

void XPilotServer::runServer()
{
    try
    {
        initServer();
        run();
        if (_connectionListener) { _connectionListener->stopTcpServer(); }
    }
    catch (const std::exception &e)
    {
        stopEngine();
        if (_connectionListener) { _connectionListener->stopTcpServer(); }
        std::cerr << "Error running server: " << e.what() << std::endl;
    }
}

void XPilotServer::stop()
{
    if (!isRunning()) { return; }
    stopEngine();
    if (_connectionListener) { _connectionListener->stopAccepting(); }
}

ServerWorld & XPilotServer::getWorld() const { return dynamic_cast<ServerWorld &>(XPilotEngine::getWorld()); }

void XPilotServer::tick() const
{
    _connectionListener->tick();
    XPilotEngine::tick();
}

std::unique_ptr<World> XPilotServer::createWorld() { return std::make_unique<ServerWorld>(*this, _seed); }

void XPilotServer::initServer()
{
    std::cout << "Starting XPilotServer..." << std::endl;

    _connectionListener = std::make_unique<ServerConnectionListener>(*this);
    _playerList = std::make_unique<PlayerList>(*this);

    initEngine();

    if (!_connectionListener->startTcpServer(_port)) { throw std::runtime_error("Failed to start TCP server"); }
    getWorld().generate(_seed);
}
