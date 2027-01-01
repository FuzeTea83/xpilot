#include "Bullet.hpp"

#include "Player.hpp"
#include "world/World.hpp"

Bullet::Bullet(const EntityId id, World &world, const EntityId ownerId, const glm::dvec2 position, const double rotation)
    : Entity(id, world, EntityType::Bullet, RADIUS, position, rotation), ownerId(ownerId)
{
    const double angle = glm::radians(rotation);
    velocity = glm::dvec2(glm::cos(angle) * SPEED, glm::sin(angle) * SPEED);
}

void Bullet::tick()
{
    Entity::tick();
    if (tickCount > MAX_TICKS)
    {
        remove();
        return;
    }
    position += glm::dvec2(velocity.x / XPilot::TICK_RATE, velocity.y / XPilot::TICK_RATE);
    if (resolveAllObstacleCollision())
    {
        remove();
        return;
    }
    resolveAllEntityCollision();
}

bool Bullet::resolveAllObstacleCollision() const
{
    const std::vector<const Chunk *> *chunkToCheck = getOverlappingChunks();

    for (const auto *chunk: *chunkToCheck)
    {
        for (const auto &obstacle: chunk->obstacles)
        {
            if (isCollidingObstacle(obstacle))
            {
                delete chunkToCheck;
                return true;
            }
        }
    }
    delete chunkToCheck;
    return false;
}


void Bullet::resolveAllEntityCollision()
{
    const std::vector<Entity *> &entities = getWorld().getEntities();

    for (auto it = entities.begin(); it != entities.end() && !isRemoved(); ++it)
    {
        Entity *entity = *it;
        if (entity->isRemoved()) { continue; }
        if (entity->getId() == getId()) { continue; }

        switch (entity->getType())
        {
            case EntityType::Player:
            {
                const auto otherPlayer = dynamic_cast<Player *>(entity);
                otherPlayer->kill();
                break;
            }
            case EntityType::Bullet:
            {
                remove();
                entity->remove();
                break;
            }
        }
    }
}
