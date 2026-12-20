#ifndef XPILOT_CORE_COLLIDER_HPP
#define XPILOT_CORE_COLLIDER_HPP

#include <optional>

#include "world/Obstacle.hpp"
#include "world/object/GameObject.hpp"

namespace Collider
{
    bool checkCollision(const GameObject& obj1, const GameObject& obj2);

    bool checkCollision(const GameObject& obj, const Obstacle& obstacle);

    std::optional<Obstacle> checkCollisionWithObstacle(const GameObject& obj);

    std::optional<GameObjectId> checkCollisionWithGameObject(const GameObject& obj);
}

#endif //XPILOT_CORE_COLLIDER_HPP
