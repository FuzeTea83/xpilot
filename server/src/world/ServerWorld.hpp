#ifndef XPILOT_SERVER_SERVER_LEVEL_HPP
#define XPILOT_SERVER_SERVER_LEVEL_HPP

#include <atomic>

#include "XPilotServer.hpp"
#include "world/World.hpp"
#include "world/entity/Entity.hpp"

class XPilotServer;

class ServerWorld : public World
{
    std::atomic<EntityId> _nextEntityId{0};

public:
    explicit ServerWorld(XPilotServer &server, long seed = 0);

    XPilotServer &getEngine() const override;

    EntityId getNextEntityId();

    void addEntity(Entity *entity) override;

    void removeEntity(Entity *entity) override;
};


#endif //XPILOT_SERVER_SERVER_LEVEL_HPP
