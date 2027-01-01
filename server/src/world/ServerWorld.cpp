#include "ServerWorld.hpp"

#include "XPilotServer.hpp"
#include "network/protocol/clientbound/ClientBoundAddEntityPacket.hpp"
#include "network/protocol/clientbound/ClientBoundRemoveEntityPacket.hpp"
#include "world/entity/Bullet.hpp"

ServerWorld::ServerWorld(XPilotServer &server, const long seed)
    : World(seed), _server(server) {}

EntityId ServerWorld::getNextEntityId() { return _nextEntityId.fetch_add(1, std::memory_order_relaxed); }

XPilotServer &ServerWorld::getServer() const { return _server; }

void ServerWorld::addEntity(Entity *entity)
{
    World::addEntity(entity);

    std::optional<EntityId> ownerId;
    if (entity->getType() == EntityType::Bullet) { ownerId = dynamic_cast<Bullet *>(entity)->ownerId; }
    ClientBoundAddEntityPacket packet(entity->getId(), entity->getType(), entity->position.x,
                                      entity->position.y, entity->rotation, ownerId);
    getServer().getPlayerList().broadcastAll(packet);
}

void ServerWorld::onEntityRemove(Entity *entity)
{
    ClientBoundRemoveEntityPacket removePacket(entity->getId());
    getServer().getPlayerList().broadcastAll(removePacket);
}
