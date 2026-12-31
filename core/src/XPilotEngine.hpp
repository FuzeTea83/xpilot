#ifndef XPILOT_CORE_XPILOT_ENGINE_HPP
#define XPILOT_CORE_XPILOT_ENGINE_HPP

#include <atomic>
#include <thread>

#include "network/PacketProcessor.hpp"
#include "world/World.hpp"

#define CHUNK_SIZE 32
#define WORLD_SIZE_IN_CHUNKS 128
#define CHUNK_COUNT (WORLD_SIZE_IN_CHUNKS * WORLD_SIZE_IN_CHUNKS)
#define WORLD_SIZE (CHUNK_SIZE * WORLD_SIZE_IN_CHUNKS)
#define OBSTACLE_COUNT 5000000
#define OBSTACLE_SIZE 1

class XPilotEngine
{
    std::atomic<bool> _running = false;
    std::unique_ptr<PacketProcessor> _packetProcessor;
    std::unique_ptr<World> _world;
    std::thread::id _engineThreadId;

public:
    constexpr static uint8_t TICK_RATE = 20;

    XPilotEngine() = default;

    XPilotEngine(const XPilotEngine &) = delete;

    XPilotEngine &operator=(const XPilotEngine &) = delete;

    XPilotEngine(XPilotEngine &&other) noexcept;

    XPilotEngine &operator=(XPilotEngine &&other) noexcept;

    virtual ~XPilotEngine();

    void initEngine();

    void stopEngine();

    virtual PacketProcessor &getPacketProcessor() const;

    virtual World &getWorld() const;

    bool isEngineThread() const;

    bool isRunning() const;

protected:
    virtual void tick() const;

    virtual std::unique_ptr<World> createWorld();

    void run();
};


#endif //XPILOT_CORE_XPILOT_ENGINE_HPP
