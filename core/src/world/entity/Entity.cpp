#include "Entity.hpp"

#include <set>
#include <glm/ext/scalar_common.hpp>

#include "SharedConstants.hpp"
#include "world/World.hpp"

Entity::Entity(const EntityId id, World &world, const EntityType type, const double radius, const glm::dvec2 position,
               const double rotation)
    : _world(world), _id(id), _type(type), _radius(radius), _diameter(2.0 * radius), position(position),
      rotation(rotation) {}

EntityId Entity::getId() const { return _id; }

EntityType Entity::getType() const { return _type; }

double Entity::getRadius() const { return _radius; }

double Entity::getDiameter() const { return _diameter; }

World &Entity::getWorld() const { return _world; }

void Entity::tick()
{
    fitRotationToBounds();
    fitPositionToWorldBounds();
    oldPosition = position;
    resolveAllObstacleCollision();
}

double Entity::getRotationToRadians() const { return glm::radians(rotation); }

void Entity::remove() { removed = true; }

bool Entity::isRemoved() const { return removed; }

void Entity::fitPositionToWorldBounds()
{
    const auto wrap = [](const double value)
    {
        const double wrapped = std::fmod(value, XPilot::WORLD_SIZE);
        return wrapped < 0 ? wrapped + XPilot::WORLD_SIZE : wrapped;
    };
    position = glm::dvec2(wrap(position.x), wrap(position.y));
}

void Entity::fitRotationToBounds() { rotation = std::fmod(rotation, 360.0); }

void Entity::resolveAllObstacleCollision()
{
    std::set<std::pair<uint16_t, uint16_t> > chunkToCheck;
    const auto chunkCoordinate = [](const double coordinate)
    {
        double wrapped = std::fmod(coordinate, XPilot::WORLD_SIZE);
        if (wrapped < 0) { wrapped += XPilot::WORLD_SIZE; }
        return static_cast<uint16_t>(wrapped / XPilot::CHUNK_SIZE);
    };
    for (const double x: {position.x - getRadius(), position.x + getRadius()})
    {
        for (const double y: {position.y - getRadius(), position.y + getRadius()})
        {
            chunkToCheck.emplace(chunkCoordinate(x), chunkCoordinate(y));
        }
    }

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
        glm::dvec2(o.position.x + XPilot::OBSTACLE_SIZE, o.position.y + XPilot::OBSTACLE_SIZE));

    const glm::dvec2 delta = position - closest;
    return glm::dot(delta, delta) <= getRadius() * getRadius();
}

bool Entity::resolveObstacleCollision(const Obstacle &o)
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
