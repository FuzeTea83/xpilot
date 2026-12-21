#include "Collider.hpp"

#include <algorithm>

namespace Collider
{
bool checkCollision(const Entity &entity1, const Entity &entity2)
{
    const double dx = entity1.getX() - entity2.getX();
    const double dy = entity1.getY() - entity2.getY();
    return dx * dx + dy * dy <= entity1.getSize() * entity1.getSize() + entity2.getSize() * entity2.getSize();
}


bool checkCollision(const Entity &entity, const Obstacle &obstacle)
{
    const double closestX = std::clamp(entity.getX() + entity.getSize() / 2.0f, static_cast<double>(obstacle.x),
                                      static_cast<double>(obstacle.x) + OBSTACLE_SIZE);
    const double closestY = std::clamp(entity.getY() + entity.getSize() / 2.0f, static_cast<double>(obstacle.y),
                                      static_cast<double>(obstacle.y) + OBSTACLE_SIZE);
    const double dx = entity.getX() - closestX;
    const double dy = entity.getY() - closestY;
    return dx * dx + dy * dy <= entity.getSize() * entity.getSize();
}

std::optional<Obstacle> checkCollisionWithObstacle(const Entity &entity)
{
    const auto &chunk = entity.getWorld().getChunk(entity.getX(), entity.getY());
    for (const auto &obstacle : chunk)
    {
        if (checkCollision(entity, obstacle))
        {
            return std::make_optional(obstacle);
        }
    }
    return std::nullopt;
}

std::optional<EntityId> checkCollisionWithEntity(const Entity &entity)
{
    const auto &entities = entity.getWorld().getEntities();
    for (const auto &e : entities)
    {
        if (entity.getId() != e->getId() && checkCollision(entity, *e))
        {
            return std::make_optional(e->getId());
        }
    }
    return std::nullopt;
}
}
