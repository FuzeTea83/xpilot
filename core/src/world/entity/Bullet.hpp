#ifndef XPILOT_CORE_BULLET_HPP
#define XPILOT_CORE_BULLET_HPP

#include "Entity.hpp"

class Bullet : public Entity
{
    constexpr static double RADIUS = 2.0;

public:
    const EntityId ownerId;

    Bullet(const EntityId id, World &world, const EntityId ownerId, const glm::dvec2 position = glm::dvec2(),
           const double rotation = 0.0)
        : Entity(id, world, EntityType::Bullet, RADIUS, position, rotation), ownerId(ownerId) {}
};

#endif //XPILOT_CORE_BULLET_HPP
