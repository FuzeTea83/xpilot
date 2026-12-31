#include "XPilotServer.hpp"

#include <iostream>
#include <ostream>

#include "SharedConstants.hpp"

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
        if (_packetProcessor) { _packetProcessor->close(); }
        if (_connectionListener) { _connectionListener->stopTcpServer(); }
        std::cerr << "Error running server: " << e.what() << std::endl;
    }
}

void XPilotServer::stop()
{
    if (!isRunning()) { return; }
    _running.store(false);
    if (_packetProcessor) { _packetProcessor->close(); }
    if (_connectionListener) { _connectionListener->stopAccepting(); }
}

ServerWorld &XPilotServer::getWorld() const { return *_world; }

bool XPilotServer::isRunning() const { return _running.load(); }

void XPilotServer::initServer()
{
    std::cout << "Starting XPilotServer..." << std::endl;

    _running.store(true);
    _connectionListener = std::make_unique<ServerConnectionListener>(*this);
    _playerList = std::make_unique<PlayerList>(*this);

    _packetProcessor = std::make_unique<PacketProcessor>();
    _world = std::make_unique<ServerWorld>(*this, _seed);

    if (!_connectionListener->startTcpServer(_port)) { throw std::runtime_error("Failed to start TCP server"); }
    _world->generate(_seed);
}

void XPilotServer::tick() const
{
    _connectionListener->tick();
    _packetProcessor->processQueuedPackets();
    _world->tick();
}

void XPilotServer::run()
{
    _serverThreadId = std::this_thread::get_id();
    std::chrono::time_point<std::chrono::steady_clock> prev = std::chrono::steady_clock::now();
    double accumulator = 0.0;
    constexpr double deltaTime = 1.0 / XPilot::TICK_RATE;
    while (_running.load())
    {
        std::chrono::time_point<std::chrono::steady_clock> now = std::chrono::steady_clock::now();
        double tickTime = std::chrono::duration<double>(now - prev).count();
        prev = now;
        if (tickTime > 0.25) { tickTime = 0.25; }
        accumulator += tickTime;

        while (accumulator >= deltaTime)
        {
            try { tick(); }
            catch (const std::exception &e) { std::cerr << "Error in engine tick: " << e.what() << std::endl; }
            accumulator -= deltaTime;
        }

        if (accumulator < deltaTime)
        {
            std::this_thread::sleep_for(std::chrono::duration<double>(deltaTime - accumulator));
        }
    }
    _serverThreadId = {};
}
