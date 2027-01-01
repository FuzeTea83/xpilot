#include "Player.hpp"

#include <set>
#include <glm/ext/scalar_common.hpp>

#include "Bullet.hpp"
#include "SharedConstants.hpp"
#include "world/World.hpp"

Player::Player(const EntityId id, World &world, const glm::dvec2 position, const double rotation)
    : Entity(id, world, EntityType::Player, RADIUS, position, rotation) {}

bool Player::isDead() const { return _dead; }

void Player::kill() { _dead = true; }

void Player::tick()
{
    Entity::tick();
    resolveAllObstacleCollision();
    resolveAllEntityCollision();
    correctPositionInWorld();
}

bool Player::canShoot() const
{
    return !_dead && (_lastShotTime == std::chrono::steady_clock::time_point{} ||
                      std::chrono::steady_clock::now() - _lastShotTime >= SHOOT_COOLDOWN);
}

void Player::shoot() {}

bool Player::tryShoot()
{
    if (!canShoot()) { return false; }
    _lastShotTime = std::chrono::steady_clock::now();
    shoot();
    return true;
}

void Player::resetShootCooldown() { _lastShotTime = std::chrono::steady_clock::now(); }

void Player::resolveAllEntityCollision()
{
    const std::vector<Entity *> &entities = getWorld().getEntities();

    for (auto it = entities.begin(); it != entities.end() && !_dead; ++it)
    {
        Entity *entity = *it;
        if (entity->isRemoved()) { continue; }
        if (entity->getId() == getId()) { continue; }

        switch (entity->getType())
        {
            case EntityType::Player:
            {
                const auto otherPlayer = dynamic_cast<Player *>(entity);
                if (otherPlayer != nullptr) { resolvePlayerCollision(*otherPlayer); }
                break;
            }
            case EntityType::Bullet: { break; } // Bullet collision is handled by Bullet
        }
    }
}

void Player::resolvePlayerCollision(Player &player)
{
    glm::dvec2 delta = player.position - position;
    const double distanceSquared = glm::dot(delta, delta);
    const double radiusSum = getRadius() + player.getRadius();

    if (distanceSquared >= radiusSum * radiusSum) return;

    double distance = glm::sqrt(distanceSquared);

    if (distance == 0)
    {
        delta = glm::dvec2(1, 0);
        distance = 1;
    }

    const glm::dvec2 normal = delta / distance;
    const double penetration = radiusSum - distance;

    position -= normal * penetration * 0.5;
    player.position += normal * penetration * 0.5;
}

void Player::resolveAllObstacleCollision()
{
    const std::vector<const Chunk *> *chunkToCheck = getOverlappingChunks();

    constexpr int iterations = 4;

    for (int i = 0; i < iterations; i++)
    {
        bool anyCollision = false;

        for (const auto *chunk: *chunkToCheck)
        {
            for (const auto &obstacle: chunk->obstacles) { if (resolveObstacleCollision(obstacle)) { anyCollision = true; } }
        }

        if (!anyCollision) { break; }
    }
    delete chunkToCheck;
}


bool Player::resolveObstacleCollision(const Obstacle &o)
{
    const glm::dvec2 closest = glm::clamp(
        position,
        glm::dvec2(o.position.x, o.position.y),
        glm::dvec2(o.position.x + XPilot::OBSTACLE_SIZE, o.position.y + XPilot::OBSTACLE_SIZE));

    const glm::dvec2 delta = position - closest;
    const double distanceSquared = glm::dot(delta, delta);
    if (distanceSquared > getRadius() * getRadius()) { return false; }

    const double distance = glm::sqrt(distanceSquared);

    if (distance == 0)
    {
        const double overlapLeft = (position.x + getRadius()) - o.position.x;
        const double overlapRight = (o.position.x + XPilot::OBSTACLE_SIZE) - (position.x - getRadius());
        const double overlapTop = (position.y + getRadius()) - o.position.y;
        const double overlapBottom = (o.position.y + XPilot::OBSTACLE_SIZE) - (position.y - getRadius());

        const double minOverlap = glm::min(overlapLeft, overlapRight, overlapTop, overlapBottom);

        if (minOverlap == overlapLeft) { position.x = o.position.x - getRadius(); }
        else if (minOverlap == overlapRight) { position.x = o.position.x + XPilot::OBSTACLE_SIZE + getRadius(); }
        else if (minOverlap == overlapTop) { position.y = o.position.y - getRadius(); }
        else { position.y = o.position.y + XPilot::OBSTACLE_SIZE + getRadius(); }
        return true;
    }

    const glm::dvec2 normal = delta / distance;
    const double penetration = getRadius() - distance;
    position += normal * penetration;

    const double dotVelocityNormal = glm::dot(velocity, normal);
    if (dotVelocityNormal < 0) { velocity -= dotVelocityNormal * normal; }

    return true;
}
