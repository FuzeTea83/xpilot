#include "XPilotEngine.hpp"

#include <iostream>
#include <thread>

XPilotEngine::XPilotEngine(XPilotEngine &&other) noexcept
    : _running(other._running.load()),
      _packetProcessor(std::move(other._packetProcessor)),
      _world(std::move(other._world)),
      _engineThreadId(other._engineThreadId) {}

XPilotEngine & XPilotEngine::operator=(XPilotEngine &&other) noexcept
{
    if (this != &other)
    {
        _running.store(other._running.load());
        _packetProcessor = std::move(other._packetProcessor);
        _world = std::move(other._world);
        _engineThreadId = other._engineThreadId;
    }
    return *this;
}

XPilotEngine::~XPilotEngine() { stopEngine(); }

void XPilotEngine::initEngine()
{
    if (isRunning()) { return; }
    _packetProcessor = std::make_unique<PacketProcessor>();
    _world = createWorld();
    _running = true;
}

void XPilotEngine::stopEngine()
{
    _running = false;
    if (_packetProcessor) { _packetProcessor->close(); }
}

PacketProcessor &XPilotEngine::getPacketProcessor() const { return *_packetProcessor; }

World &XPilotEngine::getWorld() const { return *_world; }
bool XPilotEngine::isEngineThread() const { return std::this_thread::get_id() == _engineThreadId; }

bool XPilotEngine::isRunning() const { return _running.load(); }

void XPilotEngine::tick() const
{
    _packetProcessor->processQueuedPackets();
    _world->tick();
}

std::unique_ptr<World> XPilotEngine::createWorld() { return std::make_unique<World>(*this); }

void XPilotEngine::run()
{
    _engineThreadId = std::this_thread::get_id();
    std::chrono::time_point<std::chrono::steady_clock> prev = std::chrono::steady_clock::now();
    double accumulator = 0.0;
    constexpr double deltaTime = 1.0 / TICK_RATE;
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
    _engineThreadId = {};
}
