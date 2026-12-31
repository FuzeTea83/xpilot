#ifndef XPILOT_CORE_PLAYER_HPP
#define XPILOT_CORE_PLAYER_HPP

#include <chrono>

#include "Entity.hpp"

class Player : public Entity
{
    constexpr static double RADIUS = 2.0;
    constexpr static std::chrono::milliseconds SHOOT_COOLDOWN{500};
    bool _dead = false;
    std::chrono::steady_clock::time_point _lastShotTime{};

public:
    Player(EntityId id, World &world, glm::dvec2 position = glm::dvec2(), double rotation = 0.0);

    bool isDead() const;

    void kill();

    void tick() override;

    bool canShoot() const;

    virtual void shoot();;

    bool tryShoot();

    void resetShootCooldown();

private:
    void resolveAllEntityCollision();

    void resolvePlayerCollision(Player &player);

    void resolveAllObstacleCollision();

    bool resolveObstacleCollision(const Obstacle &o);
};

#endif //XPILOT_CORE_PLAYER_HPP
