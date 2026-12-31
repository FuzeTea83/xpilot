#include "Entity.hpp"

#include <set>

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
}

double Entity::getRotationToRadians() const { return glm::radians(rotation); }

void Entity::remove() { removed = true; }

bool Entity::isRemoved() const { return removed; }

bool Entity::isCollidingObstacle(const Obstacle &o) const
{
    const glm::dvec2 closest = glm::clamp(
        position,
        glm::dvec2(o.position.x, o.position.y),
        glm::dvec2(o.position.x + XPilot::OBSTACLE_SIZE, o.position.y + XPilot::OBSTACLE_SIZE));

    const glm::dvec2 delta = position - closest;
    return glm::dot(delta, delta) <= getRadius() * getRadius();
}

bool Entity::isCollidingEntity(const Entity &other) const
{
    const glm::dvec2 delta = position - other.position;
    const double combinedSize = getRadius() + other.getRadius();
    return glm::dot(delta, delta) <= combinedSize * combinedSize;
}

std::vector<const Chunk *> *Entity::getOverlappingChunks() const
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

    const auto overlappingChunks = new std::vector<const Chunk *>();
    for (const auto &[chunkX, chunkY]: chunkToCheck)
    {
        const Chunk &chunk = _world.getChunk(chunkX, chunkY);
        overlappingChunks->emplace_back(&chunk);
    }

    return overlappingChunks;
}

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
