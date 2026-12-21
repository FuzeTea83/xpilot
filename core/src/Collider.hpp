#ifndef XPILOT_CORE_COLLIDER_HPP
#define XPILOT_CORE_COLLIDER_HPP

#include <optional>

#include "world/object/Entity.hpp"

namespace Collider
{
    bool checkCollision(const Entity& entity1, const Entity& entity2);

    bool checkCollision(const Entity& entity, const Obstacle& obstacle);

    std::optional<Obstacle> checkCollisionWithObstacle(const Entity& entity);

    std::optional<EntityId> checkCollisionWithEntity(const Entity& entity);
}

#endif //XPILOT_CORE_COLLIDER_HPP
