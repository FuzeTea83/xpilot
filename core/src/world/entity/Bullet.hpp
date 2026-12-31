#ifndef XPILOT_CORE_BULLET_HPP
#define XPILOT_CORE_BULLET_HPP

#include "Entity.hpp"

class Bullet : public Entity
{
    constexpr static double RADIUS = 2.0;
    constexpr static double SPEED = 10.0;

public:
    const EntityId ownerId;

    Bullet(EntityId id, World &world, EntityId ownerId, glm::dvec2 position = glm::dvec2(), double rotation = 0.0);

    void tick() override;

private:

    bool resolveAllObstacleCollision() const;

    void resolveAllEntityCollision();
};

#endif //XPILOT_CORE_BULLET_HPP
