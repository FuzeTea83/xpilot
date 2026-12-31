#include "ServerWorld.hpp"

#include "XPilotServer.hpp"
#include "network/protocol/clientbound/ClientBoundAddEntityPacket.hpp"

ServerWorld::ServerWorld(XPilotServer &server, const long seed)
    : World(server, seed) {}

EntityId ServerWorld::getNextEntityId() { return _nextEntityId.fetch_add(1, std::memory_order_relaxed); }

XPilotServer &ServerWorld::getServer() const { return dynamic_cast<XPilotServer &>(getEngine()); }

void ServerWorld::addEntity(Entity *entity)
{
    World::addEntity(entity);
    ClientBoundAddEntityPacket packet(entity->getId(), entity->getType(), entity->position.x, entity->position.y,
                                      entity->rotation);

    getServer().getPlayerList().broadcastAll(packet);
}

void ServerWorld::removeEntity(Entity *entity) { World::removeEntity(entity); }
