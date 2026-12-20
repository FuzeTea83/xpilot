#ifndef XPILOT_CORE_BULLET_HPP
#define XPILOT_CORE_BULLET_HPP

#include "GameObject.hpp"

struct Bullet : GameObject
{
    constexpr static double SIZE = 2.0;
    const GameObjectId ownerId;

    Bullet(const GameObjectId id, const World &world, const GameObjectId ownerId, const double x = 0.0,
           const double y = 0.0, const double rotation = 0.0)
        : GameObject(id, world, x, y, rotation), ownerId(ownerId) {}

    double getSize() const override { return SIZE; }
};


#endif //XPILOT_CORE_BULLET_HPP
