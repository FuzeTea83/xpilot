#ifndef XPILOT_CORE_BULLET_HPP
#define XPILOT_CORE_BULLET_HPP

#include "Entity.hpp"

struct Bullet : Entity
{
    constexpr static double SIZE = 2.0;
    const EntityId ownerId;

    Bullet(const EntityId id, const World &world, const EntityId ownerId, const double x = 0.0,
           const double y = 0.0, const double rotation = 0.0)
        : Entity(id, world, x, y, rotation), ownerId(ownerId) {}

    EntityType getType() const override { return EntityType::Bullet; }

    double getSize() const override { return SIZE; }
};

#endif //XPILOT_CORE_BULLET_HPP
