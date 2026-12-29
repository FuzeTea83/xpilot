#include "XPilotServer.hpp"

#include <iostream>
#include <ostream>

#include "world/ServerWorld.hpp"

XPilotServer::XPilotServer(const uint16_t port, const long seed): _port(port), _seed(seed), _running(false) {}

void XPilotServer::runServer()
{
    try
    {
        initServer();

        std::chrono::time_point<std::chrono::steady_clock> prev = std::chrono::steady_clock::now();
        double accumulator = 0.0;
        constexpr double deltaTime = 1.0 / TICK_RATE;
        while (_running)
        {
            std::chrono::time_point<std::chrono::steady_clock> now = std::chrono::steady_clock::now();
            double frame = std::chrono::duration<double>(now - prev).count();
            prev = now;
            if (frame > 0.25) { frame = 0.25; }
            accumulator += frame;

            while (accumulator >= deltaTime)
            {
                tickServer();
                accumulator -= deltaTime;
            }
        }
    }
    catch (const std::exception &e) { std::cerr << "Error initializing server: " << e.what() << std::endl; }
}

void XPilotServer::stop()
{
    _running = false;
}

void XPilotServer::initServer()
{
    std::cout << "Starting XPilotServer..." << std::endl;

    _connectionListener = std::make_unique<ServerConnectionListener>(*this);
    _packetProcessor = std::make_unique<PacketProcessor>();
    _world = std::make_unique<ServerWorld>(*this, _seed);
    _playerList = std::make_unique<PlayerList>(*this);

    _connectionListener->startTcpServer(_port);
    _world->generate(_seed);
    _running = true;
}

void XPilotServer::tickServer() const
{
    _connectionListener->tick();
    _packetProcessor->processQueuedPackets();
    _world->tick();
}
