#include "Entity.hpp"

#include <set>
#include <glm/ext/scalar_common.hpp>

void Entity::fitPositionToWorldBounds()
{
    position = glm::dvec2(std::fmod(position.x, WORLD_SIZE), std::fmod(position.y, WORLD_SIZE));
}

void Entity::fitRotationToBounds() { rotation = std::fmod(rotation, 360.0); }

void Entity::resolveAllObstacleCollision()
{
    std::set<std::pair<uint16_t, uint16_t> > chunkToCheck;
    chunkToCheck.insert({
        static_cast<uint16_t>(position.x - getRadius()) / CHUNK_SIZE,
        static_cast<uint16_t>(position.y - getRadius()) / CHUNK_SIZE
    });
    chunkToCheck.insert({
        static_cast<uint16_t>(position.x + getRadius()) / CHUNK_SIZE,
        static_cast<uint16_t>(position.y - getRadius()) / CHUNK_SIZE
    });
    chunkToCheck.insert({
        static_cast<uint16_t>(position.x - getRadius()) / CHUNK_SIZE,
        static_cast<uint16_t>(position.y + getRadius()) / CHUNK_SIZE
    });
    chunkToCheck.insert({
        static_cast<uint16_t>(position.x + getRadius()) / CHUNK_SIZE,
        static_cast<uint16_t>(position.y + getRadius()) / CHUNK_SIZE
    });

    constexpr int iterations = 4;

    for (int i = 0; i < iterations; i++)
    {
        bool anyCollision = false;


        for (const auto &[chunkX, chunkY]: chunkToCheck)
        {
            const auto &chunk = getWorld().getChunk(chunkX, chunkY);
            for (const auto &obstacle: chunk.obstacles)
            {
                if (resolveObstacleCollision(obstacle)) { anyCollision = true; }
            }
        }

        if (!anyCollision) break;
    }
}

bool Entity::isColliding(const Obstacle &o) const
{
    const glm::dvec2 closest = glm::clamp(
        position,
        glm::dvec2(o.position.x, o.position.y),
        glm::dvec2(o.position.x + OBSTACLE_SIZE, o.position.y + OBSTACLE_SIZE));

    const glm::dvec2 delta = position - closest;
    return glm::dot(delta, delta) <= getRadius() * getRadius();
}

bool Entity::resolveObstacleCollision(const Obstacle &o)
{
    const glm::dvec2 closest = glm::clamp(
        position,
        glm::dvec2(o.position.x, o.position.y),
        glm::dvec2(o.position.x + OBSTACLE_SIZE, o.position.y + OBSTACLE_SIZE));

    const glm::dvec2 delta = position - closest;
    const double distanceSquared = glm::dot(delta, delta);
    if (distanceSquared > getRadius() * getRadius()) { return false; }

    const double distance = glm::sqrt(distanceSquared);

    if (distance == 0)
    {
        const double overlapLeft = (position.x + getRadius()) - o.position.x;
        const double overlapRight = (o.position.x + OBSTACLE_SIZE) - (position.x - getRadius());
        const double overlapTop = (position.y + getRadius()) - o.position.y;
        const double overlapBottom = (o.position.y + OBSTACLE_SIZE) - (position.y - getRadius());

        const double minOverlap = glm::min(overlapLeft, overlapRight, overlapTop, overlapBottom);

        if (minOverlap == overlapLeft) { position.x = o.position.x - getRadius(); }
        else if (minOverlap == overlapRight) { position.x = o.position.x + OBSTACLE_SIZE + getRadius(); }
        else if (minOverlap == overlapTop) { position.y = o.position.y - getRadius(); }
        else { position.y = o.position.y + OBSTACLE_SIZE + getRadius(); }
        return true;
    }

    const glm::dvec2 normal = delta / distance;
    const double penetration = getRadius() - distance;
    position += normal * penetration;

    const double dotVelocityNormal = glm::dot(velocity, normal);
    if (dotVelocityNormal < 0) { velocity -= dotVelocityNormal * normal; }

    return true;
}
