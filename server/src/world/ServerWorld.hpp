#ifndef XPILOT_SERVER_SERVER_LEVEL_HPP
#define XPILOT_SERVER_SERVER_LEVEL_HPP

#include <atomic>

#include "world/World.hpp"

class XPilotServer;

class ServerWorld : public World
{
    XPilotServer &_server;
    std::atomic<EntityId> _nextEntityId{1};

public:
    explicit ServerWorld(XPilotServer &server, long seed = 0);

    EntityId getNextEntityId();

    XPilotServer &getServer() const;

    void addEntity(Entity *entity) override;

    void onEntityRemove(Entity *entity) override;
};

#endif //XPILOT_SERVER_SERVER_LEVEL_HPP
