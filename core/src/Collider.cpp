#include "Collider.hpp"

#include <algorithm>

namespace Collider
{
bool checkCollision(const GameObject &obj1, const GameObject &obj2)
{
    const double dx = obj1.getX() - obj2.getX();
    const double dy = obj1.getY() - obj2.getY();
    return dx * dx + dy * dy <= obj1.getSize() * obj1.getSize() + obj2.getSize() * obj2.getSize();
}


bool checkCollision(const GameObject &obj, const Obstacle &obstacle)
{
    const double closestX = std::clamp(obj.getX() + obj.getSize() / 2.0f, static_cast<double>(obstacle.x),
                                      static_cast<double>(obstacle.x) + Obstacle::size);
    const double closestY = std::clamp(obj.getY() + obj.getSize() / 2.0f, static_cast<double>(obstacle.y),
                                      static_cast<double>(obstacle.y) + Obstacle::size);
    const double dx = obj.getX() - closestX;
    const double dy = obj.getY() - closestY;
    return dx * dx + dy * dy <= obj.getSize() * obj.getSize();
}

std::optional<Obstacle> checkCollisionWithObstacle(const GameObject &obj)
{
    const auto &chunk = obj.getWorld().getChunk(obj.getX(), obj.getY());
    for (const auto &obstacle : chunk)
    {
        if (checkCollision(obj, obstacle))
        {
            return std::make_optional(obstacle);
        }
    }
    return std::nullopt;
}

std::optional<GameObjectId> checkCollisionWithGameObject(const GameObject &obj)
{
    const auto &gameObjects = obj.getWorld().getGameObjects();
    for (const auto &otherObj : gameObjects)
    {
        if (obj.getId() != otherObj->getId() && checkCollision(obj, *otherObj))
        {
            return std::make_optional(otherObj->getId());
        }
    }
    return std::nullopt;
}
}
