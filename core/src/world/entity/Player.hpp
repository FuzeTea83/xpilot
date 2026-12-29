#ifndef XPILOT_CORE_PLAYER_HPP
#define XPILOT_CORE_PLAYER_HPP

#include "Entity.hpp"

class Player : public Entity
{
    constexpr static double RADIUS = 2.0;
    bool dead = false;

public:
    Player(const EntityId id, World &world, const glm::dvec2 position = glm::dvec2(), const double rotation = 0.0)
        : Entity(id, world, EntityType::Player, RADIUS, position, rotation) {}

    bool isDead() const { return dead; }

    void kill() { dead = true; }

    void tick() override { resolveAllEntityCollision(); }

private:
    void resolveAllEntityCollision();

    void resolvePlayerCollision(Player &player);

    bool isCollidingEntity(const Entity &other) const;
};

#endif //XPILOT_CORE_PLAYER_HPP
